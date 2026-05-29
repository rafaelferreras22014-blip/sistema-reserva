#include <wx/image.h>
#include "Application.h"
#include "VPrincipal.h"

IMPLEMENT_APP(Application)

bool Application::OnInit() {
	m_sistema = new Sistema();
	VPrincipal *win = new VPrincipal(m_sistema);
	win->Show();
	return true;
}

