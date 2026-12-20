#include "Frame.h"

namespace
{
	enum
	{
		ID_HELLO = 1
	};
}

App::Frame::Frame(uint32_t width, uint32_t height, std::string title)
	: wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(width, height))
{
	wxMenu* menuFile = new wxMenu;
	menuFile->Append(ID_HELLO, "&Hello...\tCtrl-H",
		"Help string shown in status bar for this menu item");
	menuFile->AppendSeparator();
	menuFile->Append(wxID_EXIT);

	wxMenu* menuHelp = new wxMenu;
	menuHelp->Append(wxID_ABOUT);

	wxMenuBar* menuBar = new wxMenuBar;
	menuBar->Append(menuFile, "&File");
	menuBar->Append(menuHelp, "&Help");

	SetMenuBar(menuBar);

	CreateStatusBar();
	SetStatusText("Welcome to wxWidgets!");

	Bind(wxEVT_MENU, &Frame::OnHello, this, ID_HELLO);
	Bind(wxEVT_MENU, &Frame::OnAbout, this, wxID_ABOUT);
	Bind(wxEVT_MENU, &Frame::OnExit, this, wxID_EXIT);
}

void App::Frame::OnHello(wxCommandEvent& event)
{
	wxLogMessage("Hello World from wxWidgets!");
}

void App::Frame::OnExit(wxCommandEvent& event)
{
	Close(true);
}

void App::Frame::OnAbout(wxCommandEvent& event)
{
	wxMessageBox("This is a wxWidgets Hello World example", "About Hello World", wxOK | wxICON_INFORMATION);
}
