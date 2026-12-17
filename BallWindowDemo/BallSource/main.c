#include <windows.h>
#include "../shared/ball_window.h"

int APIENTRY WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command, int show)
{
    (void)previous;
    (void)command;
    return run_ball_window(0, instance, show);
}
