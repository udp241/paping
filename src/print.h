#include "standard.h"


using namespace std;

#ifdef _WIN32
	#define	PRINT_COLOR_BLUE	1
	#define	PRINT_COLOR_GREEN	2
	#define	PRINT_COLOR_RED		3
	#define	PRINT_COLOR_YELLOW	4
	#define PRINT_COLOR_CYAN	5
	#define PRINT_COLOR_GRAY	6
#else
	#define	PRINT_COLOR_BLUE	1
	#define	PRINT_COLOR_GREEN	2
	#define	PRINT_COLOR_RED		3
	#define	PRINT_COLOR_YELLOW	4
	#define PRINT_COLOR_CYAN	5
	#define PRINT_COLOR_GRAY	6
#endif


struct slice_s
{
	int	Begin;
	int	End;
};


class print_c
{
	private:
		static int initialColors_;

	public:
		static	bool	UseColor;
		
		static void FormattedPrint(int color, pcc_t data);
		static void SetColor(int color);
		static void ResetColor();
};
