#pragma once
#include "DatabaseManager.h"
#include "AuthService.h"
#include "UserAccount.h"

namespace ICPFinalProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for LoginForm
	/// </summary>
	public ref class LoginForm : public System::Windows::Forms::Form
	{
	public:
		LoginForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			authService_ = gcnew AuthService(DatabaseManager::Instance);
			loggedInUser_ = nullptr;
			this->AcceptButton = this->btnLogin;
			this->CancelButton = this->btnCancel;
		}

		property UserAccount^ LoggedInUser
		{
			UserAccount^ get() { return loggedInUser_; }
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~LoginForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::Label^ lblUsername;
	private: System::Windows::Forms::Label^ lblPassword;
	private: System::Windows::Forms::CheckBox^ chkShowPassword;
	private: System::Windows::Forms::Button^ btnLogin;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::TextBox^ txtPassword;


	protected:


	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;
		AuthService^ authService_;
		UserAccount^ loggedInUser_;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblUsername = (gcnew System::Windows::Forms::Label());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->chkShowPassword = (gcnew System::Windows::Forms::CheckBox());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->SuspendLayout();
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16));
			this->lblTitle->Location = System::Drawing::Point(134, 9);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(239, 37);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"UARMS Sign In";
			// 
			// lblUsername
			// 
			this->lblUsername->AutoSize = true;
			this->lblUsername->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			this->lblUsername->Location = System::Drawing::Point(27, 95);
			this->lblUsername->Name = L"lblUsername";
			this->lblUsername->Size = System::Drawing::Size(119, 26);
			this->lblUsername->TabIndex = 1;
			this->lblUsername->Text = L"Username:";
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			this->lblPassword->Location = System::Drawing::Point(27, 157);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(114, 26);
			this->lblPassword->TabIndex = 2;
			this->lblPassword->Text = L"Password:";
			// 
			// chkShowPassword
			// 
			this->chkShowPassword->AutoSize = true;
			this->chkShowPassword->Location = System::Drawing::Point(172, 218);
			this->chkShowPassword->Name = L"chkShowPassword";
			this->chkShowPassword->Size = System::Drawing::Size(147, 24);
			this->chkShowPassword->TabIndex = 3;
			this->chkShowPassword->Text = L"Show password";
			this->chkShowPassword->UseVisualStyleBackColor = true;
			this->chkShowPassword->CheckedChanged += gcnew System::EventHandler(this, &LoginForm::chkShowPassword_CheckedChanged);
			// 
			// btnLogin
			// 
			this->btnLogin->Location = System::Drawing::Point(78, 281);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->Size = System::Drawing::Size(142, 32);
			this->btnLogin->TabIndex = 4;
			this->btnLogin->Text = L"Login";
			this->btnLogin->UseVisualStyleBackColor = true;
			this->btnLogin->Click += gcnew System::EventHandler(this, &LoginForm::btnLogin_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(281, 281);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(142, 32);
			this->btnCancel->TabIndex = 5;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &LoginForm::btnCancel_Click);
			// 
			// txtUsername
			// 
			this->txtUsername->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			this->txtUsername->Location = System::Drawing::Point(172, 97);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(281, 32);
			this->txtUsername->TabIndex = 6;
			// 
			// txtPassword
			// 
			this->txtPassword->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			this->txtPassword->Location = System::Drawing::Point(172, 159);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->PasswordChar = '*';
			this->txtPassword->Size = System::Drawing::Size(281, 32);
			this->txtPassword->TabIndex = 7;
			this->txtPassword->TextChanged += gcnew System::EventHandler(this, &LoginForm::txtPassword_TextChanged);
			// 
			// LoginForm
			// 
			this->AcceptButton = this->btnLogin;
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(496, 366);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->txtUsername);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnLogin);
			this->Controls->Add(this->chkShowPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->lblUsername);
			this->Controls->Add(this->lblTitle);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->Name = L"LoginForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS - Login";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void chkShowPassword_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
			   txtPassword->PasswordChar = chkShowPassword->Checked ? '\0' : '*';
		   }
	private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
			   String^ username = txtUsername->Text->Trim();
			   String^ password = txtPassword->Text;

			   if (String::IsNullOrWhiteSpace(username)) {
				   MessageBox::Show(
					   L"Please enter your username.",
					   L"Validation",
					   MessageBoxButtons::OK,
					   MessageBoxIcon::Warning
				   );
				   txtUsername->Focus();
				   return;
			   }

			   if (String::IsNullOrEmpty(password)) {
				   MessageBox::Show(
					   L"Please enter your password.",
					   L"Validation",
					   MessageBoxButtons::OK,
					   MessageBoxIcon::Warning
				   );
				   txtPassword->Focus();
				   return;
			   }

			   DatabaseManager^ db = DatabaseManager::Instance;
			   if (!db->IsConnected() && !db->Connect()) {
				   String^ errMsg = String::IsNullOrWhiteSpace(db->LastError)
					   ? L"Could not connect to the database."
					   : db->LastError;
				   MessageBox::Show(
					   errMsg,
					   L"Database Connection Error",
					   MessageBoxButtons::OK,
					   MessageBoxIcon::Error
				   );
				   return;
			   }

			   UserAccount^ account = authService_->Login(username, password);
			   if (account == nullptr) {
				   MessageBox::Show(
					   L"Invalid username, password, or inactive account.",
					   L"Authentication Failed",
					   MessageBoxButtons::OK,
					   MessageBoxIcon::Error
				   );
				   txtPassword->Clear();
				   txtPassword->Focus();
				   return;
			   }

			   loggedInUser_ = account;
			   this->DialogResult = System::Windows::Forms::DialogResult::OK;
			   this->Close();
		   }
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	loggedInUser_ = nullptr;
	this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
	this->Close();
}

private: System::Void txtPassword_TextChanged(System::Object^ sender, System::EventArgs^ e) {
}
};
}
