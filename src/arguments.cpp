#include "standard.h"


using namespace std;


void arguments_c::PrintBanner()
{
	const char* title = "Rhino's TCP Ping Tool";
	const int   width = 70;
	int titleLen = (int)strlen(title);
	int padding  = (width - titleLen - 2) / 2;

	print_c::SetColor(PRINT_COLOR_CYAN);
	for (int i = 0; i < width; i++) cout << "*";
	cout << endl;

	cout << "*";
	for (int i = 0; i < padding; i++) cout << " ";
	cout << title;
	for (int i = 0; i < (width - titleLen - padding - 2); i++) cout << " ";
	cout << "*" << endl;

	for (int i = 0; i < width; i++) cout << "*";
	print_c::ResetColor();
	cout << endl;

	print_c::SetColor(PRINT_COLOR_GRAY);
	cout << "  paping v" << VERSION << " - Copyright (c) " << YEAR << " " << AUTHOR;
	print_c::ResetColor();
	cout << endl << endl;
}


void arguments_c::PrintUsage()
{
	cout << i18n_c::GetString(STRING_USAGE) << endl;
}


int	arguments_c::Process(int argc, pc_t argv[], arguments_c &arguments)
{
	int		result			= 0;
	int		value			= 0;
	bool	anyMatch		= false;
	bool	gotDestination	= false;

	arguments.Port		= 0;
	arguments.Count		= 0;
	arguments.Timeout	= 1000;
	arguments.Type		= IPPROTO_TCP;
	arguments.Continous	= true;
	arguments.UseColor	= true;

	for (int i=1; i<argc; i++)
	{
		anyMatch	= false;

		if (!strcmp(argv[i], "-?") || !strcmp(argv[i], "-h") || !strcmp(argv[i], "--help"))
		{
			arguments_c::PrintUsage();
			exit(0);
		}
		if ((result = arguments_c::match(i, argc, argv, "-p", "--port", true, arguments.Port, anyMatch)) != SUCCESS) return result;
		if ((result = arguments_c::match(i, argc, argv, "-c", "--count", true, arguments.Count, anyMatch)) != SUCCESS) return result;
		if ((result = arguments_c::match(i, argc, argv, "-t", "--timeout", true, arguments.Timeout, anyMatch)) != SUCCESS) return result;

		if (anyMatch)
		{
			i++;
			continue;
		}

		if ((result = arguments_c::match(i, argc, argv, NULL, "--nocolor", false, value, anyMatch)) != SUCCESS) return result;
		if (value == 1) arguments.UseColor = false;


		if (!anyMatch)
		{
			if (!gotDestination)
			{
				gotDestination			= true;
				arguments.Destination	= argv[i];
			}
			else
			{
				return ERROR_INVALIDARGUMENTS;
			}
		}
	}

	if (arguments.Count <= 0)
	{
		arguments.Count		= -1;
		arguments.Continous = true;
	}
	else
	{
		arguments.Continous = false;
	}

	if (arguments.Port <= 0 || arguments.Port > 65535) return ERROR_INVALIDARGUMENTS;
	if (arguments.Timeout <= 0) return ERROR_INVALIDARGUMENTS;
	if (!gotDestination) return ERROR_INVALIDARGUMENTS;

	return SUCCESS;
}


int	arguments_c::match(int pos, int total, pc_t argv[], pcc_t shortName, pcc_t longName, bool expectedValue, int &value, bool &anyMatch)
{
	if	(
				(	shortName != NULL						&&
					strlen(shortName) == strlen(argv[pos])	&&
					!strcmp(shortName, argv[pos]))
			||	(	longName != NULL						&&
					strlen(longName) == strlen(argv[pos])	&&
					!strcmp(longName, argv[pos]))
		)
		{
			anyMatch = true;

			if (expectedValue)
			{
				if (pos+1 == total) return ERROR_INVALIDARGUMENTS;
				char	*end = NULL;
				long	parsed	= strtol(argv[pos+1], &end, 10);

				if (end == argv[pos+1] || *end != 0 || parsed > 2147483647L) return ERROR_INVALIDARGUMENTS;
				value	= (int)parsed;
			}
			else
			{
				value = 1;
			}

			return SUCCESS;
		}

	if (!expectedValue) value = 0;

	return SUCCESS;
}
