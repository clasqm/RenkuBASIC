/*
	RenkuBASIC --- a BASIC programming language for RenkuOS

	cppstub/rkb_launcher.cpp --- Deskbar-aware launcher for RenkuBASIC programs

	This file is part of RenkuBASIC and may be copied only under the
	terms of either the Artistic License or the GNU General Public
	License (GPL), both of which can be found in the RenkuBASIC tree.

	RenkuBASIC registers itself as a background application (B_BACKGROUND_APP),
	so it has no entry of its own in the Deskbar and its windows are not listed
	there. This launcher is a normal, foreground BApplication: it starts

		renkubasic -- <program>

	and lives for exactly as long as that program does. While it lives it is the
	Deskbar entry - and the "Recent applications" entry - for the RenkuBASIC
	application the user started.

	When the program exits, the launcher quits. When the launcher is quit (from
	its Deskbar entry, for instance), the program is asked to quit and is killed
	if it does not.
*/

#include <Alert.h>
#include <AppFileInfo.h>
#include <Application.h>
#include <Entry.h>
#include <FindDirectory.h>
#include <Messenger.h>
#include <OS.h>
#include <Path.h>
#include <String.h>

#include <errno.h>
#include <spawn.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

static const char* kApplicationSignature = "application/x-vnd.renkubasic-launcher";
static const char* kInterpreter = "renkubasic";

static const uint32 kMessagePayloadGone = 'rkbG';

/* How long the interpreter is given to quit before it is killed. */
static const bigtime_t kQuitGracePeriod = 1500000;

/* ------------- small helpers ---------------- */

static bool
IsExecutableFile(const char* path)
{
	if (path == NULL || path[0] == '\0')
		return false;

	struct stat status;
	return stat(path, &status) == 0 && S_ISREG(status.st_mode)
		&& access(path, X_OK) == 0;
}

static bool
TryDirectory(const char* directory, BString& interpreter)
{
	if (directory == NULL || directory[0] == '\0')
		return false;

	interpreter = directory;
	if (interpreter.EndsWith("/"))
		interpreter.Truncate(interpreter.Length() - 1);
	interpreter << "/" << kInterpreter;

	return IsExecutableFile(interpreter.String());
}

/* Locate the RenkuBASIC interpreter, since it is not necessarily on PATH. */
static bool
FindInterpreter(BString& interpreter)
{
	// A location set by the user always wins.
	if (TryDirectory(getenv("RENKUBASIC_DIR"), interpreter))
		return true;

	// Next to the launcher itself: the unpackaged layout, in which
	// rkb_launcher and renkubasic sit in the same directory.
	app_info info;
	if (be_app != NULL && be_app->GetAppInfo(&info) == B_OK) {
		BEntry entry(&info.ref);
		BPath directory;
		if (entry.GetParent(&directory) == B_OK
			&& TryDirectory(directory.Path(), interpreter))
			return true;
	}

	// Anywhere on PATH.
	const char* searchPath = getenv("PATH");
	if (searchPath != NULL) {
		char* copy = strdup(searchPath);
		if (copy != NULL) {
			for (char* directory = strtok(copy, ":"); directory != NULL;
					directory = strtok(NULL, ":")) {
				if (TryDirectory(directory, interpreter)) {
					free(copy);
					return true;
				}
			}
			free(copy);
		}
	}

	// Finally the standard bin directories.
	static const directory_which kStandardDirectories[] = {
		B_SYSTEM_BIN_DIRECTORY,
		B_SYSTEM_NONPACKAGED_BIN_DIRECTORY,
		B_USER_BIN_DIRECTORY,
		B_USER_NONPACKAGED_BIN_DIRECTORY
	};

	for (size_t i = 0;
		i < sizeof(kStandardDirectories) / sizeof(kStandardDirectories[0]); i++) {
		BPath directory;
		if (find_directory(kStandardDirectories[i], &directory) == B_OK
			&& TryDirectory(directory.Path(), interpreter))
			return true;
	}

	return false;
}

/* ------------- the launcher application ---------------- */

class LauncherApp : public BApplication {
public:
							LauncherApp(const char* program);
	virtual					~LauncherApp();

	virtual	void			ArgvReceived(int32 argc, char** argv);
	virtual	void			ReadyToRun();
	virtual	void			MessageReceived(BMessage* message);
	virtual	bool			QuitRequested();

private:
			void			StartPayload(const char* program);
			void			StopPayload();
			void			PayloadHasEnded();

	static	int32			_WatchPayload(void* data);

			BString			fInitialProgram;
			pid_t			fPayloadPid;
			bool			fStarted;
			bool			fAttempted;
			bool			fQuitting;
};

LauncherApp::LauncherApp(const char* program)
	:
	BApplication(kApplicationSignature),
	fInitialProgram(program != NULL ? program : ""),
	fPayloadPid(-1),
	fStarted(false),
	fAttempted(false),
	fQuitting(false)
{
}

LauncherApp::~LauncherApp()
{
	StopPayload();
}

void
LauncherApp::ArgvReceived(int32 argc, char** argv)
{
	// Files dropped on the launcher, and a second launch; the program
	// given on the command line arrives here before ReadyToRun() too.
	for (int32 i = 1; i < argc; i++)
		StartPayload(argv[i]);
}

void
LauncherApp::ReadyToRun()
{
	if (!fAttempted && fInitialProgram.Length() > 0)
		StartPayload(fInitialProgram.String());

	// Either a program is running or starting it has already been
	// reported as a problem; in both cases there is nothing more to say.
	if (fStarted || fAttempted)
		return;

	// Nothing to run. Explain why, so that this does not look like a
	// program that starts and then silently disappears.
	(new BAlert("RenkuBASIC",
		"Usage: rkb_launcher <program.yab>\n\n"
		"rkb_launcher starts a RenkuBASIC program and gives it a Deskbar "
		"entry. You can also drop a RenkuBASIC program onto it.",
		"Quit"))->Go();

	PostMessage(B_QUIT_REQUESTED);
}

void
LauncherApp::MessageReceived(BMessage* message)
{
	switch (message->what) {
		case B_REFS_RECEIVED:
		{
			// A program file dropped on the Deskbar entry or on the
			// launcher in Tracker.
			entry_ref ref;
			for (int32 i = 0; message->FindRef("refs", i, &ref) == B_OK; i++) {
				BPath path(&ref);
				if (path.InitCheck() == B_OK)
					StartPayload(path.Path());
			}
			break;
		}

		case kMessagePayloadGone:
			PayloadHasEnded();
			break;

		default:
			BApplication::MessageReceived(message);
			break;
	}
}

bool
LauncherApp::QuitRequested()
{
	fQuitting = true;
	StopPayload();
	return true;
}

void
LauncherApp::StartPayload(const char* program)
{
	// One launcher runs one program; further requests are ignored while
	// that program is running.
	if (fStarted || fAttempted || fQuitting || program == NULL
		|| program[0] == '\0')
		return;

	fAttempted = true;

	BString interpreter;
	if (!FindInterpreter(interpreter)) {
		BString text("Could not find the RenkuBASIC interpreter.\n\n");
		text << "Looked for \"" << kInterpreter << "\" next to rkb_launcher, "
			"on PATH and in the standard bin directories. Set RENKUBASIC_DIR "
			"to the directory that holds it.";
		(new BAlert("RenkuBASIC", text.String(), "Quit"))->Go();
		PostMessage(B_QUIT_REQUESTED);
		return;
	}

	BEntry programEntry(program);
	BPath programPath;
	if (programEntry.InitCheck() != B_OK || !programEntry.Exists()
		|| programPath.SetTo(&programEntry) != B_OK) {
		BString text("Could not open the RenkuBASIC program:\n");
		text << program;
		(new BAlert("RenkuBASIC", text.String(), "Quit"))->Go();
		PostMessage(B_QUIT_REQUESTED);
		return;
	}

	// "--" ends option processing in the interpreter, so that a path
	// containing spaces stays one argument. Note that the interpreter
	// chops its first argument on whitespace otherwise.
	char* arguments[4];
	arguments[0] = const_cast<char*>(kInterpreter);
	arguments[1] = const_cast<char*>("--");
	arguments[2] = const_cast<char*>(programPath.Path());
	arguments[3] = NULL;

	pid_t pid = -1;
	int result = posix_spawn(&pid, interpreter.String(), NULL, NULL,
		arguments, environ);
	if (result != 0) {
		BString text("Could not start ");
		text << interpreter << ":\n" << strerror(result);
		(new BAlert("RenkuBASIC", text.String(), "Quit"))->Go();
		PostMessage(B_QUIT_REQUESTED);
		return;
	}

	fPayloadPid = pid;
	fStarted = true;

	// Watch the interpreter so that its exit takes the launcher with it.
	// Without the watcher the launcher would outlive the program, but the
	// program still comes down when the launcher is quit.
	thread_id watcher = spawn_thread(_WatchPayload, "RenkuBASIC watcher",
		B_LOW_PRIORITY, (void*)(addr_t)pid);
	if (watcher >= B_OK)
		resume_thread(watcher);
}

void
LauncherApp::StopPayload()
{
	if (fPayloadPid <= 0)
		return;

	pid_t pid = fPayloadPid;
	fPayloadPid = -1;

	// Ask the interpreter to quit the way the Deskbar would ask it, then
	// insist if it does not respond.
	BMessenger messenger(NULL, pid);
	messenger.SendMessage(B_QUIT_REQUESTED);

	int status = 0;
	bigtime_t deadline = system_time() + kQuitGracePeriod;
	bool gone = false;
	while (system_time() < deadline) {
		pid_t result = waitpid(pid, &status, WNOHANG);
		if (result == pid || (result < 0 && errno == ECHILD)) {
			gone = true;
			break;
		}
		snooze(50000);
	}

	if (!gone) {
		kill_team(pid);
		waitpid(pid, &status, 0);
	}
}

void
LauncherApp::PayloadHasEnded()
{
	if (fQuitting)
		return;

	StopPayload();	// reaps the process if it is somehow still there
	PostMessage(B_QUIT_REQUESTED);
}

int32
LauncherApp::_WatchPayload(void* data)
{
	pid_t pid = (pid_t)(addr_t)data;
	int status = 0;

	for (;;) {
		pid_t result = waitpid(pid, &status, WNOHANG);
		if (result == pid || (result < 0 && errno == ECHILD))
			break;
		snooze(150000);
	}

	BMessage message(kMessagePayloadGone);
	be_app_messenger.SendMessage(&message);

	return 0;
}

/* ------------- entry point ---------------- */

int
main(int argc, char** argv)
{
	LauncherApp* launcher = new LauncherApp(argc > 1 ? argv[1] : NULL);
	launcher->Run();
	delete launcher;

	return 0;
}
