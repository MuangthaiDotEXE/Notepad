#include "Frame.h"

namespace
{
	enum
	{
		ID_HELLO      = 1,
		ID_NEW        = 2,
		ID_NEW_WINDOW = 3,
		ID_OPEN       = 4,
		ID_SAVE       = 5,
		ID_SAVE_ALL   = 6,
		ID_UNDO       = 11,
		ID_CUT        = 12,
		ID_COPY       = 13,
		ID_PASTE      = 14,
		ID_DELETE     = 15,
	};
}

App::Frame::Frame(uint32_t width, uint32_t height, const std::string& title)
	: wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(width, height)),
	width(width),
	height(height),
	title(title)
{
	wxMenu* menuFile = new wxMenu;
	menuFile->Append(ID_NEW,        "&New\tCtrl-N");
	menuFile->Append(ID_NEW_WINDOW, "&New window\tCtrl-Shift-N");
	menuFile->Append(ID_OPEN,       "&Open\tCtrl-O");
	menuFile->Append(ID_SAVE,       "&Save\tCtrl-S");
	menuFile->Append(ID_SAVE_ALL,   "&Save all\tCtrl-Shift-S");
	menuFile->AppendSeparator();
	menuFile->Append(wxID_EXIT,     "&Exit\tAlt-F4");

	wxMenu* menuEdit = new wxMenu;
	menuEdit->Append(ID_UNDO,   "&Undo\tCtrl-Z");
	menuEdit->AppendSeparator();
	menuEdit->Append(ID_CUT,    "&Cut\tCtrl-X");
	menuEdit->Append(ID_COPY,   "&Copy\tCtrl-C");
	menuEdit->Append(ID_PASTE,  "&Paste\tCtrl-V");
	menuEdit->Append(ID_DELETE, "&Delete\tDel");

	wxMenu* menuView = new wxMenu;

	wxMenu* menuHelp = new wxMenu;
	menuHelp->Append(ID_HELLO, "&Hello...\tCtrl-H");
	menuHelp->Append(wxID_ABOUT);

	wxMenuBar* menuBar = new wxMenuBar;
	menuBar->Append(menuFile, "&File");
	menuBar->Append(menuEdit, "&Edit");
	menuBar->Append(menuView, "&View");
	menuBar->Append(menuHelp, "&Help");

	SetMenuBar(menuBar);
	//CreateStatusBar();
	//SetStatusText("Text", 0);

	textArea = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_RICH2 | wxBORDER_NONE);

	Bind(wxEVT_MENU, &Frame::OnHello,        this, ID_HELLO);
	Bind(wxEVT_MENU, &Frame::OnNewFile,      this, ID_NEW);
	Bind(wxEVT_MENU, &Frame::OnNewWindow,    this, ID_NEW_WINDOW);
	Bind(wxEVT_MENU, &Frame::OnOpenFile,     this, ID_OPEN);
	Bind(wxEVT_MENU, &Frame::OnSaveFile,     this, ID_SAVE);
	Bind(wxEVT_MENU, &Frame::OnSaveAllFiles, this, ID_SAVE_ALL);
	Bind(wxEVT_MENU, &Frame::OnUndo,         this, ID_UNDO);
	Bind(wxEVT_MENU, &Frame::OnCut,          this, ID_CUT);
	Bind(wxEVT_MENU, &Frame::OnCopy,         this, ID_COPY);
	Bind(wxEVT_MENU, &Frame::OnPaste,        this, ID_PASTE);
	Bind(wxEVT_MENU, &Frame::OnDelete,       this, ID_DELETE);
	Bind(wxEVT_MENU, &Frame::OnAbout,        this, wxID_ABOUT);
	Bind(wxEVT_MENU, &Frame::OnExit,         this, wxID_EXIT);
}

void App::Frame::OnHello(wxCommandEvent& event)
{
	wxLogMessage("Hello World from wxWidgets!");
}

void App::Frame::OnNewFile(wxCommandEvent& event)
{
	textArea->Clear();
	currentFilePath.Clear();
	SetTitle(title);
}

void App::Frame::OnNewWindow(wxCommandEvent& event)
{
	Frame* frame = new Frame(width, height, title);
	frame->Show(true);
}

void App::Frame::OnOpenFile(wxCommandEvent& event)
{
	wxFileDialog openFileDialog(this, "Open Text File", "", "", "Text files (*.txt)|*.txt|All files (*.*)|*.*", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
	if (openFileDialog.ShowModal() == wxID_CANCEL) return;

	currentFilePath = openFileDialog.GetPath();

	if (textArea->LoadFile(currentFilePath))
		SetTitle(openFileDialog.GetFilename() + " - " + title);
	else
		wxLogError("Cannot open file: '%s'", currentFilePath);
}

void App::Frame::OnSaveFile(wxCommandEvent& event)
{
	if (currentFilePath.IsEmpty())
	{
		wxFileDialog saveFileDialog(this, "Save Text File", "", "Untitled.txt", "Text files (*.txt)|*.txt|All files (*.*)|*.*", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

		if (saveFileDialog.ShowModal() == wxID_CANCEL) return;

		currentFilePath = saveFileDialog.GetPath();
		SetTitle(saveFileDialog.GetFilename() + " - " + title);
	}

	if (!textArea->SaveFile(currentFilePath))
		wxLogError("Cannot save current contents in file: '%s'", currentFilePath);
}

void App::Frame::OnSaveAllFiles(wxCommandEvent& event)
{
	wxLogMessage("Files saved!");
}

void App::Frame::OnUndo(wxCommandEvent& event)
{
	textArea->Undo();
}

void App::Frame::OnCut(wxCommandEvent& event)
{
	textArea->Cut();
}

void App::Frame::OnCopy(wxCommandEvent& event)
{
	textArea->Copy();
}

void App::Frame::OnPaste(wxCommandEvent& event)
{
	textArea->Paste();
}

void App::Frame::OnDelete(wxCommandEvent& event)
{
	textArea->Remove(textArea->GetInsertionPoint(), textArea->GetInsertionPoint() + 1);
}

void App::Frame::OnAbout(wxCommandEvent& event)
{
	const wxString message = R"(Notepad v1.0.0
	Lorem ipsum
	)";

	wxMessageBox(message, "About", wxOK | wxICON_INFORMATION);
}

void App::Frame::OnExit(wxCommandEvent& event)
{
	Close(true);
}
