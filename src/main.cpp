#include "LoginForm.h"
#include "../MainForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<String^>^ args) {
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	while (true) {
		ICPFinalProject::LoginForm^ loginForm = gcnew ICPFinalProject::LoginForm();
		if (loginForm->ShowDialog() != System::Windows::Forms::DialogResult::OK ||
			loginForm->LoggedInUser == nullptr) {
			break;
		}

		ICPFinalProject::MainForm^ mainForm = gcnew ICPFinalProject::MainForm(loginForm->LoggedInUser);
		Application::Run(mainForm);
	}

	return 0;
}