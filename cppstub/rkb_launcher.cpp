/*
	RenkuBASIC --- a BASIC programming language for RenkuOS

	cppstub/rkb_launcher.cpp --- Deskbar-aware launcher for RenkuBASIC programs

	This file is part of RenkuBASIC and may be copied only under the
	terms of either the Artistic License or the GNU General Public
	License (GPL), both of which can be found in the RenkuBASIC tree.

	RenkuBASIC registers itself as a background application (B_BACKGROUND_APP),
	so it has no entry of its own in the Deskbar and its windows are not listed
	there. This launcher is a normal, foreground BApplication: it starts

		renkubasic <program>.yab

	and lives for exactly as long as that program does. While it lives it is the
	Deskbar entry - and the "Recent applications" entry - for the RenkuBASIC
	application the user started.

	One stub is built per program and is named after it: with AllInOne.yab next
	to it, the stub is called AllInOne, and starting AllInOne starts AllInOne.yab.
	The program is worked out from the stub's own file name, so no compile-time
	setting is involved (see cppstub/Makefile).

	Each launcher also gets its own application signature, made from its own
	file name: application/x-vnd.renkubasic-launcher.<file name>. Deskbar groups
	running applications by signature, so this gives each launcher its own
	Deskbar entry. If the executable carries an app_signature resource (for
	example one set with the FileTypes add-on), the launcher uses that signature
	instead, so the resource and the constructor argument always agree.

	When the program exits, the launcher quits. When the launcher is quit (from
	its Deskbar entry, for instance), the program is asked to quit and is killed
	if it does not.
*/

#include <Alert.h>
#include <AppFileInfo.h>
#include <Application.h>
#include <Entry.h>
#include <File.h>
#include <FindDirectory.h>
#include <Messenger.h>
#include <Mime.h>
#include <OS.h>
#include <Path.h>
#include <Roster.h>
#include <String.h>
#include <image.h>

#include <errno.h>
#include <spawn.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

extern char** environ;

static const char* kLauncherSignature = "application/x-vnd.renkubasic-launcher";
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
		BEntry parent;
		if (entry.GetParent(&parent) == B_OK) {
			BPath directory(&parent);
			if (directory.InitCheck() == B_OK
				&& TryDirectory(directory.Path(), interpreter))
				return true;
		}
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

/* Work out which program this launcher belongs to. The stub is named after
   the program, so AllInOne starts AllInOne.yab. The program is looked for
   next to the launcher, which is where the unpackaged layout puts it, and
   otherwise in the current directory. */
static void
DefaultProgram(BString& program)
{
	BString name;
	BString directory;

	app_info info;
	if (be_app != NULL && be_app->GetAppInfo(&info) == B_OK) {
		name = info.ref.name;

		BEntry entry(&info.ref);
		BEntry parent;
		if (entry.GetParent(&parent) == B_OK) {
			BPath parentPath(&parent);
			if (parentPath.InitCheck() == B_OK)
				directory = parentPath.Path();
		}
	}

	if (name.IsEmpty()) {
		program.Truncate(0);
		return;
	}

	BString file(name);
	file << ".yab";

	if (!directory.IsEmpty()) {
		BString beside(directory);
		beside << "/" << file;

		struct stat status;
		if (stat(beside.String(), &status) == 0) {
			program = beside;
			return;
		}
	}

	program = file;
}

/* ------------- application signature ---------------- */

/* Find the full path of this executable through its application image. */
static bool
OwnExecutablePath(BString& path)
{
	thread_info threadInfo;
	if (get_thread_info(find_thread(NULL), &threadInfo) != B_OK)
		return false;

	int32 cookie = 0;
	image_info imageInfo;
	while (get_next_image_info(threadInfo.team, &cookie, &imageInfo) == B_OK) {
		if (imageInfo.type == B_APP_IMAGE && imageInfo.name[0] != '\0') {
			path = imageInfo.name;
			return true;
		}
	}

	return false;
}

/* Use the signature from the executable's app_signature resource, if it has
   one and it is a valid application signature. */
static bool
SignatureFromResource(const char* executable, BString& signature)
{
	BFile file(executable, B_READ_ONLY);
	if (file.InitCheck() != B_OK)
		return false;

	BAppFileInfo info;
	if (info.SetTo(&file) != B_OK)
		return false;

	char buffer[B_MIME_TYPE_LENGTH];
	if (info.GetSignature(buffer) != B_OK)
		return false;
	buffer[B_MIME_TYPE_LENGTH - 1] = '\0';

	BString candidate(buffer);
	if (!candidate.StartsWith("application/"))
		return false;

	BMimeType type(candidate.String());
	if (!type.IsValid() || type.IsSupertypeOnly())
		return false;

	signature = candidate;
	return true;
}

/* Make a signature from the executable's file name. Characters that are not
   allowed in a MIME type are replaced by an underscore. */
static bool
DefaultSignature(const char* executable, BString& signature)
{
	BString name;
	if (executable != NULL && executable[0] != '\0') {
		BPath path(executable);
		if (path.InitCheck() == B_OK && path.Leaf() != NULL)
			name = path.Leaf();
	}

	if (name.IsEmpty())
		name = "launcher";

	BString part;
	for (int32 i = 0; i < name.Length(); i++) {
		unsigned char c = (unsigned char)name[i];
		if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
			|| (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_')
			part << (char)c;
		else
			part << '_';
	}

	signature = kLauncherSignature;
	signature << "." << part;

	BMimeType type(signature.String());
	return type.IsValid() && !type.IsSupertypeOnly();
}

/* The resource wins, so that a signature set in FileTypes is honored and
   BApplication does not print a mismatch warning. Otherwise the signature
   is unique to this launcher's file name. */
static void
DetermineSignature(BString& signature)
{
	BString executable;
	if (OwnExecutablePath(executable)) {
		if (SignatureFromResource(executable.String(), signature))
			return;
		if (DefaultSignature(executable.String(), signature))
			return;
	}

	signature = kLauncherSignature;
}

/* ------------- the launcher application ---------------- */

class LauncherApp : public BApplication {
public:
							LauncherApp(const char* signature);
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

			pid_t			fPayloadPid;
			bool			fAttempted;
			bool			fQuitting;
};

LauncherApp::LauncherApp(const char* signature)
	:
	BApplication(signature),
	fPayloadPid(-1),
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
	// This is the one path that starts an interpreter: the command line
	// arrives here as B_ARGV_RECEIVED, and so does a later launch.
	for (int32 i = 1; i < argc; i++)
		StartPayload(argv[i]);
}

void
LauncherApp::ReadyToRun()
{
	// A program given on the command line has already been started:
	// Haiku delivers that command line as B_ARGV_RECEIVED, which arrives
	// before this. If starting one was reported as a problem, stay quiet.
	if (fAttempted)
		return;

	// No program on the command line, which is the normal case when the
	// stub is double-clicked: start the program the stub is named after.
	BString program;
	DefaultProgram(program);
	if (!program.IsEmpty())
		StartPayload(program.String());

	if (fAttempted)
		return;

	// The stub could not be named. Explain why, so that this does not look
	// like a program that starts and then silently disappears.
	(new BAlert("RenkuBASIC",
		"Could not work out which RenkuBASIC program to start.\n\n"
		"This launcher looks for a program file named after itself, for "
		"example AllInOne.yab next to AllInOne. Start it with the program "
		"as its argument, or drop the program onto it.",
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
	if (fAttempted || fQuitting || program == NULL || program[0] == '\0')
		return;

	fAttempted = true;

	BString interpreter;
	if (!FindInterpreter(interpreter)) {
		BString text("Could not find the RenkuBASIC interpreter.\n\n");
		text << "Looked for \"" << kInterpreter << "\" next to the launcher, "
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

	// The interpreter chops its first argument on whitespace and treats
	// "--" as "everything after this belongs to the program", not as the
	// program file. So neither the bare path (it would be split) nor "--"
	// (it would start in direct mode) can be passed as it stands: an empty
	// first argument is skipped by that chopping, which leaves the path as
	// the interpreter's first real argument, spaces and all.
	char* arguments[4];
	arguments[0] = const_cast<char*>(kInterpreter);
	arguments[1] = const_cast<char*>("");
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
main()
{
	BString signature;
	DetermineSignature(signature);

	LauncherApp* launcher = new LauncherApp(signature.String());
	launcher->Run();
	delete launcher;

	return 0;
}
