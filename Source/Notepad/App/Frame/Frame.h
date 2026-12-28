#pragma once

#ifndef FRAME_H
#define FRAME_H

#include <print>
#include <cstdio>
#include <string>
#include <memory>

#include <wx/wx.h>

namespace App
{
	class Frame : public wxFrame
	{
	private:
		uint32_t width, height;
		std::string title;

		wxTextCtrl* textArea;
		wxString currentFilePath;

	public:
		Frame(uint32_t width = 854u, uint32_t height = 480u, const std::string& title = "Application");
		virtual ~Frame() = default;

	private:
		void OnHello(wxCommandEvent& event);
		void OnNewFile(wxCommandEvent& event);
		void OnNewWindow(wxCommandEvent& event);
		void OnOpenFile(wxCommandEvent& event);
		void OnSaveFile(wxCommandEvent& event);
		void OnSaveAllFiles(wxCommandEvent& event);
		void OnUndo(wxCommandEvent& event);
		void OnCut(wxCommandEvent& event);
		void OnCopy(wxCommandEvent& event);
		void OnPaste(wxCommandEvent& event);
		void OnDelete(wxCommandEvent& event);
		void OnAbout(wxCommandEvent& event);
		void OnExit(wxCommandEvent& event);
	};
}

#endif
