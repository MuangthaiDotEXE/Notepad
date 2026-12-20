#pragma once

#ifndef FRAME_H
#define FRAME_H

#include <string>
#include <memory>

#include <wx/wx.h>

namespace App
{
	class Frame : public wxFrame
	{
	public:
		Frame(uint32_t width, uint32_t height, std::string title);
		virtual ~Frame() = default;

	private:
		void OnHello(wxCommandEvent& event);
		void OnExit(wxCommandEvent& event);
		void OnAbout(wxCommandEvent& event);
	};
}

#endif
