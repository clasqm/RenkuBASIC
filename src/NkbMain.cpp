/*
	RenkuBASIC --- a BASIC programming language for RenkuOS

	NkbMain.cpp --- application entry point

	Based on yab by Jan Bungeroth and later contributors.
	This file is part of RenkuBASIC and may be copied only
	under the terms of either the Artistic License or
	the GNU General Public License (GPL).
*/

#include <File.h>
#include <String.h>
#include <stdio.h>
#include "NkbInterface.h"

/*
	A program may choose its own application signature with a comment on one
	of its first lines, for example:

		#mimetype "application/x-vnd.Pong.yab"

	or, equivalently:

		// mimetype "application/x-vnd.myapp"

	Programs that do not do so share the default signature below. Use a
	signature of your own whenever the program has to run next to another
	RenkuBASIC program, because two applications cannot share a signature.
*/
static const char* DEFAULT_APPLICATION_SIGNATURE = "application/x-vnd.renkubasic-app";

/*
	If line is a comment that mentions mimetype followed by a quoted string,
	copy that string into signature and return true.
*/
static bool SignatureFromComment(const char* line, BString& signature)
{
	const char* text = line;

	while (*text == ' ' || *text == '\t')
		text++;

	if (*text == '#')
		text++;
	else if (text[0] == '/' && text[1] == '/')
		text += 2;
	else
		return false;

	BString comment(text);
	int32 position = comment.IFindFirst("mimetype");
	if (position < 0)
		return false;

	int32 quote1 = comment.FindFirst("\"", position);
	if (quote1 < 0)
		return false;

	int32 quote2 = comment.FindFirst("\"", quote1 + 1);
	if (quote2 <= quote1 + 1)
		return false;

	signature.SetTo("");
	comment.CopyInto(signature, quote1 + 1, quote2 - quote1 - 1);
	return signature.Length() > 0;
}

/*
	Look for a signature comment near the start of the first argument that is
	a readable program file. Empty and option arguments are skipped: the
	launcher stub passes an empty first argument before the program path.
*/
static void ReadSignature(int argc, char** argv, BString& signature)
{
	for (int i = 1; i < argc; i++) {
		if (argv[i] == NULL || argv[i][0] == '\0' || argv[i][0] == '-')
			continue;

		BFile file(argv[i], B_READ_ONLY);
		if (file.InitCheck() != B_OK)
			continue;

		char readData[1024];
		ssize_t length = file.Read(readData, sizeof(readData) - 1);
		if (length <= 0)
			continue;
		readData[length] = '\0';

		BString program(readData);
		int32 start = 0;
		while (start < program.Length()) {
			int32 end = program.FindFirst('\n', start);
			if (end < 0)
				end = program.Length();

			BString line;
			program.CopyInto(line, start, end - start);
			if (SignatureFromComment(line.String(), signature))
				return;

			start = end + 1;
		}
	}
}

int main(int argc, char** argv)
{
	int ret;

	BString signature(DEFAULT_APPLICATION_SIGNATURE);
	ReadSignature(argc, argv, signature);

	YabInterface *yabInterface = new YabInterface(argc, argv, signature.String());
	yabInterface->Run();
	ret = yabInterface->GetErrorCode();
	delete yabInterface;
	return ret;
}
