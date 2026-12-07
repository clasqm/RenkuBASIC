/*
	RenkuBASIC --- a BASIC programming language for RenkuOS

	NkbMain.cpp --- application entry point

	Based on yab by Jan Bungeroth and later contributors.
	This file is part of RenkuBASIC and may be copied only
	under the terms of either the Artistic License or
	the GNU General Public License (GPL).
*/

#include <stdio.h>
#include "NkbInterface.h"

/*
	RenkuBASIC is interpreter-only. It registers itself under its own
	signature instead of reading a signature from the program file, so
	application/x-vnd.yab-app is no longer required.
*/
static const char* APPLICATION_SIGNATURE = "application/x-vnd.renkubasic";

int main(int argc, char** argv)
{
	int ret;

	YabInterface *yabInterface = new YabInterface(argc, argv, APPLICATION_SIGNATURE);
	yabInterface->Run();
	ret = yabInterface->GetErrorCode();
	delete yabInterface;
	return ret;
}
