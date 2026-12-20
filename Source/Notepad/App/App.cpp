#include "App.h"

bool App::App::OnInit()
{
    Frame* frame = new Frame(854u, 480u, "Notepad");
    frame->Show();

    return true;
}
