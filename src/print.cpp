#include "standard.h"


using namespace std;


int print_c::initialColors_ = 0;


void print_c::FormattedPrint(int color, pcc_t data)
{
	slice_s		slices[8];
	pc_t		slice;
	int			length	= strlen(data);

	bool		began	= true;
	int			count	= 0;

	slice = new char[length + 1];

	if (slice == NULL)
	{
		cerr << "ERROR: OUT OF MEMORY" << endl;
		return;
	}

	slices[0].Begin = 0;

	for (int i=0; i < length; i++)
	{

		if (data[i] == '$')
		{
			if (!began)
			{
				slices[count].Begin = i;
			}
			else
			{
				slices[count++].End = i;
			}

			began = !began;
		}
	}

	slices[count++].End = length;

	for (int i = 0; i < count; i++)
	{
		int pos = 0;
		int j = 0;

		if (slices[i].Begin != 0) slices[i].Begin++;

		for (j = slices[i].Begin; j < slices[i].End; j++)
		{
			slice[pos++] = data[j];
		}

		slice[pos] = '\0';
		cout << slice;


		pos = 0;

		if (color != 0) print_c::SetColor(color);

		for (int j = slices[i].End + 1; j < slices[i+1].Begin; j++)
		{
			if (j < length)
				slice[pos++] = data[j];
		}

		slice[pos] = '\0';
		cout << slice;

		if (color != 0) print_c::ResetColor();
	}

	if (color != 0) print_c::ResetColor();

	delete[] slice;

	slice = NULL;
}



void print_c::SetColor(int color)
{
#ifdef _WIN32
	/* Enable VT processing once so ANSI escapes work in the Windows console. */
	if (print_c::initialColors_ == 0)
	{
		HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
		DWORD mode = 0;
		if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
		{
			SetConsoleMode(h, mode | 0x0004 /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */);
		}
		print_c::initialColors_ = 1;
	}
#endif

	switch (color)
	{
		case PRINT_COLOR_RED:    printf("\x1b[1;38;5;203m"); break;
		case PRINT_COLOR_GREEN:  printf("\x1b[1;38;5;120m"); break;
		case PRINT_COLOR_YELLOW: printf("\x1b[1;38;5;221m"); break;
		case PRINT_COLOR_BLUE:   printf("\x1b[1;38;5;111m"); break;
		case PRINT_COLOR_CYAN:   printf("\x1b[1;38;5;87m");  break;
		case PRINT_COLOR_GRAY:   printf("\x1b[38;5;245m");   break;
		default: break;
	}
	fflush(stdout);
}


void  print_c::ResetColor()
{
	printf("\x1b[0m");
	fflush(stdout);
}
