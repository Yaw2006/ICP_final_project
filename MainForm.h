#pragma once
#include "DatabaseManager.h"
#include "UserAccount.h"
#include "AcademicService.h"
#include "EnrollmentService.h"
#include "BillingService.h"
#include "AuthService.h"
#include "Person.h"
#include "Student.h"
#include "Faculty.h"

namespace ICPFinalProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MainForm
	/// </summary>
	public ref class MainForm : public System::Windows::Forms::Form
	{

	public:
		MainForm(UserAccount^ currentUser)
		{
			InitializeComponent();
			currentUser_ = currentUser;

			DatabaseManager^ db = DatabaseManager::Instance;
			academicSvc_ = gcnew AcademicService(db);
			enrollmentSvc_ = gcnew EnrollmentService(db);
			billingSvc_ = gcnew BillingService(db);
			authSvc_ = gcnew AuthService(db);

			ApplyUserSession();
			InitializeAcademicTab();
			InitializeEnrollmentTab();
			InitializeBillingTab();
			InitializeAccountsTab();


		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MainForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Panel^ pnlHeader;
	protected:

	private: System::Windows::Forms::Button^ btnLogout;
	protected:

	private: System::Windows::Forms::Label^ lblRoleInfo;
	private: System::Windows::Forms::Label^ lblWelcome;
	private: System::Windows::Forms::TabControl^ tabMain;
	private: System::Windows::Forms::TabPage^ tabAcademic;
	private: System::Windows::Forms::Panel^ pnlAcademicWorkspace;

	private: System::Windows::Forms::TabPage^ tabEnrollment;
	private: System::Windows::Forms::TabPage^ tabBilling;
	private: System::Windows::Forms::TabPage^ tabAccounts;
	private: System::Windows::Forms::Panel^ pnlEnrollmentWorkspace;
	private: System::Windows::Forms::Panel^ pnlBillingWorkspace;
	private: System::Windows::Forms::Panel^ pnlAccountsWorkspace;






	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;
	
		UserAccount^ currentUser_;
		AcademicService^ academicSvc_;
		EnrollmentService^ enrollmentSvc_;
		BillingService^ billingSvc_;
	private: System::Windows::Forms::Panel^ pnlAcademicToolbar;
	private: System::Windows::Forms::Button^ btnAcademicRefresh;
	private: System::Windows::Forms::ComboBox^ cmbAcademicEntity;
	private: System::Windows::Forms::Panel^ pnlAcademicEditor;
	private: System::Windows::Forms::TextBox^ txtAcadField1;
	private: System::Windows::Forms::Button^ btnAcademicAdd;
	private: System::Windows::Forms::TextBox^ txtAcadField3;
	private: System::Windows::Forms::TextBox^ txtAcadField2;
	private: System::Windows::Forms::Button^ btnAcademicUpdate;
	private: System::Windows::Forms::DataGridView^ dgvAcademic;
	private: System::Windows::Forms::Button^ btnAcademicDelete;
	private: System::Windows::Forms::Panel^ pnlEnrollToolbar;
	private: System::Windows::Forms::Panel^ pnlEnrollEditor;
	private: System::Windows::Forms::TextBox^ txtEnrollStudentId;
	private: System::Windows::Forms::Button^ btnEnrollLoad;
	private: System::Windows::Forms::ComboBox^ cmbEnrollMode;
	private: System::Windows::Forms::TextBox^ txtEnrollScore;
	private: System::Windows::Forms::TextBox^ txtEnrollSemesterId;
	private: System::Windows::Forms::TextBox^ txtEnrollCourseCode;
	private: System::Windows::Forms::Button^ btnEnrollStudent;
	private: System::Windows::Forms::DataGridView^ dgvEnrollment;

	private: System::Windows::Forms::Button^ btnViewTranscript;
	private: System::Windows::Forms::Button^ btnRecordGrade;
	private: System::Windows::Forms::Button^ btnDropEnrollment;
	private: System::Windows::Forms::Panel^ pnlBillingToolbar;
	private: System::Windows::Forms::Button^ btnBillingLoad;

	private: System::Windows::Forms::TextBox^ txtBillingLookupId;
	private: System::Windows::Forms::ComboBox^ cmbBillingMode;
	private: System::Windows::Forms::Panel^ pnlBillingEditor;
	private: System::Windows::Forms::TextBox^ txtBillingStudentId;
	private: System::Windows::Forms::TextBox^ txtBillingSemesterId;
	private: System::Windows::Forms::TextBox^ txtBillingAmountDue;
	private: System::Windows::Forms::Button^ btnBillingCreate;

	private: System::Windows::Forms::TextBox^ txtBillingPaymentAmount;
	private: System::Windows::Forms::Button^ btnBillingPay;
private: System::Windows::Forms::DataGridView^ dgvBilling;
private: System::Windows::Forms::Button^ btnBillingDelete;
private: System::Windows::Forms::Button^ btnBillingUpdateDue;
private: System::Windows::Forms::Panel^ pnlAccountsToolbar;
private: System::Windows::Forms::Button^ btnAcctToggleActive;
private: System::Windows::Forms::Button^ btnAcctLookup;
private: System::Windows::Forms::TextBox^ txtAcctUsername;
private: System::Windows::Forms::Panel^ pnlAccountsEditor;
private: System::Windows::Forms::TextBox^ txtAcctLastName;
private: System::Windows::Forms::TextBox^ txtAcctFirstName;
private: System::Windows::Forms::Button^ btnAcctRegisterFaculty;

private: System::Windows::Forms::Button^ button1;
private: System::Windows::Forms::TextBox^ txtAcctPassword;
private: System::Windows::Forms::TextBox^ txtAcctEmail;
private: System::Windows::Forms::DataGridView^ dgvAccounts;
private: System::Windows::Forms::Button^ btnAcctChangePassword;




		   AuthService^ authSvc_;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->pnlHeader = (gcnew System::Windows::Forms::Panel());
			this->lblWelcome = (gcnew System::Windows::Forms::Label());
			this->btnLogout = (gcnew System::Windows::Forms::Button());
			this->lblRoleInfo = (gcnew System::Windows::Forms::Label());
			this->tabMain = (gcnew System::Windows::Forms::TabControl());
			this->tabAcademic = (gcnew System::Windows::Forms::TabPage());
			this->pnlAcademicWorkspace = (gcnew System::Windows::Forms::Panel());
			this->dgvAcademic = (gcnew System::Windows::Forms::DataGridView());
			this->pnlAcademicEditor = (gcnew System::Windows::Forms::Panel());
			this->btnAcademicDelete = (gcnew System::Windows::Forms::Button());
			this->btnAcademicUpdate = (gcnew System::Windows::Forms::Button());
			this->btnAcademicAdd = (gcnew System::Windows::Forms::Button());
			this->txtAcadField3 = (gcnew System::Windows::Forms::TextBox());
			this->txtAcadField2 = (gcnew System::Windows::Forms::TextBox());
			this->txtAcadField1 = (gcnew System::Windows::Forms::TextBox());
			this->pnlAcademicToolbar = (gcnew System::Windows::Forms::Panel());
			this->btnAcademicRefresh = (gcnew System::Windows::Forms::Button());
			this->cmbAcademicEntity = (gcnew System::Windows::Forms::ComboBox());
			this->tabEnrollment = (gcnew System::Windows::Forms::TabPage());
			this->pnlEnrollmentWorkspace = (gcnew System::Windows::Forms::Panel());
			this->dgvEnrollment = (gcnew System::Windows::Forms::DataGridView());
			this->pnlEnrollEditor = (gcnew System::Windows::Forms::Panel());
			this->btnViewTranscript = (gcnew System::Windows::Forms::Button());
			this->btnRecordGrade = (gcnew System::Windows::Forms::Button());
			this->btnDropEnrollment = (gcnew System::Windows::Forms::Button());
			this->btnEnrollStudent = (gcnew System::Windows::Forms::Button());
			this->txtEnrollScore = (gcnew System::Windows::Forms::TextBox());
			this->txtEnrollSemesterId = (gcnew System::Windows::Forms::TextBox());
			this->txtEnrollCourseCode = (gcnew System::Windows::Forms::TextBox());
			this->txtEnrollStudentId = (gcnew System::Windows::Forms::TextBox());
			this->pnlEnrollToolbar = (gcnew System::Windows::Forms::Panel());
			this->btnEnrollLoad = (gcnew System::Windows::Forms::Button());
			this->cmbEnrollMode = (gcnew System::Windows::Forms::ComboBox());
			this->tabBilling = (gcnew System::Windows::Forms::TabPage());
			this->pnlBillingWorkspace = (gcnew System::Windows::Forms::Panel());
			this->dgvBilling = (gcnew System::Windows::Forms::DataGridView());
			this->pnlBillingEditor = (gcnew System::Windows::Forms::Panel());
			this->btnBillingDelete = (gcnew System::Windows::Forms::Button());
			this->btnBillingUpdateDue = (gcnew System::Windows::Forms::Button());
			this->btnBillingPay = (gcnew System::Windows::Forms::Button());
			this->btnBillingCreate = (gcnew System::Windows::Forms::Button());
			this->txtBillingPaymentAmount = (gcnew System::Windows::Forms::TextBox());
			this->txtBillingAmountDue = (gcnew System::Windows::Forms::TextBox());
			this->txtBillingSemesterId = (gcnew System::Windows::Forms::TextBox());
			this->txtBillingStudentId = (gcnew System::Windows::Forms::TextBox());
			this->pnlBillingToolbar = (gcnew System::Windows::Forms::Panel());
			this->btnBillingLoad = (gcnew System::Windows::Forms::Button());
			this->txtBillingLookupId = (gcnew System::Windows::Forms::TextBox());
			this->cmbBillingMode = (gcnew System::Windows::Forms::ComboBox());
			this->tabAccounts = (gcnew System::Windows::Forms::TabPage());
			this->pnlAccountsWorkspace = (gcnew System::Windows::Forms::Panel());
			this->dgvAccounts = (gcnew System::Windows::Forms::DataGridView());
			this->pnlAccountsEditor = (gcnew System::Windows::Forms::Panel());
			this->btnAcctChangePassword = (gcnew System::Windows::Forms::Button());
			this->btnAcctRegisterFaculty = (gcnew System::Windows::Forms::Button());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->txtAcctPassword = (gcnew System::Windows::Forms::TextBox());
			this->txtAcctEmail = (gcnew System::Windows::Forms::TextBox());
			this->txtAcctLastName = (gcnew System::Windows::Forms::TextBox());
			this->txtAcctFirstName = (gcnew System::Windows::Forms::TextBox());
			this->pnlAccountsToolbar = (gcnew System::Windows::Forms::Panel());
			this->btnAcctToggleActive = (gcnew System::Windows::Forms::Button());
			this->btnAcctLookup = (gcnew System::Windows::Forms::Button());
			this->txtAcctUsername = (gcnew System::Windows::Forms::TextBox());
			this->pnlHeader->SuspendLayout();
			this->tabMain->SuspendLayout();
			this->tabAcademic->SuspendLayout();
			this->pnlAcademicWorkspace->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAcademic))->BeginInit();
			this->pnlAcademicEditor->SuspendLayout();
			this->pnlAcademicToolbar->SuspendLayout();
			this->tabEnrollment->SuspendLayout();
			this->pnlEnrollmentWorkspace->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEnrollment))->BeginInit();
			this->pnlEnrollEditor->SuspendLayout();
			this->pnlEnrollToolbar->SuspendLayout();
			this->tabBilling->SuspendLayout();
			this->pnlBillingWorkspace->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBilling))->BeginInit();
			this->pnlBillingEditor->SuspendLayout();
			this->pnlBillingToolbar->SuspendLayout();
			this->tabAccounts->SuspendLayout();
			this->pnlAccountsWorkspace->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAccounts))->BeginInit();
			this->pnlAccountsEditor->SuspendLayout();
			this->pnlAccountsToolbar->SuspendLayout();
			this->SuspendLayout();
			// 
			// pnlHeader
			// 
			this->pnlHeader->Controls->Add(this->lblWelcome);
			this->pnlHeader->Controls->Add(this->btnLogout);
			this->pnlHeader->Controls->Add(this->lblRoleInfo);
			this->pnlHeader->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlHeader->Location = System::Drawing::Point(0, 0);
			this->pnlHeader->Name = L"pnlHeader";
			this->pnlHeader->Size = System::Drawing::Size(894, 50);
			this->pnlHeader->TabIndex = 0;
			// 
			// lblWelcome
			// 
			this->lblWelcome->AutoSize = true;
			this->lblWelcome->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblWelcome->Location = System::Drawing::Point(16, 15);
			this->lblWelcome->Name = L"lblWelcome";
			this->lblWelcome->Size = System::Drawing::Size(141, 28);
			this->lblWelcome->TabIndex = 0;
			this->lblWelcome->Text = L"Welcome, User";
			// 
			// btnLogout
			// 
			this->btnLogout->Location = System::Drawing::Point(780, 10);
			this->btnLogout->Name = L"btnLogout";
			this->btnLogout->Size = System::Drawing::Size(90, 30);
			this->btnLogout->TabIndex = 2;
			this->btnLogout->Text = L"Log out";
			this->btnLogout->UseVisualStyleBackColor = true;
			this->btnLogout->Click += gcnew System::EventHandler(this, &MainForm::btnLogout_Click);
			// 
			// lblRoleInfo
			// 
			this->lblRoleInfo->AutoSize = true;
			this->lblRoleInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblRoleInfo->Location = System::Drawing::Point(240, 15);
			this->lblRoleInfo->Name = L"lblRoleInfo";
			this->lblRoleInfo->Size = System::Drawing::Size(159, 28);
			this->lblRoleInfo->TabIndex = 1;
			this->lblRoleInfo->Text = L"Role: ROLE | ID: 0";
			// 
			// tabMain
			// 
			this->tabMain->Controls->Add(this->tabAcademic);
			this->tabMain->Controls->Add(this->tabEnrollment);
			this->tabMain->Controls->Add(this->tabBilling);
			this->tabMain->Controls->Add(this->tabAccounts);
			this->tabMain->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tabMain->Location = System::Drawing::Point(0, 50);
			this->tabMain->Name = L"tabMain";
			this->tabMain->SelectedIndex = 0;
			this->tabMain->Size = System::Drawing::Size(894, 428);
			this->tabMain->TabIndex = 1;
			// 
			// tabAcademic
			// 
			this->tabAcademic->Controls->Add(this->pnlAcademicWorkspace);
			this->tabAcademic->Location = System::Drawing::Point(4, 29);
			this->tabAcademic->Name = L"tabAcademic";
			this->tabAcademic->Padding = System::Windows::Forms::Padding(3);
			this->tabAcademic->Size = System::Drawing::Size(886, 395);
			this->tabAcademic->TabIndex = 0;
			this->tabAcademic->Text = L"Academic Setup";
			this->tabAcademic->UseVisualStyleBackColor = true;
			// 
			// pnlAcademicWorkspace
			// 
			this->pnlAcademicWorkspace->Controls->Add(this->dgvAcademic);
			this->pnlAcademicWorkspace->Controls->Add(this->pnlAcademicEditor);
			this->pnlAcademicWorkspace->Controls->Add(this->pnlAcademicToolbar);
			this->pnlAcademicWorkspace->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlAcademicWorkspace->Location = System::Drawing::Point(3, 3);
			this->pnlAcademicWorkspace->Name = L"pnlAcademicWorkspace";
			this->pnlAcademicWorkspace->Size = System::Drawing::Size(880, 389);
			this->pnlAcademicWorkspace->TabIndex = 0;
			// 
			// dgvAcademic
			// 
			this->dgvAcademic->AllowUserToAddRows = false;
			this->dgvAcademic->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAcademic->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvAcademic->Location = System::Drawing::Point(0, 45);
			this->dgvAcademic->MultiSelect = false;
			this->dgvAcademic->Name = L"dgvAcademic";
			this->dgvAcademic->ReadOnly = true;
			this->dgvAcademic->RowHeadersWidth = 62;
			this->dgvAcademic->RowTemplate->Height = 28;
			this->dgvAcademic->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAcademic->Size = System::Drawing::Size(880, 214);
			this->dgvAcademic->TabIndex = 2;
			this->dgvAcademic->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &MainForm::dgvAcademic_CellContentClick);
			// 
			// pnlAcademicEditor
			// 
			this->pnlAcademicEditor->Controls->Add(this->btnAcademicDelete);
			this->pnlAcademicEditor->Controls->Add(this->btnAcademicUpdate);
			this->pnlAcademicEditor->Controls->Add(this->btnAcademicAdd);
			this->pnlAcademicEditor->Controls->Add(this->txtAcadField3);
			this->pnlAcademicEditor->Controls->Add(this->txtAcadField2);
			this->pnlAcademicEditor->Controls->Add(this->txtAcadField1);
			this->pnlAcademicEditor->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->pnlAcademicEditor->Location = System::Drawing::Point(0, 259);
			this->pnlAcademicEditor->Name = L"pnlAcademicEditor";
			this->pnlAcademicEditor->Size = System::Drawing::Size(880, 130);
			this->pnlAcademicEditor->TabIndex = 1;
			// 
			// btnAcademicDelete
			// 
			this->btnAcademicDelete->Location = System::Drawing::Point(224, 58);
			this->btnAcademicDelete->Name = L"btnAcademicDelete";
			this->btnAcademicDelete->Size = System::Drawing::Size(95, 32);
			this->btnAcademicDelete->TabIndex = 5;
			this->btnAcademicDelete->Text = L"Delete";
			this->btnAcademicDelete->UseVisualStyleBackColor = true;
			this->btnAcademicDelete->Click += gcnew System::EventHandler(this, &MainForm::btnAcademicDelete_Click);
			// 
			// btnAcademicUpdate
			// 
			this->btnAcademicUpdate->Location = System::Drawing::Point(118, 58);
			this->btnAcademicUpdate->Name = L"btnAcademicUpdate";
			this->btnAcademicUpdate->Size = System::Drawing::Size(95, 32);
			this->btnAcademicUpdate->TabIndex = 4;
			this->btnAcademicUpdate->Text = L"Update";
			this->btnAcademicUpdate->UseVisualStyleBackColor = true;
			this->btnAcademicUpdate->Click += gcnew System::EventHandler(this, &MainForm::btnAcademicUpdate_Click);
			// 
			// btnAcademicAdd
			// 
			this->btnAcademicAdd->Location = System::Drawing::Point(12, 58);
			this->btnAcademicAdd->Name = L"btnAcademicAdd";
			this->btnAcademicAdd->Size = System::Drawing::Size(95, 32);
			this->btnAcademicAdd->TabIndex = 3;
			this->btnAcademicAdd->Text = L"Add";
			this->btnAcademicAdd->UseVisualStyleBackColor = true;
			this->btnAcademicAdd->Click += gcnew System::EventHandler(this, &MainForm::btnAcademicAdd_Click);
			// 
			// txtAcadField3
			// 
			this->txtAcadField3->Location = System::Drawing::Point(456, 16);
			this->txtAcadField3->Name = L"txtAcadField3";
			this->txtAcadField3->Size = System::Drawing::Size(180, 26);
			this->txtAcadField3->TabIndex = 2;
			// 
			// txtAcadField2
			// 
			this->txtAcadField2->Location = System::Drawing::Point(204, 16);
			this->txtAcadField2->Name = L"txtAcadField2";
			this->txtAcadField2->Size = System::Drawing::Size(240, 26);
			this->txtAcadField2->TabIndex = 1;
			// 
			// txtAcadField1
			// 
			this->txtAcadField1->Location = System::Drawing::Point(12, 16);
			this->txtAcadField1->Name = L"txtAcadField1";
			this->txtAcadField1->Size = System::Drawing::Size(180, 26);
			this->txtAcadField1->TabIndex = 0;
			// 
			// pnlAcademicToolbar
			// 
			this->pnlAcademicToolbar->Controls->Add(this->btnAcademicRefresh);
			this->pnlAcademicToolbar->Controls->Add(this->cmbAcademicEntity);
			this->pnlAcademicToolbar->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlAcademicToolbar->Location = System::Drawing::Point(0, 0);
			this->pnlAcademicToolbar->Name = L"pnlAcademicToolbar";
			this->pnlAcademicToolbar->Size = System::Drawing::Size(880, 45);
			this->pnlAcademicToolbar->TabIndex = 0;
			// 
			// btnAcademicRefresh
			// 
			this->btnAcademicRefresh->Location = System::Drawing::Point(204, 9);
			this->btnAcademicRefresh->Name = L"btnAcademicRefresh";
			this->btnAcademicRefresh->Size = System::Drawing::Size(90, 28);
			this->btnAcademicRefresh->TabIndex = 1;
			this->btnAcademicRefresh->Text = L"Refresh";
			this->btnAcademicRefresh->UseVisualStyleBackColor = true;
			this->btnAcademicRefresh->Click += gcnew System::EventHandler(this, &MainForm::btnAcademicRefresh_Click);
			// 
			// cmbAcademicEntity
			// 
			this->cmbAcademicEntity->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAcademicEntity->FormattingEnabled = true;
			this->cmbAcademicEntity->Location = System::Drawing::Point(12, 10);
			this->cmbAcademicEntity->Name = L"cmbAcademicEntity";
			this->cmbAcademicEntity->Size = System::Drawing::Size(180, 28);
			this->cmbAcademicEntity->TabIndex = 0;
			this->cmbAcademicEntity->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::cmbAcademicEntity_SelectedIndexChanged);
			// 
			// tabEnrollment
			// 
			this->tabEnrollment->Controls->Add(this->pnlEnrollmentWorkspace);
			this->tabEnrollment->Location = System::Drawing::Point(4, 29);
			this->tabEnrollment->Name = L"tabEnrollment";
			this->tabEnrollment->Padding = System::Windows::Forms::Padding(3);
			this->tabEnrollment->Size = System::Drawing::Size(886, 417);
			this->tabEnrollment->TabIndex = 1;
			this->tabEnrollment->Text = L"Enrollment & Grades";
			this->tabEnrollment->UseVisualStyleBackColor = true;
			// 
			// pnlEnrollmentWorkspace
			// 
			this->pnlEnrollmentWorkspace->Controls->Add(this->dgvEnrollment);
			this->pnlEnrollmentWorkspace->Controls->Add(this->pnlEnrollEditor);
			this->pnlEnrollmentWorkspace->Controls->Add(this->pnlEnrollToolbar);
			this->pnlEnrollmentWorkspace->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlEnrollmentWorkspace->Location = System::Drawing::Point(3, 3);
			this->pnlEnrollmentWorkspace->Name = L"pnlEnrollmentWorkspace";
			this->pnlEnrollmentWorkspace->Size = System::Drawing::Size(880, 411);
			this->pnlEnrollmentWorkspace->TabIndex = 0;
			// 
			// dgvEnrollment
			// 
			this->dgvEnrollment->AllowUserToAddRows = false;
			this->dgvEnrollment->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvEnrollment->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvEnrollment->Location = System::Drawing::Point(0, 45);
			this->dgvEnrollment->MultiSelect = false;
			this->dgvEnrollment->Name = L"dgvEnrollment";
			this->dgvEnrollment->ReadOnly = true;
			this->dgvEnrollment->RowHeadersWidth = 62;
			this->dgvEnrollment->RowTemplate->Height = 28;
			this->dgvEnrollment->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvEnrollment->Size = System::Drawing::Size(880, 236);
			this->dgvEnrollment->TabIndex = 2;
			this->dgvEnrollment->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &MainForm::dgvEnrollment_CellContentClick);
			// 
			// pnlEnrollEditor
			// 
			this->pnlEnrollEditor->Controls->Add(this->btnViewTranscript);
			this->pnlEnrollEditor->Controls->Add(this->btnRecordGrade);
			this->pnlEnrollEditor->Controls->Add(this->btnDropEnrollment);
			this->pnlEnrollEditor->Controls->Add(this->btnEnrollStudent);
			this->pnlEnrollEditor->Controls->Add(this->txtEnrollScore);
			this->pnlEnrollEditor->Controls->Add(this->txtEnrollSemesterId);
			this->pnlEnrollEditor->Controls->Add(this->txtEnrollCourseCode);
			this->pnlEnrollEditor->Controls->Add(this->txtEnrollStudentId);
			this->pnlEnrollEditor->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->pnlEnrollEditor->Location = System::Drawing::Point(0, 281);
			this->pnlEnrollEditor->Name = L"pnlEnrollEditor";
			this->pnlEnrollEditor->Size = System::Drawing::Size(880, 130);
			this->pnlEnrollEditor->TabIndex = 1;
			// 
			// btnViewTranscript
			// 
			this->btnViewTranscript->Location = System::Drawing::Point(334, 58);
			this->btnViewTranscript->Name = L"btnViewTranscript";
			this->btnViewTranscript->Size = System::Drawing::Size(105, 32);
			this->btnViewTranscript->TabIndex = 7;
			this->btnViewTranscript->Text = L"Transcript";
			this->btnViewTranscript->UseVisualStyleBackColor = true;
			this->btnViewTranscript->Click += gcnew System::EventHandler(this, &MainForm::btnViewTranscript_Click);
			// 
			// btnRecordGrade
			// 
			this->btnRecordGrade->Location = System::Drawing::Point(220, 58);
			this->btnRecordGrade->Name = L"btnRecordGrade";
			this->btnRecordGrade->Size = System::Drawing::Size(105, 32);
			this->btnRecordGrade->TabIndex = 6;
			this->btnRecordGrade->Text = L"Save Grade";
			this->btnRecordGrade->UseVisualStyleBackColor = true;
			this->btnRecordGrade->Click += gcnew System::EventHandler(this, &MainForm::btnRecordGrade_Click);
			// 
			// btnDropEnrollment
			// 
			this->btnDropEnrollment->Location = System::Drawing::Point(116, 58);
			this->btnDropEnrollment->Name = L"btnDropEnrollment";
			this->btnDropEnrollment->Size = System::Drawing::Size(95, 32);
			this->btnDropEnrollment->TabIndex = 5;
			this->btnDropEnrollment->Text = L"Drop";
			this->btnDropEnrollment->UseVisualStyleBackColor = true;
			this->btnDropEnrollment->Click += gcnew System::EventHandler(this, &MainForm::btnDropEnrollment_Click);
			// 
			// btnEnrollStudent
			// 
			this->btnEnrollStudent->Location = System::Drawing::Point(12, 58);
			this->btnEnrollStudent->Name = L"btnEnrollStudent";
			this->btnEnrollStudent->Size = System::Drawing::Size(95, 32);
			this->btnEnrollStudent->TabIndex = 4;
			this->btnEnrollStudent->Text = L"Enroll";
			this->btnEnrollStudent->UseVisualStyleBackColor = true;
			this->btnEnrollStudent->Click += gcnew System::EventHandler(this, &MainForm::btnEnrollStudent_Click);
			// 
			// txtEnrollScore
			// 
			this->txtEnrollScore->Location = System::Drawing::Point(428, 16);
			this->txtEnrollScore->Name = L"txtEnrollScore";
			this->txtEnrollScore->Size = System::Drawing::Size(120, 26);
			this->txtEnrollScore->TabIndex = 3;
			// 
			// txtEnrollSemesterId
			// 
			this->txtEnrollSemesterId->Location = System::Drawing::Point(296, 16);
			this->txtEnrollSemesterId->Name = L"txtEnrollSemesterId";
			this->txtEnrollSemesterId->Size = System::Drawing::Size(120, 26);
			this->txtEnrollSemesterId->TabIndex = 2;
			// 
			// txtEnrollCourseCode
			// 
			this->txtEnrollCourseCode->Location = System::Drawing::Point(144, 16);
			this->txtEnrollCourseCode->Name = L"txtEnrollCourseCode";
			this->txtEnrollCourseCode->Size = System::Drawing::Size(140, 26);
			this->txtEnrollCourseCode->TabIndex = 1;
			// 
			// txtEnrollStudentId
			// 
			this->txtEnrollStudentId->Location = System::Drawing::Point(12, 16);
			this->txtEnrollStudentId->Name = L"txtEnrollStudentId";
			this->txtEnrollStudentId->Size = System::Drawing::Size(120, 26);
			this->txtEnrollStudentId->TabIndex = 0;
			// 
			// pnlEnrollToolbar
			// 
			this->pnlEnrollToolbar->Controls->Add(this->btnEnrollLoad);
			this->pnlEnrollToolbar->Controls->Add(this->cmbEnrollMode);
			this->pnlEnrollToolbar->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlEnrollToolbar->Location = System::Drawing::Point(0, 0);
			this->pnlEnrollToolbar->Name = L"pnlEnrollToolbar";
			this->pnlEnrollToolbar->Size = System::Drawing::Size(880, 45);
			this->pnlEnrollToolbar->TabIndex = 0;
			// 
			// btnEnrollLoad
			// 
			this->btnEnrollLoad->Location = System::Drawing::Point(219, 9);
			this->btnEnrollLoad->Name = L"btnEnrollLoad";
			this->btnEnrollLoad->Size = System::Drawing::Size(95, 28);
			this->btnEnrollLoad->TabIndex = 1;
			this->btnEnrollLoad->Text = L"Load View";
			this->btnEnrollLoad->UseVisualStyleBackColor = true;
			this->btnEnrollLoad->Click += gcnew System::EventHandler(this, &MainForm::btnEnrollLoad_Click);
			// 
			// cmbEnrollMode
			// 
			this->cmbEnrollMode->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEnrollMode->FormattingEnabled = true;
			this->cmbEnrollMode->Location = System::Drawing::Point(12, 10);
			this->cmbEnrollMode->Name = L"cmbEnrollMode";
			this->cmbEnrollMode->Size = System::Drawing::Size(195, 28);
			this->cmbEnrollMode->TabIndex = 0;
			this->cmbEnrollMode->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::cmbEnrollMode_SelectedIndexChanged);
			// 
			// tabBilling
			// 
			this->tabBilling->Controls->Add(this->pnlBillingWorkspace);
			this->tabBilling->Location = System::Drawing::Point(4, 29);
			this->tabBilling->Name = L"tabBilling";
			this->tabBilling->Padding = System::Windows::Forms::Padding(3);
			this->tabBilling->Size = System::Drawing::Size(886, 417);
			this->tabBilling->TabIndex = 2;
			this->tabBilling->Text = L"Billing & Fees";
			this->tabBilling->UseVisualStyleBackColor = true;
			// 
			// pnlBillingWorkspace
			// 
			this->pnlBillingWorkspace->Controls->Add(this->dgvBilling);
			this->pnlBillingWorkspace->Controls->Add(this->pnlBillingEditor);
			this->pnlBillingWorkspace->Controls->Add(this->pnlBillingToolbar);
			this->pnlBillingWorkspace->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlBillingWorkspace->Location = System::Drawing::Point(3, 3);
			this->pnlBillingWorkspace->Name = L"pnlBillingWorkspace";
			this->pnlBillingWorkspace->Size = System::Drawing::Size(880, 411);
			this->pnlBillingWorkspace->TabIndex = 0;
			// 
			// dgvBilling
			// 
			this->dgvBilling->AllowUserToAddRows = false;
			this->dgvBilling->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvBilling->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvBilling->Location = System::Drawing::Point(0, 45);
			this->dgvBilling->MultiSelect = false;
			this->dgvBilling->Name = L"dgvBilling";
			this->dgvBilling->ReadOnly = true;
			this->dgvBilling->RowHeadersWidth = 62;
			this->dgvBilling->RowTemplate->Height = 28;
			this->dgvBilling->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvBilling->Size = System::Drawing::Size(880, 236);
			this->dgvBilling->TabIndex = 2;
			this->dgvBilling->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &MainForm::dgvBilling_CellContentClick);
			// 
			// pnlBillingEditor
			// 
			this->pnlBillingEditor->Controls->Add(this->btnBillingDelete);
			this->pnlBillingEditor->Controls->Add(this->btnBillingUpdateDue);
			this->pnlBillingEditor->Controls->Add(this->btnBillingPay);
			this->pnlBillingEditor->Controls->Add(this->btnBillingCreate);
			this->pnlBillingEditor->Controls->Add(this->txtBillingPaymentAmount);
			this->pnlBillingEditor->Controls->Add(this->txtBillingAmountDue);
			this->pnlBillingEditor->Controls->Add(this->txtBillingSemesterId);
			this->pnlBillingEditor->Controls->Add(this->txtBillingStudentId);
			this->pnlBillingEditor->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->pnlBillingEditor->Location = System::Drawing::Point(0, 281);
			this->pnlBillingEditor->Name = L"pnlBillingEditor";
			this->pnlBillingEditor->Size = System::Drawing::Size(880, 130);
			this->pnlBillingEditor->TabIndex = 1;
			// 
			// btnBillingDelete
			// 
			this->btnBillingDelete->Location = System::Drawing::Point(341, 58);
			this->btnBillingDelete->Name = L"btnBillingDelete";
			this->btnBillingDelete->Size = System::Drawing::Size(105, 32);
			this->btnBillingDelete->TabIndex = 7;
			this->btnBillingDelete->Text = L"Delete Fee";
			this->btnBillingDelete->UseVisualStyleBackColor = true;
			this->btnBillingDelete->Click += gcnew System::EventHandler(this, &MainForm::btnBillingDelete_Click);
			// 
			// btnBillingUpdateDue
			// 
			this->btnBillingUpdateDue->Location = System::Drawing::Point(223, 58);
			this->btnBillingUpdateDue->Name = L"btnBillingUpdateDue";
			this->btnBillingUpdateDue->Size = System::Drawing::Size(110, 32);
			this->btnBillingUpdateDue->TabIndex = 6;
			this->btnBillingUpdateDue->Text = L"Update Due";
			this->btnBillingUpdateDue->UseVisualStyleBackColor = true;
			this->btnBillingUpdateDue->Click += gcnew System::EventHandler(this, &MainForm::btnBillingUpdateDue_Click);
			// 
			// btnBillingPay
			// 
			this->btnBillingPay->Location = System::Drawing::Point(120, 58);
			this->btnBillingPay->Name = L"btnBillingPay";
			this->btnBillingPay->Size = System::Drawing::Size(95, 32);
			this->btnBillingPay->TabIndex = 5;
			this->btnBillingPay->Text = L"Pay";
			this->btnBillingPay->UseVisualStyleBackColor = true;
			this->btnBillingPay->Click += gcnew System::EventHandler(this, &MainForm::btnBillingPay_Click);
			// 
			// btnBillingCreate
			// 
			this->btnBillingCreate->Location = System::Drawing::Point(12, 58);
			this->btnBillingCreate->Name = L"btnBillingCreate";
			this->btnBillingCreate->Size = System::Drawing::Size(100, 32);
			this->btnBillingCreate->TabIndex = 4;
			this->btnBillingCreate->Text = L"Create Fee";
			this->btnBillingCreate->TextImageRelation = System::Windows::Forms::TextImageRelation::TextBeforeImage;
			this->btnBillingCreate->UseVisualStyleBackColor = true;
			this->btnBillingCreate->Click += gcnew System::EventHandler(this, &MainForm::btnBillingCreate_Click);
			// 
			// txtBillingPaymentAmount
			// 
			this->txtBillingPaymentAmount->Location = System::Drawing::Point(418, 16);
			this->txtBillingPaymentAmount->Name = L"txtBillingPaymentAmount";
			this->txtBillingPaymentAmount->Size = System::Drawing::Size(130, 26);
			this->txtBillingPaymentAmount->TabIndex = 3;
			// 
			// txtBillingAmountDue
			// 
			this->txtBillingAmountDue->Location = System::Drawing::Point(276, 16);
			this->txtBillingAmountDue->Name = L"txtBillingAmountDue";
			this->txtBillingAmountDue->Size = System::Drawing::Size(130, 26);
			this->txtBillingAmountDue->TabIndex = 2;
			// 
			// txtBillingSemesterId
			// 
			this->txtBillingSemesterId->Location = System::Drawing::Point(144, 16);
			this->txtBillingSemesterId->Name = L"txtBillingSemesterId";
			this->txtBillingSemesterId->Size = System::Drawing::Size(120, 26);
			this->txtBillingSemesterId->TabIndex = 1;
			// 
			// txtBillingStudentId
			// 
			this->txtBillingStudentId->Location = System::Drawing::Point(12, 16);
			this->txtBillingStudentId->Name = L"txtBillingStudentId";
			this->txtBillingStudentId->Size = System::Drawing::Size(120, 26);
			this->txtBillingStudentId->TabIndex = 0;
			// 
			// pnlBillingToolbar
			// 
			this->pnlBillingToolbar->Controls->Add(this->btnBillingLoad);
			this->pnlBillingToolbar->Controls->Add(this->txtBillingLookupId);
			this->pnlBillingToolbar->Controls->Add(this->cmbBillingMode);
			this->pnlBillingToolbar->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlBillingToolbar->Location = System::Drawing::Point(0, 0);
			this->pnlBillingToolbar->Name = L"pnlBillingToolbar";
			this->pnlBillingToolbar->Size = System::Drawing::Size(880, 45);
			this->pnlBillingToolbar->TabIndex = 0;
			// 
			// btnBillingLoad
			// 
			this->btnBillingLoad->Location = System::Drawing::Point(351, 9);
			this->btnBillingLoad->Name = L"btnBillingLoad";
			this->btnBillingLoad->Size = System::Drawing::Size(100, 28);
			this->btnBillingLoad->TabIndex = 2;
			this->btnBillingLoad->Text = L"Load Fees";
			this->btnBillingLoad->UseVisualStyleBackColor = true;
			this->btnBillingLoad->Click += gcnew System::EventHandler(this, &MainForm::btnBillingLoad_Click);
			// 
			// txtBillingLookupId
			// 
			this->txtBillingLookupId->Location = System::Drawing::Point(219, 11);
			this->txtBillingLookupId->Name = L"txtBillingLookupId";
			this->txtBillingLookupId->Size = System::Drawing::Size(120, 26);
			this->txtBillingLookupId->TabIndex = 1;
			// 
			// cmbBillingMode
			// 
			this->cmbBillingMode->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbBillingMode->FormattingEnabled = true;
			this->cmbBillingMode->Location = System::Drawing::Point(12, 10);
			this->cmbBillingMode->Name = L"cmbBillingMode";
			this->cmbBillingMode->Size = System::Drawing::Size(195, 28);
			this->cmbBillingMode->TabIndex = 0;
			this->cmbBillingMode->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::cmbBillingMode_SelectedIndexChanged);
			// 
			// tabAccounts
			// 
			this->tabAccounts->Controls->Add(this->pnlAccountsWorkspace);
			this->tabAccounts->Location = System::Drawing::Point(4, 29);
			this->tabAccounts->Name = L"tabAccounts";
			this->tabAccounts->Padding = System::Windows::Forms::Padding(3);
			this->tabAccounts->Size = System::Drawing::Size(886, 417);
			this->tabAccounts->TabIndex = 3;
			this->tabAccounts->Text = L"User / Account Admin";
			this->tabAccounts->UseVisualStyleBackColor = true;
			// 
			// pnlAccountsWorkspace
			// 
			this->pnlAccountsWorkspace->Controls->Add(this->dgvAccounts);
			this->pnlAccountsWorkspace->Controls->Add(this->pnlAccountsEditor);
			this->pnlAccountsWorkspace->Controls->Add(this->pnlAccountsToolbar);
			this->pnlAccountsWorkspace->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlAccountsWorkspace->Location = System::Drawing::Point(3, 3);
			this->pnlAccountsWorkspace->Name = L"pnlAccountsWorkspace";
			this->pnlAccountsWorkspace->Size = System::Drawing::Size(880, 411);
			this->pnlAccountsWorkspace->TabIndex = 0;
			// 
			// dgvAccounts
			// 
			this->dgvAccounts->AllowUserToAddRows = false;
			this->dgvAccounts->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAccounts->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvAccounts->Location = System::Drawing::Point(0, 45);
			this->dgvAccounts->MultiSelect = false;
			this->dgvAccounts->Name = L"dgvAccounts";
			this->dgvAccounts->ReadOnly = true;
			this->dgvAccounts->RowHeadersWidth = 62;
			this->dgvAccounts->RowTemplate->Height = 28;
			this->dgvAccounts->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAccounts->Size = System::Drawing::Size(880, 231);
			this->dgvAccounts->TabIndex = 2;
			this->dgvAccounts->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &MainForm::dgvAccounts_CellContentClick);
			// 
			// pnlAccountsEditor
			// 
			this->pnlAccountsEditor->Controls->Add(this->btnAcctChangePassword);
			this->pnlAccountsEditor->Controls->Add(this->btnAcctRegisterFaculty);
			this->pnlAccountsEditor->Controls->Add(this->button1);
			this->pnlAccountsEditor->Controls->Add(this->txtAcctPassword);
			this->pnlAccountsEditor->Controls->Add(this->txtAcctEmail);
			this->pnlAccountsEditor->Controls->Add(this->txtAcctLastName);
			this->pnlAccountsEditor->Controls->Add(this->txtAcctFirstName);
			this->pnlAccountsEditor->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->pnlAccountsEditor->Location = System::Drawing::Point(0, 276);
			this->pnlAccountsEditor->Name = L"pnlAccountsEditor";
			this->pnlAccountsEditor->Size = System::Drawing::Size(880, 135);
			this->pnlAccountsEditor->TabIndex = 1;
			// 
			// btnAcctChangePassword
			// 
			this->btnAcctChangePassword->Location = System::Drawing::Point(262, 60);
			this->btnAcctChangePassword->Name = L"btnAcctChangePassword";
			this->btnAcctChangePassword->Size = System::Drawing::Size(120, 32);
			this->btnAcctChangePassword->TabIndex = 6;
			this->btnAcctChangePassword->Text = L"Set Password";
			this->btnAcctChangePassword->UseVisualStyleBackColor = true;
			this->btnAcctChangePassword->Click += gcnew System::EventHandler(this, &MainForm::btnAcctChangePassword_Click);
			// 
			// btnAcctRegisterFaculty
			// 
			this->btnAcctRegisterFaculty->Location = System::Drawing::Point(137, 60);
			this->btnAcctRegisterFaculty->Name = L"btnAcctRegisterFaculty";
			this->btnAcctRegisterFaculty->Size = System::Drawing::Size(115, 32);
			this->btnAcctRegisterFaculty->TabIndex = 5;
			this->btnAcctRegisterFaculty->Text = L"Add Faculty";
			this->btnAcctRegisterFaculty->UseVisualStyleBackColor = true;
			this->btnAcctRegisterFaculty->Click += gcnew System::EventHandler(this, &MainForm::btnAcctRegisterFaculty_Click);
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(12, 60);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(115, 32);
			this->button1->TabIndex = 4;
			this->button1->Text = L"Add Student";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MainForm::button1_Click);
			// 
			// txtAcctPassword
			// 
			this->txtAcctPassword->Location = System::Drawing::Point(492, 16);
			this->txtAcctPassword->Name = L"txtAcctPassword";
			this->txtAcctPassword->PasswordChar = '*';
			this->txtAcctPassword->Size = System::Drawing::Size(150, 26);
			this->txtAcctPassword->TabIndex = 3;
			// 
			// txtAcctEmail
			// 
			this->txtAcctEmail->Location = System::Drawing::Point(302, 16);
			this->txtAcctEmail->Name = L"txtAcctEmail";
			this->txtAcctEmail->Size = System::Drawing::Size(180, 26);
			this->txtAcctEmail->TabIndex = 2;
			// 
			// txtAcctLastName
			// 
			this->txtAcctLastName->Location = System::Drawing::Point(157, 16);
			this->txtAcctLastName->Name = L"txtAcctLastName";
			this->txtAcctLastName->Size = System::Drawing::Size(135, 26);
			this->txtAcctLastName->TabIndex = 1;
			// 
			// txtAcctFirstName
			// 
			this->txtAcctFirstName->Location = System::Drawing::Point(12, 16);
			this->txtAcctFirstName->Name = L"txtAcctFirstName";
			this->txtAcctFirstName->Size = System::Drawing::Size(135, 26);
			this->txtAcctFirstName->TabIndex = 0;
			// 
			// pnlAccountsToolbar
			// 
			this->pnlAccountsToolbar->Controls->Add(this->btnAcctToggleActive);
			this->pnlAccountsToolbar->Controls->Add(this->btnAcctLookup);
			this->pnlAccountsToolbar->Controls->Add(this->txtAcctUsername);
			this->pnlAccountsToolbar->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlAccountsToolbar->Location = System::Drawing::Point(0, 0);
			this->pnlAccountsToolbar->Name = L"pnlAccountsToolbar";
			this->pnlAccountsToolbar->Size = System::Drawing::Size(880, 45);
			this->pnlAccountsToolbar->TabIndex = 0;
			// 
			// btnAcctToggleActive
			// 
			this->btnAcctToggleActive->Location = System::Drawing::Point(299, 9);
			this->btnAcctToggleActive->Name = L"btnAcctToggleActive";
			this->btnAcctToggleActive->Size = System::Drawing::Size(115, 28);
			this->btnAcctToggleActive->TabIndex = 2;
			this->btnAcctToggleActive->Text = L"Toggle Active";
			this->btnAcctToggleActive->UseVisualStyleBackColor = true;
			this->btnAcctToggleActive->Click += gcnew System::EventHandler(this, &MainForm::btnAcctToggleActive_Click);
			// 
			// btnAcctLookup
			// 
			this->btnAcctLookup->Location = System::Drawing::Point(194, 9);
			this->btnAcctLookup->Name = L"btnAcctLookup";
			this->btnAcctLookup->Size = System::Drawing::Size(95, 28);
			this->btnAcctLookup->TabIndex = 1;
			this->btnAcctLookup->Text = L"Lookup";
			this->btnAcctLookup->UseVisualStyleBackColor = true;
			this->btnAcctLookup->Click += gcnew System::EventHandler(this, &MainForm::btnAcctLookup_Click);
			// 
			// txtAcctUsername
			// 
			this->txtAcctUsername->Location = System::Drawing::Point(12, 11);
			this->txtAcctUsername->Name = L"txtAcctUsername";
			this->txtAcctUsername->Size = System::Drawing::Size(170, 26);
			this->txtAcctUsername->TabIndex = 0;
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(894, 478);
			this->Controls->Add(this->tabMain);
			this->Controls->Add(this->pnlHeader);
			this->Name = L"MainForm";
			this->Text = L"MainForm";
			this->Load += gcnew System::EventHandler(this, &MainForm::MainForm_Load);
			this->pnlHeader->ResumeLayout(false);
			this->pnlHeader->PerformLayout();
			this->tabMain->ResumeLayout(false);
			this->tabAcademic->ResumeLayout(false);
			this->pnlAcademicWorkspace->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAcademic))->EndInit();
			this->pnlAcademicEditor->ResumeLayout(false);
			this->pnlAcademicEditor->PerformLayout();
			this->pnlAcademicToolbar->ResumeLayout(false);
			this->tabEnrollment->ResumeLayout(false);
			this->pnlEnrollmentWorkspace->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEnrollment))->EndInit();
			this->pnlEnrollEditor->ResumeLayout(false);
			this->pnlEnrollEditor->PerformLayout();
			this->pnlEnrollToolbar->ResumeLayout(false);
			this->tabBilling->ResumeLayout(false);
			this->pnlBillingWorkspace->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBilling))->EndInit();
			this->pnlBillingEditor->ResumeLayout(false);
			this->pnlBillingEditor->PerformLayout();
			this->pnlBillingToolbar->ResumeLayout(false);
			this->pnlBillingToolbar->PerformLayout();
			this->tabAccounts->ResumeLayout(false);
			this->pnlAccountsWorkspace->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAccounts))->EndInit();
			this->pnlAccountsEditor->ResumeLayout(false);
			this->pnlAccountsEditor->PerformLayout();
			this->pnlAccountsToolbar->ResumeLayout(false);
			this->pnlAccountsToolbar->PerformLayout();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void MainForm_Load(System::Object^ sender, System::EventArgs^ e) {
	}

	private: System::Void btnLogout_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}

	private: System::Void ApplyUserSession() {
		String^ uname = (currentUser_ != nullptr && !String::IsNullOrWhiteSpace(currentUser_->Username))
			? currentUser_->Username->Trim()
			: L"Unknown";
		String^ role = (currentUser_ != nullptr && !String::IsNullOrWhiteSpace(currentUser_->Role))
			? currentUser_->Role->Trim()->ToUpperInvariant()
			: L"NONE";
		int personId = (currentUser_ != nullptr) ? currentUser_->PersonId : 0;

		lblWelcome->Text = L"Signed in as: " + uname;
		lblRoleInfo->Text = L"Role: " + role + L"  |  Person ID: " + personId.ToString();
		this->Text = L"UARMS Dashboard - " + role;

		bool isSysAdmin = (currentUser_ != nullptr) && currentUser_->IsSysAdmin();
		bool isAdmin = (currentUser_ != nullptr) && currentUser_->IsAdmin();
		bool isFaculty = (currentUser_ != nullptr) && currentUser_->IsFaculty();
		bool isStudent = (currentUser_ != nullptr) && currentUser_->IsStudent();

		tabMain->TabPages->Clear();

		if (isSysAdmin || isAdmin || isFaculty) {
			tabMain->TabPages->Add(tabAcademic);
		}
		if (isSysAdmin || isAdmin || isFaculty || isStudent) {
			tabMain->TabPages->Add(tabEnrollment);
		}
		if (isSysAdmin || isAdmin || isStudent) {
			tabMain->TabPages->Add(tabBilling);
		}
		if (isSysAdmin) {
			tabMain->TabPages->Add(tabAccounts);
		}
	}
private: System::Void InitializeAcademicTab() {
	cmbAcademicEntity->Items->Clear();
	cmbAcademicEntity->Items->Add(L"Departments");
	cmbAcademicEntity->Items->Add(L"Programmes");
	cmbAcademicEntity->Items->Add(L"Courses");
	cmbAcademicEntity->Items->Add(L"Semesters");
	cmbAcademicEntity->SelectedIndex = 0;

	bool canEditAcademic = (currentUser_ != nullptr) &&
		(currentUser_->IsSysAdmin() || currentUser_->IsAdmin());
	btnAcademicAdd->Enabled = canEditAcademic;
	btnAcademicUpdate->Enabled = canEditAcademic;
	btnAcademicDelete->Enabled = canEditAcademic;

	UpdateAcademicFieldHints();
	LoadAcademicGrid();
}

	private: System::Void UpdateAcademicFieldHints() {
		if (cmbAcademicEntity->SelectedItem == nullptr) return;
		String^ entity = cmbAcademicEntity->SelectedItem->ToString();

		txtAcadField1->Clear();
		txtAcadField2->Clear();
		txtAcadField3->Clear();

		if (entity == L"Departments") {
			this->Text = L"UARMS Dashboard - Departments (F1: DeptId, F2: Name, F3: HeadFacultyId)";
		}
		else if (entity == L"Programmes") {
			this->Text = L"UARMS Dashboard - Programmes (F1: ProgId/DeptId, F2: Name, F3: RequiredCredits)";
		}
		else if (entity == L"Courses") {
			this->Text = L"UARMS Dashboard - Courses (F1: Code, F2: Title, F3: Credits)";
		}
		else if (entity == L"Semesters") {
			this->Text = L"UARMS Dashboard - Semesters (F1: Year, F2: Term, F3: MaxCredits)";
		}
	}

	private: System::Void LoadAcademicGrid() {
		if (academicSvc_ == nullptr || cmbAcademicEntity->SelectedItem == nullptr) {
			return;
		}

		String^ entity = cmbAcademicEntity->SelectedItem->ToString();
		DataTable^ dt = gcnew DataTable();

		if (entity == L"Departments") {
			dt->Columns->Add(L"DeptId", int::typeid);
			dt->Columns->Add(L"Name", String::typeid);
			dt->Columns->Add(L"HeadFacultyId", int::typeid);

			List<Department^>^ items = academicSvc_->GetAllDepartments();
			for each (Department ^ d in items) {
				int headId = d->HeadFacultyId.HasValue ? d->HeadFacultyId.Value : 0;
				dt->Rows->Add(d->DeptId, d->Name, headId);
			}
		}
		else if (entity == L"Programmes") {
			dt->Columns->Add(L"ProgrammeId", int::typeid);
			dt->Columns->Add(L"DeptId", int::typeid);
			dt->Columns->Add(L"Name", String::typeid);
			dt->Columns->Add(L"DurationYears", int::typeid);
			dt->Columns->Add(L"RequiredCredits", int::typeid);

			List<Programme^>^ items = academicSvc_->GetAllProgrammes();
			for each (Programme ^ p in items) {
				dt->Rows->Add(p->ProgrammeId, p->DeptId, p->Name, p->DurationYears, p->RequiredCredits);
			}
		}
		else if (entity == L"Courses") {
			dt->Columns->Add(L"CourseCode", String::typeid);
			dt->Columns->Add(L"Title", String::typeid);
			dt->Columns->Add(L"CreditHours", int::typeid);
			dt->Columns->Add(L"Level", int::typeid);
			dt->Columns->Add(L"DeptId", int::typeid);
			dt->Columns->Add(L"IsActive", bool::typeid);

			List<Course^>^ items = academicSvc_->GetAllCourses();
			for each (Course ^ c in items) {
				dt->Rows->Add(c->CourseCode, c->Title, c->CreditHours, c->Level, c->DeptId, c->IsActive);
			}
		}
		else if (entity == L"Semesters") {
			dt->Columns->Add(L"SemesterId", int::typeid);
			dt->Columns->Add(L"AcademicYear", String::typeid);
			dt->Columns->Add(L"Term", int::typeid);
			dt->Columns->Add(L"MaxCredits", int::typeid);
			dt->Columns->Add(L"IsRegistrationOpen", bool::typeid);

			List<Semester^>^ items = academicSvc_->GetAllSemesters();
			for each (Semester ^ s in items) {
				dt->Rows->Add(s->SemesterId, s->AcademicYear, s->Term, s->MaxCredits, s->IsRegistrationOpen);
			}
		}

		dgvAcademic->DataSource = dt;
	}

	private: System::Void PopulateFieldsFromSelectedRow() {
		if (dgvAcademic->CurrentRow == nullptr || cmbAcademicEntity->SelectedItem == nullptr) return;
		DataGridViewRow^ row = dgvAcademic->CurrentRow;
		String^ entity = cmbAcademicEntity->SelectedItem->ToString();

		if (entity == L"Departments" && row->Cells->Count >= 3) {
			txtAcadField1->Text = Convert::ToString(row->Cells[0]->Value);
			txtAcadField2->Text = Convert::ToString(row->Cells[1]->Value);
			txtAcadField3->Text = Convert::ToString(row->Cells[2]->Value);
		}
		else if (entity == L"Courses" && row->Cells->Count >= 3) {
			txtAcadField1->Text = Convert::ToString(row->Cells[0]->Value);
			txtAcadField2->Text = Convert::ToString(row->Cells[1]->Value);
			txtAcadField3->Text = Convert::ToString(row->Cells[2]->Value);
		}
		else if (entity == L"Semesters" && row->Cells->Count >= 4) {
			txtAcadField1->Text = Convert::ToString(row->Cells[1]->Value);
			txtAcadField2->Text = Convert::ToString(row->Cells[2]->Value);
			txtAcadField3->Text = Convert::ToString(row->Cells[3]->Value);
		}
	}

	private: System::Void cmbAcademicEntity_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		UpdateAcademicFieldHints();
		LoadAcademicGrid();
	}

	private: System::Void btnAcademicRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
		LoadAcademicGrid();
	}

	private: System::Void btnAcademicAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		if (academicSvc_ == nullptr || cmbAcademicEntity->SelectedItem == nullptr) return;
		String^ entity = cmbAcademicEntity->SelectedItem->ToString();
		bool ok = false;

		try {
			if (entity == L"Departments") {
				String^ name = txtAcadField2->Text->Trim();
				if (String::IsNullOrWhiteSpace(name)) {
					MessageBox::Show(L"Enter a department name in Field 2.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				Department^ d = gcnew Department();
				d->Name = name;
				int headId = 0;
				if (int::TryParse(txtAcadField3->Text->Trim(), headId) && headId > 0) {
					d->HeadFacultyId = headId;
				}
				ok = academicSvc_->InsertDepartment(d);
			}
			else if (entity == L"Courses") {
				String^ code = txtAcadField1->Text->Trim()->ToUpperInvariant();
				String^ title = txtAcadField2->Text->Trim();
				int credits = 3;
				int::TryParse(txtAcadField3->Text->Trim(), credits);
				if (String::IsNullOrWhiteSpace(code) || String::IsNullOrWhiteSpace(title)) {
					MessageBox::Show(L"Enter course code and title.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				Course^ c = gcnew Course();
				c->CourseCode = code;
				c->Title = title;
				c->CreditHours = credits > 0 ? credits : 3;
				c->Level = 100;
				c->DeptId = 1;
				c->IsActive = true;
				ok = academicSvc_->InsertCourse(c);
			}
			else if (entity == L"Semesters") {
				String^ acadYear = txtAcadField1->Text->Trim();
				int term = 1;
				int maxCr = 18;
				int::TryParse(txtAcadField2->Text->Trim(), term);
				int::TryParse(txtAcadField3->Text->Trim(), maxCr);
				if (String::IsNullOrWhiteSpace(acadYear)) {
					MessageBox::Show(L"Enter academic year in Field 1.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				Semester^ s = gcnew Semester();
				s->AcademicYear = acadYear;
				s->Term = term > 0 ? term : 1;
				s->MaxCredits = maxCr > 0 ? maxCr : 18;
				s->IsRegistrationOpen = true;
				ok = academicSvc_->InsertSemester(s);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error Adding Record", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}

		if (ok) {
			LoadAcademicGrid();
			MessageBox::Show(L"Record added successfully.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
		else {
			MessageBox::Show(L"Could not add record. Check required fields or database constraints.", L"Failed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void btnAcademicUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (academicSvc_ == nullptr || cmbAcademicEntity->SelectedItem == nullptr) return;
		String^ entity = cmbAcademicEntity->SelectedItem->ToString();
		bool ok = false;

		if (entity == L"Departments") {
			int deptId = 0;
			if (!int::TryParse(txtAcadField1->Text->Trim(), deptId) || deptId <= 0) {
				MessageBox::Show(L"Select a department row with a valid DeptId.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			Department^ d = academicSvc_->GetDepartmentById(deptId);
			if (d == nullptr) return;
			d->Name = txtAcadField2->Text->Trim();
			int headId = 0;
			if (int::TryParse(txtAcadField3->Text->Trim(), headId) && headId > 0) {
				d->HeadFacultyId = headId;
			}
			else {
				d->HeadFacultyId = Nullable<int>();
			}
			ok = academicSvc_->UpdateDepartment(d);
		}
		else if (entity == L"Courses") {
			String^ code = txtAcadField1->Text->Trim()->ToUpperInvariant();
			Course^ c = academicSvc_->GetCourseByCode(code);
			if (c == nullptr) return;
			c->Title = txtAcadField2->Text->Trim();
			int credits = c->CreditHours;
			if (int::TryParse(txtAcadField3->Text->Trim(), credits) && credits > 0) {
				c->CreditHours = credits;
			}
			ok = academicSvc_->UpdateCourse(c);
		}
		else if (entity == L"Semesters" && dgvAcademic->CurrentRow != nullptr) {
			int semId = Convert::ToInt32(dgvAcademic->CurrentRow->Cells[0]->Value);
			Semester^ s = academicSvc_->GetSemesterById(semId);
			if (s == nullptr) return;
			s->AcademicYear = txtAcadField1->Text->Trim();
			int term = s->Term;
			int maxCr = s->MaxCredits;
			if (int::TryParse(txtAcadField2->Text->Trim(), term)) s->Term = term;
			if (int::TryParse(txtAcadField3->Text->Trim(), maxCr)) s->MaxCredits = maxCr;
			ok = academicSvc_->UpdateSemester(s);
		}

		if (ok) {
			LoadAcademicGrid();
			MessageBox::Show(L"Record updated.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}

	private: System::Void btnAcademicDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (academicSvc_ == nullptr || cmbAcademicEntity->SelectedItem == nullptr) return;
		String^ entity = cmbAcademicEntity->SelectedItem->ToString();
		bool ok = false;

		if (entity == L"Departments") {
			int deptId = 0;
			if (!int::TryParse(txtAcadField1->Text->Trim(), deptId) || deptId <= 0) return;
			ok = academicSvc_->DeleteDepartment(deptId);
		}
		else if (entity == L"Courses") {
			String^ code = txtAcadField1->Text->Trim()->ToUpperInvariant();
			if (String::IsNullOrWhiteSpace(code)) return;
			ok = academicSvc_->DeleteCourse(code);
		}

		if (ok) {
			LoadAcademicGrid();
			MessageBox::Show(L"Record deleted.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}

	private: System::Void dgvAcademic_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		PopulateFieldsFromSelectedRow();
	}
private: System::Void InitializeEnrollmentTab() {
	cmbEnrollMode->Items->Clear();
	cmbEnrollMode->Items->Add(L"Student Enrollments");
	cmbEnrollMode->Items->Add(L"Semester Enrollments");
	cmbEnrollMode->Items->Add(L"Course Roster");
	cmbEnrollMode->Items->Add(L"Student Transcript");
	cmbEnrollMode->Items->Add(L"Semester GPA");
	cmbEnrollMode->Items->Add(L"Student CGPA");
	cmbEnrollMode->Items->Add(L"Graduating Candidates");
	cmbEnrollMode->SelectedIndex = 0;

	bool isSysAdmin = (currentUser_ != nullptr) && currentUser_->IsSysAdmin();
	bool isAdmin = (currentUser_ != nullptr) && currentUser_->IsAdmin();
	bool isFaculty = (currentUser_ != nullptr) && currentUser_->IsFaculty();
	bool isStudent = (currentUser_ != nullptr) && currentUser_->IsStudent();

	if (isStudent && currentUser_->PersonId > 0) {
		txtEnrollStudentId->Text = currentUser_->PersonId.ToString();
		txtEnrollStudentId->ReadOnly = true;
	}
	else {
		txtEnrollStudentId->ReadOnly = false;
	}

	btnEnrollStudent->Enabled = isSysAdmin || isAdmin || isStudent;
	btnDropEnrollment->Enabled = isSysAdmin || isAdmin || isStudent;
	btnRecordGrade->Enabled = isSysAdmin || isAdmin || isFaculty;
	btnViewTranscript->Enabled = isSysAdmin || isAdmin || isFaculty || isStudent;

	UpdateEnrollmentModeHints();
}

	private: System::Void UpdateEnrollmentModeHints() {
		if (cmbEnrollMode->SelectedItem == nullptr) return;
		String^ mode = cmbEnrollMode->SelectedItem->ToString();

		if (mode == L"Student Enrollments" || mode == L"Student Transcript" ||
			mode == L"Semester GPA" || mode == L"Student CGPA") {
			this->Text = L"UARMS - " + mode + L" (Box 1: StudentId)";
		}
		else if (mode == L"Semester Enrollments") {
			this->Text = L"UARMS - Semester Enrollments (Box 3: SemesterId)";
		}
		else if (mode == L"Course Roster") {
			this->Text = L"UARMS - Course Roster (Box 2: CourseCode, Box 3: SemesterId)";
		}
		else if (mode == L"Graduating Candidates") {
			this->Text = L"UARMS - Graduating Candidates (Box 1: ProgrammeId, Box 3: MinCredits)";
		}
	}

	private: System::Void LoadEnrollmentView() {
		if (enrollmentSvc_ == nullptr || cmbEnrollMode->SelectedItem == nullptr) return;
		String^ mode = cmbEnrollMode->SelectedItem->ToString();

		try {
			if (mode == L"Student Enrollments") {
				int studentId = 0;
				if (!int::TryParse(txtEnrollStudentId->Text->Trim(), studentId) || studentId <= 0) {
					MessageBox::Show(L"Enter a valid Student ID in Box 1.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DataTable^ dt = gcnew DataTable();
				dt->Columns->Add(L"EnrollmentId", int::typeid);
				dt->Columns->Add(L"StudentId", int::typeid);
				dt->Columns->Add(L"CourseCode", String::typeid);
				dt->Columns->Add(L"SemesterId", int::typeid);
				dt->Columns->Add(L"Status", String::typeid);

				List<Enrollment^>^ list = enrollmentSvc_->GetEnrollmentsByStudent(studentId);
				for each (Enrollment ^ e in list) {
					dt->Rows->Add(e->EnrollmentId, e->StudentId, e->CourseCode, e->SemesterId, e->Status);
				}
				dgvEnrollment->DataSource = dt;
			}
			else if (mode == L"Semester Enrollments") {
				int semesterId = 0;
				if (!int::TryParse(txtEnrollSemesterId->Text->Trim(), semesterId) || semesterId <= 0) {
					MessageBox::Show(L"Enter a valid Semester ID in Box 3.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DataTable^ dt = gcnew DataTable();
				dt->Columns->Add(L"EnrollmentId", int::typeid);
				dt->Columns->Add(L"StudentId", int::typeid);
				dt->Columns->Add(L"CourseCode", String::typeid);
				dt->Columns->Add(L"SemesterId", int::typeid);
				dt->Columns->Add(L"Status", String::typeid);

				List<Enrollment^>^ list = enrollmentSvc_->GetEnrollmentsBySemester(semesterId);
				for each (Enrollment ^ e in list) {
					dt->Rows->Add(e->EnrollmentId, e->StudentId, e->CourseCode, e->SemesterId, e->Status);
				}
				dgvEnrollment->DataSource = dt;
			}
			else if (mode == L"Course Roster") {
				String^ code = txtEnrollCourseCode->Text->Trim()->ToUpperInvariant();
				int semesterId = 0;
				if (String::IsNullOrWhiteSpace(code) || !int::TryParse(txtEnrollSemesterId->Text->Trim(), semesterId) || semesterId <= 0) {
					MessageBox::Show(L"Enter Course Code in Box 2 and Semester ID in Box 3.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				dgvEnrollment->DataSource = enrollmentSvc_->GetCourseRoster(code, semesterId);
			}
			else if (mode == L"Student Transcript") {
				int studentId = 0;
				if (!int::TryParse(txtEnrollStudentId->Text->Trim(), studentId) || studentId <= 0) {
					MessageBox::Show(L"Enter a valid Student ID in Box 1.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				dgvEnrollment->DataSource = enrollmentSvc_->GetStudentTranscript(studentId);
			}
			else if (mode == L"Semester GPA") {
				int studentId = 0;
				if (!int::TryParse(txtEnrollStudentId->Text->Trim(), studentId) || studentId <= 0) {
					MessageBox::Show(L"Enter a valid Student ID in Box 1.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				dgvEnrollment->DataSource = enrollmentSvc_->GetStudentSemesterGpa(studentId);
			}
			else if (mode == L"Student CGPA") {
				int studentId = 0;
				if (!int::TryParse(txtEnrollStudentId->Text->Trim(), studentId) || studentId <= 0) {
					MessageBox::Show(L"Enter a valid Student ID in Box 1.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				dgvEnrollment->DataSource = enrollmentSvc_->GetStudentCgpa(studentId);
			}
			else if (mode == L"Graduating Candidates") {
				int progId = 0;
				int minCredits = 0;
				if (!int::TryParse(txtEnrollStudentId->Text->Trim(), progId) || progId <= 0 ||
					!int::TryParse(txtEnrollSemesterId->Text->Trim(), minCredits) || minCredits <= 0) {
					MessageBox::Show(L"Enter Programme ID in Box 1 and Min Credits in Box 3.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				dgvEnrollment->DataSource = enrollmentSvc_->GetGraduatingCandidates(progId, minCredits);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Enrollment Query Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void cmbEnrollMode_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		UpdateEnrollmentModeHints();
	}

	private: System::Void btnEnrollLoad_Click(System::Object^ sender, System::EventArgs^ e) {
		LoadEnrollmentView();
	}

	private: System::Void btnEnrollStudent_Click(System::Object^ sender, System::EventArgs^ e) {
		if (enrollmentSvc_ == nullptr) return;

		int studentId = 0;
		int semesterId = 0;
		String^ courseCode = txtEnrollCourseCode->Text->Trim()->ToUpperInvariant();

		if (!int::TryParse(txtEnrollStudentId->Text->Trim(), studentId) || studentId <= 0 ||
			String::IsNullOrWhiteSpace(courseCode) ||
			!int::TryParse(txtEnrollSemesterId->Text->Trim(), semesterId) || semesterId <= 0) {
			MessageBox::Show(L"Enter Student ID (Box 1), Course Code (Box 2), and Semester ID (Box 3).",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		String^ err = nullptr;
		try {
			if (enrollmentSvc_->EnrollStudent(studentId, courseCode, semesterId, err)) {
				MessageBox::Show(L"Student enrolled in " + courseCode + L".", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadEnrollmentView();
			}
			else {
				MessageBox::Show(String::IsNullOrWhiteSpace(err) ? L"Enrollment failed." : err,
					L"Enrollment Rejected", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnDropEnrollment_Click(System::Object^ sender, System::EventArgs^ e) {
		if (enrollmentSvc_ == nullptr) return;

		int enrollmentId = 0;
		if (!int::TryParse(txtEnrollCourseCode->Text->Trim(), enrollmentId) || enrollmentId <= 0) {
			if (dgvEnrollment->CurrentRow != nullptr && dgvEnrollment->CurrentRow->Cells->Count > 0) {
				int::TryParse(Convert::ToString(dgvEnrollment->CurrentRow->Cells[0]->Value), enrollmentId);
			}
		}

		if (enrollmentId <= 0) {
			MessageBox::Show(L"Select an enrollment row or enter Enrollment ID in Box 2.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		String^ err = nullptr;
		try {
			if (enrollmentSvc_->DropEnrollment(enrollmentId, err)) {
				MessageBox::Show(L"Enrollment dropped.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadEnrollmentView();
			}
			else {
				MessageBox::Show(String::IsNullOrWhiteSpace(err) ? L"Could not drop enrollment." : err,
					L"Drop Failed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnRecordGrade_Click(System::Object^ sender, System::EventArgs^ e) {
		if (enrollmentSvc_ == nullptr) return;

		int enrollmentId = 0;
		double score = 0.0;

		if (!int::TryParse(txtEnrollCourseCode->Text->Trim(), enrollmentId) || enrollmentId <= 0) {
			if (dgvEnrollment->CurrentRow != nullptr && dgvEnrollment->CurrentRow->Cells->Count > 0) {
				int::TryParse(Convert::ToString(dgvEnrollment->CurrentRow->Cells[0]->Value), enrollmentId);
			}
		}

		if (enrollmentId <= 0 || !Double::TryParse(txtEnrollScore->Text->Trim(), score) || score < 0.0 || score > 100.0) {
			MessageBox::Show(L"Select/enter Enrollment ID (Box 2) and a valid score (0–100) in Box 4.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		int graderId = (currentUser_ != nullptr) ? currentUser_->PersonId : 0;
		String^ err = nullptr;

		try {
			if (enrollmentSvc_->RecordGrade(enrollmentId, score, graderId, err)) {
				String^ letter = EnrollmentService::ComputeLetterGrade(score);
				double gp = EnrollmentService::ComputeGradePoint(score);
				MessageBox::Show(L"Grade saved (" + letter + L", GP: " + gp.ToString("F1") + L").",
					L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadEnrollmentView();
			}
			else {
				MessageBox::Show(String::IsNullOrWhiteSpace(err) ? L"Could not save grade." : err,
					L"Grading Failed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnViewTranscript_Click(System::Object^ sender, System::EventArgs^ e) {
		if (enrollmentSvc_ == nullptr) return;

		int studentId = 0;
		if (!int::TryParse(txtEnrollStudentId->Text->Trim(), studentId) || studentId <= 0) {
			MessageBox::Show(L"Enter a valid Student ID in Box 1.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		cmbEnrollMode->SelectedItem = L"Student Transcript";
		dgvEnrollment->DataSource = enrollmentSvc_->GetStudentTranscript(studentId);
	}

	private: System::Void dgvEnrollment_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (dgvEnrollment->CurrentRow == nullptr || dgvEnrollment->CurrentRow->Cells->Count == 0) return;
		txtEnrollCourseCode->Text = Convert::ToString(dgvEnrollment->CurrentRow->Cells[0]->Value);
	}
private: System::Void InitializeBillingTab() {
	cmbBillingMode->Items->Clear();
	cmbBillingMode->Items->Add(L"Fees by Student");
	cmbBillingMode->Items->Add(L"Fees by Semester");
	cmbBillingMode->Items->Add(L"Fee by ID");
	cmbBillingMode->Items->Add(L"Student Balance Summary");
	cmbBillingMode->SelectedIndex = 0;

	bool isSysAdmin = (currentUser_ != nullptr) && currentUser_->IsSysAdmin();
	bool isAdmin = (currentUser_ != nullptr) && currentUser_->IsAdmin();
	bool isStudent = (currentUser_ != nullptr) && currentUser_->IsStudent();

	if (isStudent && currentUser_->PersonId > 0) {
		txtBillingLookupId->Text = currentUser_->PersonId.ToString();
		txtBillingLookupId->ReadOnly = true;
		txtBillingStudentId->Text = currentUser_->PersonId.ToString();
		txtBillingStudentId->ReadOnly = true;
	}
	else {
		txtBillingLookupId->ReadOnly = false;
		txtBillingStudentId->ReadOnly = false;
	}

	bool canManageFees = isSysAdmin || isAdmin;
	btnBillingCreate->Enabled = canManageFees;
	btnBillingUpdateDue->Enabled = canManageFees;
	btnBillingDelete->Enabled = canManageFees;
	btnBillingPay->Enabled = isSysAdmin || isAdmin || isStudent;

	UpdateBillingModeHints();
}

	private: System::Void UpdateBillingModeHints() {
		if (cmbBillingMode->SelectedItem == nullptr) return;
		String^ mode = cmbBillingMode->SelectedItem->ToString();

		if (mode == L"Fees by Student" || mode == L"Student Balance Summary") {
			this->Text = L"UARMS - " + mode + L" (Lookup Box: StudentId)";
		}
		else if (mode == L"Fees by Semester") {
			this->Text = L"UARMS - Fees by Semester (Lookup Box: SemesterId)";
		}
		else if (mode == L"Fee by ID") {
			this->Text = L"UARMS - Fee by ID (Lookup Box: FeeId)";
		}
	}

	private: System::Data::DataTable^ BuildFeesDataTable(System::Collections::Generic::List<Fee^>^ fees) {
		DataTable^ dt = gcnew DataTable();
		dt->Columns->Add(L"FeeId", int::typeid);
		dt->Columns->Add(L"StudentId", int::typeid);
		dt->Columns->Add(L"SemesterId", int::typeid);
		dt->Columns->Add(L"AmountDue", double::typeid);
		dt->Columns->Add(L"AmountPaid", double::typeid);
		dt->Columns->Add(L"Balance", double::typeid);
		dt->Columns->Add(L"PaymentDate", String::typeid);

		if (fees != nullptr) {
			for each (Fee ^ f in fees) {
				String^ payDateStr = f->PaymentDate.HasValue
					? f->PaymentDate.Value.ToString(L"yyyy-MM-dd", System::Globalization::CultureInfo::InvariantCulture)
					: L"";
				dt->Rows->Add(f->FeeId, f->StudentId, f->SemesterId, f->AmountDue, f->AmountPaid, f->Balance, payDateStr);
			}
		}
		return dt;
	}

	private: System::Void LoadBillingView() {
		if (billingSvc_ == nullptr || cmbBillingMode->SelectedItem == nullptr) return;
		String^ mode = cmbBillingMode->SelectedItem->ToString();

		int id = 0;
		if (!int::TryParse(txtBillingLookupId->Text->Trim(), id) || id <= 0) {
			MessageBox::Show(L"Enter a valid positive ID in the lookup box.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			if (mode == L"Fees by Student") {
				dgvBilling->DataSource = BuildFeesDataTable(billingSvc_->GetFeesByStudent(id));
			}
			else if (mode == L"Fees by Semester") {
				dgvBilling->DataSource = BuildFeesDataTable(billingSvc_->GetFeesBySemester(id));
			}
			else if (mode == L"Fee by ID") {
				Fee^ fee = billingSvc_->GetFeeById(id);
				System::Collections::Generic::List<Fee^>^ single = gcnew System::Collections::Generic::List<Fee^>();
				if (fee != nullptr) single->Add(fee);
				dgvBilling->DataSource = BuildFeesDataTable(single);
			}
			else if (mode == L"Student Balance Summary") {
				double totalBal = billingSvc_->GetStudentTotalBalance(id);
				int semId = 0;
				int::TryParse(txtBillingSemesterId->Text->Trim(), semId);
				double semBal = (semId > 0) ? billingSvc_->GetStudentSemesterBalance(id, semId) : 0.0;

				DataTable^ dt = gcnew DataTable();
				dt->Columns->Add(L"StudentId", int::typeid);
				dt->Columns->Add(L"SemesterId", int::typeid);
				dt->Columns->Add(L"SemesterBalance", double::typeid);
				dt->Columns->Add(L"TotalBalance", double::typeid);
				dt->Rows->Add(id, semId, semBal, totalBal);
				dgvBilling->DataSource = dt;
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Billing Query Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: int GetSelectedFeeId() {
		if (dgvBilling->CurrentRow != nullptr && dgvBilling->CurrentRow->Cells->Count > 0) {
			int feeId = 0;
			if (int::TryParse(Convert::ToString(dgvBilling->CurrentRow->Cells[0]->Value), feeId) && feeId > 0) {
				return feeId;
			}
		}
		return 0;
	}

	private: System::Void cmbBillingMode_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		UpdateBillingModeHints();
	}

	private: System::Void btnBillingLoad_Click(System::Object^ sender, System::EventArgs^ e) {
		LoadBillingView();
	}

	private: System::Void btnBillingCreate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (billingSvc_ == nullptr) return;

		int studentId = 0;
		int semesterId = 0;
		double amountDue = 0.0;
		double amountPaid = 0.0;

		if (!int::TryParse(txtBillingStudentId->Text->Trim(), studentId) || studentId <= 0 ||
			!int::TryParse(txtBillingSemesterId->Text->Trim(), semesterId) || semesterId <= 0 ||
			!Double::TryParse(txtBillingAmountDue->Text->Trim(), System::Globalization::NumberStyles::Any,
				System::Globalization::CultureInfo::InvariantCulture, amountDue) || amountDue < 0.0) {
			MessageBox::Show(L"Enter valid Student ID, Semester ID, and Amount Due.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		if (!String::IsNullOrWhiteSpace(txtBillingPaymentAmount->Text)) {
			Double::TryParse(txtBillingPaymentAmount->Text->Trim(), System::Globalization::NumberStyles::Any,
				System::Globalization::CultureInfo::InvariantCulture, amountPaid);
		}

		Fee^ fee = gcnew Fee();
		fee->StudentId = studentId;
		fee->SemesterId = semesterId;
		fee->AmountDue = amountDue;
		fee->AmountPaid = amountPaid > 0.0 ? amountPaid : 0.0;
		fee->PaymentDate = fee->AmountPaid > 0.0 ? Nullable<DateTime>(DateTime::Today) : Nullable<DateTime>();

		String^ err = nullptr;
		try {
			if (billingSvc_->CreateFeeRecord(fee, err)) {
				MessageBox::Show(L"Fee record created (Fee ID: " + fee->FeeId.ToString() + L").",
					L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadBillingView();
			}
			else {
				MessageBox::Show(String::IsNullOrWhiteSpace(err) ? L"Failed to create fee record." : err,
					L"Billing Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnBillingPay_Click(System::Object^ sender, System::EventArgs^ e) {
		if (billingSvc_ == nullptr) return;

		int feeId = GetSelectedFeeId();
		double paymentAmount = 0.0;

		if (!Double::TryParse(txtBillingPaymentAmount->Text->Trim(), System::Globalization::NumberStyles::Any,
			System::Globalization::CultureInfo::InvariantCulture, paymentAmount) || paymentAmount <= 0.0) {
			MessageBox::Show(L"Enter a payment amount greater than 0.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		if (feeId <= 0) {
			MessageBox::Show(L"Select a fee row in the grid first.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		String^ err = nullptr;
		try {
			if (billingSvc_->RecordPayment(feeId, paymentAmount, Nullable<DateTime>(DateTime::Today), err)) {
				MessageBox::Show(L"Payment recorded.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadBillingView();
			}
			else {
				MessageBox::Show(String::IsNullOrWhiteSpace(err) ? L"Could not record payment." : err,
					L"Payment Failed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnBillingUpdateDue_Click(System::Object^ sender, System::EventArgs^ e) {
		if (billingSvc_ == nullptr) return;

		int feeId = GetSelectedFeeId();
		double newDue = 0.0;

		if (feeId <= 0 || !Double::TryParse(txtBillingAmountDue->Text->Trim(), System::Globalization::NumberStyles::Any,
			System::Globalization::CultureInfo::InvariantCulture, newDue) || newDue < 0.0) {
			MessageBox::Show(L"Select a fee row and enter a valid Amount Due.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		String^ err = nullptr;
		try {
			if (billingSvc_->UpdateFeeAmountDue(feeId, newDue, err)) {
				MessageBox::Show(L"Amount due updated.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadBillingView();
			}
			else {
				MessageBox::Show(String::IsNullOrWhiteSpace(err) ? L"Could not update amount due." : err,
					L"Update Failed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnBillingDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (billingSvc_ == nullptr) return;

		int feeId = GetSelectedFeeId();
		if (feeId <= 0) {
			MessageBox::Show(L"Select a fee row to delete.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		String^ err = nullptr;
		try {
			if (billingSvc_->DeleteFeeRecord(feeId, err)) {
				MessageBox::Show(L"Fee record deleted.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadBillingView();
			}
			else {
				MessageBox::Show(String::IsNullOrWhiteSpace(err) ? L"Could not delete fee record." : err,
					L"Delete Failed", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void dgvBilling_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (dgvBilling->CurrentRow == nullptr || dgvBilling->CurrentRow->Cells->Count < 5) return;
		txtBillingStudentId->Text = Convert::ToString(dgvBilling->CurrentRow->Cells[1]->Value);
		txtBillingSemesterId->Text = Convert::ToString(dgvBilling->CurrentRow->Cells[2]->Value);
		txtBillingAmountDue->Text = Convert::ToString(dgvBilling->CurrentRow->Cells[3]->Value);
	}
private: System::Void InitializeAccountsTab() {
	bool isSysAdmin = (currentUser_ != nullptr) && currentUser_->IsSysAdmin();

	txtAcctUsername->Enabled = isSysAdmin;
	btnAcctLookup->Enabled = isSysAdmin;
	btnAcctToggleActive->Enabled = isSysAdmin;
	txtAcctFirstName->Enabled = isSysAdmin;
	txtAcctLastName->Enabled = isSysAdmin;
	txtAcctEmail->Enabled = isSysAdmin;
	txtAcctPassword->Enabled = isSysAdmin;
	button1->Enabled = isSysAdmin;
	btnAcctRegisterFaculty->Enabled = isSysAdmin;
	btnAcctChangePassword->Enabled = isSysAdmin;
}

	private: System::Void ShowAccountInGrid(UserAccount^ acct) {
		DataTable^ dt = gcnew DataTable();
		dt->Columns->Add(L"AccountId", int::typeid);
		dt->Columns->Add(L"PersonId", int::typeid);
		dt->Columns->Add(L"Username", String::typeid);
		dt->Columns->Add(L"Role", String::typeid);
		dt->Columns->Add(L"IsActive", bool::typeid);
		dt->Columns->Add(L"CreatedAt", String::typeid);

		if (acct != nullptr) {
			String^ createdStr = (acct->CreatedAt != DateTime::MinValue)
				? acct->CreatedAt.ToString(L"yyyy-MM-dd HH:mm", System::Globalization::CultureInfo::InvariantCulture)
				: L"";
			dt->Rows->Add(acct->AccountId, acct->PersonId, acct->Username, acct->Role, acct->IsActive, createdStr);
		}
		dgvAccounts->DataSource = dt;
	}

	private: int GetSelectedAccountId() {
		if (dgvAccounts->CurrentRow != nullptr && dgvAccounts->CurrentRow->Cells->Count > 0) {
			int acctId = 0;
			if (int::TryParse(Convert::ToString(dgvAccounts->CurrentRow->Cells[0]->Value), acctId) && acctId > 0) {
				return acctId;
			}
		}
		return 0;
	}

	private: bool GetSelectedAccountActive() {
		if (dgvAccounts->CurrentRow != nullptr && dgvAccounts->CurrentRow->Cells->Count >= 5) {
			Object^ val = dgvAccounts->CurrentRow->Cells[4]->Value;
			if (val != nullptr && !Convert::IsDBNull(val)) {
				return Convert::ToBoolean(val);
			}
		}
		return true;
	}

	private: System::Void btnAcctLookup_Click(System::Object^ sender, System::EventArgs^ e) {
		if (authSvc_ == nullptr) return;
		String^ uname = txtAcctUsername->Text->Trim();
		if (String::IsNullOrWhiteSpace(uname)) {
			MessageBox::Show(L"Enter a username to look up.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			UserAccount^ acct = authSvc_->GetAccountByUsername(uname);
			if (acct == nullptr) {
				ShowAccountInGrid(nullptr);
				MessageBox::Show(L"Account not found.", L"Not Found", MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}
			ShowAccountInGrid(acct);
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Lookup Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnAcctToggleActive_Click(System::Object^ sender, System::EventArgs^ e) {
		if (authSvc_ == nullptr) return;
		int acctId = GetSelectedAccountId();
		if (acctId <= 0) {
			MessageBox::Show(L"Look up and select an account row first.", L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		bool nextActive = !GetSelectedAccountActive();
		try {
			if (authSvc_->SetAccountActive(acctId, nextActive)) {
				MessageBox::Show(nextActive ? L"Account activated." : L"Account deactivated.",
					L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
				String^ uname = txtAcctUsername->Text->Trim();
				if (!String::IsNullOrWhiteSpace(uname)) {
					ShowAccountInGrid(authSvc_->GetAccountByUsername(uname));
				}
			}
			else {
				MessageBox::Show(L"Failed to update account status.", L"Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnAcctChangePassword_Click(System::Object^ sender, System::EventArgs^ e) {
		if (authSvc_ == nullptr) return;
		int acctId = GetSelectedAccountId();
		String^ newPass = txtAcctPassword->Text;

		if (acctId <= 0 || String::IsNullOrEmpty(newPass)) {
			MessageBox::Show(L"Select an account row and enter a new password.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		try {
			if (authSvc_->ChangePassword(acctId, newPass)) {
				txtAcctPassword->Clear();
				MessageBox::Show(L"Password updated.", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
			else {
				MessageBox::Show(L"Could not update password.", L"Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: Person^ BuildPersonFromAcctInputs() {
		Person^ p = gcnew Person();
		p->FirstName = txtAcctFirstName->Text->Trim();
		p->LastName = txtAcctLastName->Text->Trim();
		p->Email = txtAcctEmail->Text->Trim();
		p->DateOfBirth = DateTime(2002, 1, 1);
		p->Gender = L"O";
		p->Phone = L"";
		p->Address = L"";
		p->Nationality = L"Ghanaian";
		return p;
	}

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		if (authSvc_ == nullptr) return;
		String^ uname = txtAcctUsername->Text->Trim();
		String^ pass = txtAcctPassword->Text;
		String^ first = txtAcctFirstName->Text->Trim();
		String^ last = txtAcctLastName->Text->Trim();

		if (String::IsNullOrWhiteSpace(uname) || String::IsNullOrEmpty(pass) ||
			String::IsNullOrWhiteSpace(first) || String::IsNullOrWhiteSpace(last)) {
			MessageBox::Show(L"Enter Username, First Name, Last Name, and Password.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		Person^ person = BuildPersonFromAcctInputs();
		Student^ student = gcnew Student();
		student->StudentIndex = L"STU-" + DateTime::Now.ToString(L"MMddHHmmss");
		student->ProgrammeId = 1;
		student->AdmissionDate = DateTime::Today;
		student->YearGroup = DateTime::Today.Year;
		student->GuardianName = L"";
		student->GuardianPhone = L"";
		student->PreviousSchool = L"";

		try {
			if (authSvc_->RegisterStudentAccount(person, student, uname, pass)) {
				txtAcctPassword->Clear();
				ShowAccountInGrid(authSvc_->GetAccountByUsername(uname));
				MessageBox::Show(L"Student account created (Person ID: " + person->PersonId.ToString() + L").",
					L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
			else {
				MessageBox::Show(L"Failed to register student account.", L"Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Registration Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void btnAcctRegisterFaculty_Click(System::Object^ sender, System::EventArgs^ e) {
		if (authSvc_ == nullptr) return;
		String^ uname = txtAcctUsername->Text->Trim();
		String^ pass = txtAcctPassword->Text;
		String^ first = txtAcctFirstName->Text->Trim();
		String^ last = txtAcctLastName->Text->Trim();

		if (String::IsNullOrWhiteSpace(uname) || String::IsNullOrEmpty(pass) ||
			String::IsNullOrWhiteSpace(first) || String::IsNullOrWhiteSpace(last)) {
			MessageBox::Show(L"Enter Username, First Name, Last Name, and Password.",
				L"Validation", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		Person^ person = BuildPersonFromAcctInputs();
		Faculty^ fac = gcnew Faculty();
		fac->StaffId = L"STF-" + DateTime::Now.ToString(L"MMddHHmmss");
		fac->DeptId = 1;
		fac->AcademicRank = L"Lecturer";
		fac->Qualification = L"MSc";
		fac->HireDate = DateTime::Today;

		try {
			if (authSvc_->RegisterFacultyAccount(person, fac, uname, pass)) {
				txtAcctPassword->Clear();
				ShowAccountInGrid(authSvc_->GetAccountByUsername(uname));
				MessageBox::Show(L"Faculty account created (Person ID: " + person->PersonId.ToString() + L").",
					L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
			else {
				MessageBox::Show(L"Failed to register faculty account.", L"Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show(ex->Message, L"Registration Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}

	private: System::Void dgvAccounts_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (dgvAccounts->CurrentRow != nullptr && dgvAccounts->CurrentRow->Cells->Count >= 3) {
			txtAcctUsername->Text = Convert::ToString(dgvAccounts->CurrentRow->Cells[2]->Value);
		}
	}
};
}

