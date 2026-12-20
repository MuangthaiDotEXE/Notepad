#pragma once

#ifndef APP_H
#define APP_H

#include <memory>

#include <wx/wx.h>

#include "Frame/Frame.h"

namespace App
{
	class App : public wxApp
	{
	public:
		App() = default;
		virtual ~App() = default;

		bool OnInit() override;
	};
}

#endif
