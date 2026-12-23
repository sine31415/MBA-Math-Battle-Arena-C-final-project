#pragma once
#include "GameEngine.h"
#include "RenderSystem.h"
#include "AssetManager.h"





namespace CppCLRWinFormsProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for Form1
	/// </summary>
	public ref class Form1 : public System::Windows::Forms::Form
	{
    private: MBA::GameEngine* engine;
    private: MBA::AssetManager^ assets;
    private: bool keyW, keyA, keyS, keyD, dialogOpen;
    private: System::Diagnostics::Stopwatch^ clock;
    private: double updateMsSum;
    private: double renderMsSum;
    private: int perfSamples;
    private: int renderSamples;
    private: float uiRefreshElapsed;
	public:
		Form1(void)
		{
			InitializeComponent();

			InitGame();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~Form1()
		{
			ShutdownGame();

			if (components)
			{
				delete components;
			}

		}
    private: System::Windows::Forms::PictureBox^ picArena;
    protected:
    private: System::Windows::Forms::Button^ btnStart;
    private: System::Windows::Forms::Button^ btnPause;
    private: System::Windows::Forms::Button^ btnRestart;
    private: System::Windows::Forms::Button^ btnWeapon;
    private: System::Windows::Forms::Button^ btnInteract;
    private: System::Windows::Forms::ProgressBar^ hpBar;
    private: System::Windows::Forms::ProgressBar^ spBar;
    private: System::Windows::Forms::Label^ lblHP;
    private: System::Windows::Forms::Label^ lblSP;
    private: System::Windows::Forms::Label^ lblPlayer;
    private: System::Windows::Forms::Label^ lblStats;
    private: System::Windows::Forms::Label^ lblMessage;
    private: System::Windows::Forms::Timer^ gameTimer;
    private: System::ComponentModel::IContainer^ components;



	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
            this->components = (gcnew System::ComponentModel::Container());
            this->picArena = (gcnew System::Windows::Forms::PictureBox());
            this->btnStart = (gcnew System::Windows::Forms::Button());
            this->btnPause = (gcnew System::Windows::Forms::Button());
            this->btnRestart = (gcnew System::Windows::Forms::Button());
            this->btnWeapon = (gcnew System::Windows::Forms::Button());
            this->btnInteract = (gcnew System::Windows::Forms::Button());
            this->hpBar = (gcnew System::Windows::Forms::ProgressBar());
            this->spBar = (gcnew System::Windows::Forms::ProgressBar());
            this->lblHP = (gcnew System::Windows::Forms::Label());
            this->lblSP = (gcnew System::Windows::Forms::Label());
            this->lblPlayer = (gcnew System::Windows::Forms::Label());
            this->lblStats = (gcnew System::Windows::Forms::Label());
            this->lblMessage = (gcnew System::Windows::Forms::Label());
            this->gameTimer = (gcnew System::Windows::Forms::Timer(this->components));
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picArena))->BeginInit();
            this->SuspendLayout();
            // 
            // picArena
            // 
            this->picArena->Location = System::Drawing::Point(16, 15);
            this->picArena->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->picArena->Name = L"picArena";
            this->picArena->Size = System::Drawing::Size(1067, 750);
            this->picArena->TabIndex = 0;
            this->picArena->TabStop = false;
            // 
            // btnStart
            // 
            this->btnStart->Location = System::Drawing::Point(1107, 478);
            this->btnStart->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->btnStart->Name = L"btnStart";
            this->btnStart->Size = System::Drawing::Size(307, 40);
            this->btnStart->TabIndex = 1;
            this->btnStart->Text = L"Start";
            this->btnStart->UseVisualStyleBackColor = true;
            this->btnStart->Click += gcnew System::EventHandler(this, &Form1::btnStart_Click);
            // 
            // btnPause
            // 
            this->btnPause->Location = System::Drawing::Point(1107, 525);
            this->btnPause->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->btnPause->Name = L"btnPause";
            this->btnPause->Size = System::Drawing::Size(307, 40);
            this->btnPause->TabIndex = 2;
            this->btnPause->Text = L"Pause";
            this->btnPause->UseVisualStyleBackColor = true;
            // 
            // btnRestart
            // 
            this->btnRestart->Location = System::Drawing::Point(1107, 572);
            this->btnRestart->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->btnRestart->Name = L"btnRestart";
            this->btnRestart->Size = System::Drawing::Size(307, 40);
            this->btnRestart->TabIndex = 3;
            this->btnRestart->Text = L"Restart";
            this->btnRestart->UseVisualStyleBackColor = true;
            // 
            // btnWeapon
            // 
            this->btnWeapon->Location = System::Drawing::Point(1107, 620);
            this->btnWeapon->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->btnWeapon->Name = L"btnWeapon";
            this->btnWeapon->Size = System::Drawing::Size(307, 40);
            this->btnWeapon->TabIndex = 4;
            this->btnWeapon->Text = L"Weapon";
            this->btnWeapon->UseVisualStyleBackColor = true;
            // 
            // btnInteract
            // 
            this->btnInteract->Location = System::Drawing::Point(1107, 668);
            this->btnInteract->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->btnInteract->Name = L"btnInteract";
            this->btnInteract->Size = System::Drawing::Size(307, 40);
            this->btnInteract->TabIndex = 5;
            this->btnInteract->Text = L"Interact";
            this->btnInteract->UseVisualStyleBackColor = true;
            // 
            // hpBar
            // 
            this->hpBar->Location = System::Drawing::Point(1107, 80);
            this->hpBar->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->hpBar->Name = L"hpBar";
            this->hpBar->Size = System::Drawing::Size(307, 22);
            this->hpBar->TabIndex = 6;
            this->hpBar->Click += gcnew System::EventHandler(this, &Form1::hpBar_Click);
            // 
            // spBar
            // 
            this->spBar->Location = System::Drawing::Point(1107, 152);
            this->spBar->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->spBar->Name = L"spBar";
            this->spBar->Size = System::Drawing::Size(307, 22);
            this->spBar->TabIndex = 7;
            // 
            // lblHP
            // 
            this->lblHP->AutoSize = true;
            this->lblHP->Font = (gcnew System::Drawing::Font(L"新細明體", 15, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(136)));
            this->lblHP->Location = System::Drawing::Point(1107, 50);
            this->lblHP->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblHP->Name = L"lblHP";
            this->lblHP->Size = System::Drawing::Size(33, 20);
            this->lblHP->TabIndex = 8;
            this->lblHP->Text = L"HP";
            // 
            // lblSP
            // 
            this->lblSP->AutoSize = true;
            this->lblSP->Font = (gcnew System::Drawing::Font(L"新細明體", 15, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(136)));
            this->lblSP->Location = System::Drawing::Point(1107, 122);
            this->lblSP->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblSP->Name = L"lblSP";
            this->lblSP->Size = System::Drawing::Size(29, 20);
            this->lblSP->TabIndex = 9;
            this->lblSP->Text = L"SP";
            // 
            // lblPlayer
            // 
            this->lblPlayer->AutoSize = true;
            this->lblPlayer->Location = System::Drawing::Point(1107, 200);
            this->lblPlayer->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblPlayer->Name = L"lblPlayer";
            this->lblPlayer->Size = System::Drawing::Size(43, 15);
            this->lblPlayer->TabIndex = 10;
            this->lblPlayer->Text = L"Player";
            this->lblPlayer->Font = gcnew System::Drawing::Font(
                L"Microsoft JhengHei", 14, FontStyle::Bold
            );
            // 
            // lblStats
            // 
            this->lblStats->AutoSize = true;
            this->lblStats->Location = System::Drawing::Point(1107, 238);
            this->lblStats->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblStats->Name = L"lblStats";
            this->lblStats->Size = System::Drawing::Size(34, 15);
            this->lblStats->TabIndex = 11;
            this->lblStats->Text = L"Stats";
            this->lblStats->Font = gcnew System::Drawing::Font(
                L"Microsoft JhengHei", 13, FontStyle::Regular
            );
            // 
            // lblMessage
            // 
            this->lblMessage->Location = System::Drawing::Point(1107, 415);
            this->lblMessage->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblMessage->Name = L"lblMessage";
            this->lblMessage->Size = System::Drawing::Size(307, 62);
            this->lblMessage->TabIndex = 12;
            this->lblMessage->Text = L"Message";
            this->lblMessage->Font = gcnew System::Drawing::Font(
                L"Microsoft JhengHei", 11, FontStyle::Bold
            );
            // 
            // Form1
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(8, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(1440, 780);
            this->Controls->Add(this->lblMessage);
            this->Controls->Add(this->lblStats);
            this->Controls->Add(this->lblPlayer);
            this->Controls->Add(this->lblSP);
            this->Controls->Add(this->lblHP);
            this->Controls->Add(this->spBar);
            this->Controls->Add(this->hpBar);
            this->Controls->Add(this->btnInteract);
            this->Controls->Add(this->btnWeapon);
            this->Controls->Add(this->btnRestart);
            this->Controls->Add(this->btnPause);
            this->Controls->Add(this->btnStart);
            this->Controls->Add(this->picArena);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->Margin = System::Windows::Forms::Padding(4, 4, 4, 4);
            this->MaximizeBox = false;
            this->Name = L"Form1";
            this->Text = L"Math Battle Arena V0.2";
            this->Load += gcnew System::EventHandler(this, &Form1::Form1_Load);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picArena))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();

        }
#pragma endregion
	private: System::Void Form1_Load(System::Object^ sender, System::EventArgs^ e) {
	}



	private:

    void InitGame()
    {
        engine = new MBA::GameEngine();
        assets = gcnew MBA::AssetManager();
        MBA::InitializeFloor(assets);
        clock = System::Diagnostics::Stopwatch::StartNew();
        uiRefreshElapsed = 0.0f;
        updateMsSum = 0.0;
        renderMsSum = 0.0;
        perfSamples = 0;
        renderSamples = 0;
        ClearKeys();
        dialogOpen = false;
        this->KeyPreview = true;
        this->KeyDown += gcnew KeyEventHandler(this, &Form1::GameKeyDown);
        this->KeyUp += gcnew KeyEventHandler(this, &Form1::GameKeyUp);
        this->Deactivate += gcnew EventHandler(this, &Form1::GameDeactivate);
        picArena->Paint += gcnew PaintEventHandler(this, &Form1::ArenaPaint);
        picArena->MouseDown += gcnew MouseEventHandler(this, &Form1::ArenaMouseDown);
        btnStart->Click += gcnew EventHandler(this, &Form1::StartClick);
        btnPause->Click += gcnew EventHandler(this, &Form1::PauseClick);
        btnRestart->Click += gcnew EventHandler(this, &Form1::RestartClick);
        btnWeapon->Click += gcnew EventHandler(this, &Form1::WeaponClick);
        btnInteract->Click += gcnew EventHandler(this, &Form1::InteractClick);
        gameTimer->Interval = 33;
        gameTimer->Tick += gcnew EventHandler(this, &Form1::GameTick);
        RefreshGameUI();
        gameTimer->Start();
    }

    void ShutdownGame()
    {
        if (gameTimer != nullptr) gameTimer->Stop();
        MBA::ReleaseFloor();
        delete engine;
        engine = nullptr;
        if (assets != nullptr) {
            delete assets;
            assets = nullptr;
        }
    }

    void ClearKeys() { keyW = keyA = keyS = keyD = false; }
    void GameDeactivate(Object^ sender, EventArgs^ e) { ClearKeys(); }

    void StartClick(Object^ sender, EventArgs^ e)
    {
        ClearKeys(); engine->Start(); RefreshGameUI();
    }
    void RestartClick(Object^ sender, EventArgs^ e) { StartClick(sender,e); }
    void PauseClick(Object^ sender, EventArgs^ e)
    {
        ClearKeys(); engine->TogglePause(); RefreshGameUI();
    }
    void WeaponClick(Object^ sender, EventArgs^ e)
    {
        engine->CycleWeapon(); RefreshGameUI();
    }
    void InteractClick(Object^ sender, EventArgs^ e) { Interact(); }

    void GameKeyDown(Object^ sender, KeyEventArgs^ e)
    {
        if (dialogOpen) return;
        switch (e->KeyCode)
        {
        case Keys::W: keyW = true; break;
        case Keys::A: keyA = true; break;
        case Keys::S: keyS = true; break;
        case Keys::D: keyD = true; break;
        case Keys::E: case Keys::Q: case Keys::P: break;
        default: return;
        }
        // Handled, not SuppressKeyPress: keep KeyUp available.
        e->Handled = true;
    }

    void GameKeyUp(Object^ sender, KeyEventArgs^ e)
    {
        if (dialogOpen) return;
        switch (e->KeyCode)
        {
        case Keys::W: keyW = false; break;
        case Keys::A: keyA = false; break;
        case Keys::S: keyS = false; break;
        case Keys::D: keyD = false; break;
        case Keys::E: Interact(); break;
        case Keys::Q: engine->CycleWeapon(); RefreshGameUI(); break;
        case Keys::P: ClearKeys(); engine->TogglePause(); RefreshGameUI(); break;
        default: return;
        }
        e->Handled = true;
    }


    void GameTick(Object^ sender, EventArgs^ e)
    {
        if (engine == nullptr || dialogOpen) return;

        float dt = static_cast<float>(clock->Elapsed.TotalSeconds);
        clock->Restart();

        // 測量遊戲邏輯更新時間
        long long updateStart =
            System::Diagnostics::Stopwatch::GetTimestamp();

        engine->Update(dt, keyW, keyS, keyA, keyD);

        long long updateEnd =
            System::Diagnostics::Stopwatch::GetTimestamp();

        updateMsSum +=
            (updateEnd - updateStart) * 1000.0 /
            System::Diagnostics::Stopwatch::Frequency;

        // 每 0.1 秒更新一次 UI
        uiRefreshElapsed += dt;

        if (uiRefreshElapsed >= 0.1f)
        {
            uiRefreshElapsed = 0.0f;
            RefreshGameUI();
        }

        // 要求重繪遊戲畫面
        picArena->Invalidate();

        // 每 30 次更新輸出一次效能數據
        perfSamples++;

        if (perfSamples >= 30)
        {
            double renderAverage = renderSamples > 0
                ? renderMsSum / renderSamples
                : 0.0;

            System::Diagnostics::Debug::WriteLine(
                String::Format(
                    "Update 平均: {0:F2} ms | Render 平均: {1:F2} ms | Render 次數: {2}",
                    updateMsSum / perfSamples,
                    renderAverage,
                    renderSamples
                )
            );

            updateMsSum = 0.0;
            renderMsSum = 0.0;
            perfSamples = 0;
            renderSamples = 0;
        }
    }


    void ArenaMouseDown(Object^ sender, MouseEventArgs^ e)
    {
        if (e->Button != System::Windows::Forms::MouseButtons::Left)
            return;
        if (picArena->ClientSize.Width <= 0 || picArena->ClientSize.Height <= 0) return;
        float x = e->X * MBA::MapW / picArena->ClientSize.Width;
        float y = e->Y * MBA::MapH / picArena->ClientSize.Height;
        engine->Attack({x,y});
        RefreshGameUI();
    }

    void RefreshGameUI()
    {
        if (engine == nullptr) return;
        const MBA::Player& p = engine->player;
        hpBar->Maximum = p.maxHP;
        hpBar->Value = Math::Max(0, Math::Min(p.hp,p.maxHP));
        spBar->Maximum = (int)p.maxSP;
        spBar->Value = Math::Max(0, Math::Min((int)p.sp,(int)p.maxSP));
        lblHP->Text = String::Format("HP: {0}/{1}",p.hp,p.maxHP);
        lblSP->Text = String::Format("SP: {0}/{1}",(int)p.sp,(int)p.maxSP);
        lblPlayer->Text = String::Format("Level {0}   Gold: {1}",p.level,p.gold);
        lblStats->Text = String::Format(
            "Wave: {0}/3\r\nEnemies: {1}\r\nATK: {2}\r\nEXP: {3}/100\r\nWeapon: {4} Lv.{5}\r\nSpeed: {6}",
            gcnew array<Object^>{engine->wave, (int)engine->enemies.size(), p.atk, p.exp, gcnew String(engine->WeaponName()), engine->WeaponLevel(), (int)p.speed});
        lblMessage->Text = gcnew String(engine->message.c_str());
        bool running = engine->state == MBA::State::Running;
        bool paused = engine->state == MBA::State::Paused;
        btnStart->Enabled = engine->state == MBA::State::Ready;
        btnRestart->Enabled = engine->state != MBA::State::Ready;
        btnPause->Enabled = running || paused;
        btnPause->Text = paused ? gcnew String("Resume") : gcnew String("Pause");
        btnWeapon->Enabled = running;
        btnInteract->Enabled = running;
        picArena->Invalidate();
    }

    

    // This function builds a small modal form in code. No second Designer form needed.

// 將原本的英文題目轉換成數學表示法
    String^ MathQuestionText(const std::string& text)
    {
        if (text == "What is d/dx (x^3)?")
            return L"求導數：d/dx (x³)";

        if (text == "Evaluate integral_0^1 2x dx.")
            return L"計算定積分：∫₀¹ 2x dx";

        if (text == "What is lim(x->0) sin(x)/x?")
            return L"計算極限：limₓ→₀ (sin x)/x";

        if (text == "What is d/dx [ln(x)] for x>0?")
            return L"求導數：d/dx [ln(x)]，x > 0";

        if (text == "Evaluate integral_0^pi sin(x) dx.")
            return L"計算定積分：∫₀^π sin(x) dx";

        if (text == "What is d/dx [exp(2x)]?")
            return L"求導數：d/dx (e²ˣ)";

        if (text == "What is lim(x->0) (1-cos(x))/x^2?")
            return L"計算極限：limₓ→₀ (1-cos x)/x²";

        if (text == "What is d/dx [x cos(x)]?")
            return L"求導數：d/dx [x cos(x)]";

        if (text == "Evaluate integral_1^e (1/x) dx.")
            return L"計算定積分：∫₁ᵉ (1/x) dx";

        return gcnew String(text.c_str());
    }

    // 將答案選項轉換成數學表示法
    String^ MathChoiceText(const std::string& text)
    {
        if (text == "x^2") return L"x²";
        if (text == "3x^2") return L"3x²";
        if (text == "1/2") return L"½";
        if (text == "Infinity") return L"∞";
        if (text == "Does not exist") return L"不存在";

        if (text == "exp(2x)") return L"e²ˣ";
        if (text == "2x exp(2x)") return L"2xe²ˣ";
        if (text == "2 exp(x)") return L"2eˣ";
        if (text == "2 exp(2x)") return L"2e²ˣ";

        if (text == "-x sin(x)") return L"-x sin(x)";
        if (text == "cos(x)-x sin(x)") return L"cos(x) - x sin(x)";
        if (text == "cos(x)+x sin(x)") return L"cos(x) + x sin(x)";

        return gcnew String(text.c_str());
    }

    int ShowChoice(String^ caption, String^ question, array<String^>^ options)
    {
        Form^ dlg = gcnew Form();
        dlg->Text = caption;
        dlg->ClientSize = System::Drawing::Size(460, 100 + options->Length * 43);
        dlg->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        dlg->StartPosition = FormStartPosition::CenterParent;
        dlg->MaximizeBox = false; dlg->MinimizeBox = false;
        dlg->ShowInTaskbar = false;
        Label^ prompt = gcnew Label();

        prompt->Text = question;
        prompt->Location = Point(15, 15);
        prompt->Size = System::Drawing::Size(430, 70);

        
        prompt->TextAlign = ContentAlignment::MiddleCenter;
        prompt->Font = gcnew System::Drawing::Font(
            L"Microsoft JhengHei", 18, FontStyle::Bold
        );

        dlg->Controls->Add(prompt);
        ListBox^ list = gcnew ListBox();
        list->Font = gcnew System::Drawing::Font(
            L"Microsoft JhengHei", 16, FontStyle::Bold
        );
        list->ItemHeight = 35;
        list->Location = Point(15,85);
        list->Size = System::Drawing::Size(430,options->Length * 25 + 10);
        for each (String^ option in options) list->Items->Add(option);
        dlg->Controls->Add(list);
        Button^ ok = gcnew Button();
        ok->Text = "Confirm"; ok->Location = Point(245,100+options->Length*25);
        ok->Size = System::Drawing::Size(95,32);
        ok->DialogResult = System::Windows::Forms::DialogResult::OK;
        Button^ cancel = gcnew Button();
        cancel->Text = "Cancel"; cancel->Location = Point(350,100+options->Length*25);
        cancel->Size = System::Drawing::Size(95,32);
        cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        dlg->Controls->Add(ok); dlg->Controls->Add(cancel);
        dlg->AcceptButton = ok; dlg->CancelButton = cancel;
        dlg->ClientSize = System::Drawing::Size(460,145+options->Length*25);
        auto result = dlg->ShowDialog(this);
        int choice = result == System::Windows::Forms::DialogResult::OK ? list->SelectedIndex : -1;
        delete dlg;
        return choice;
    }

    void Interact()
    {
        if (dialogOpen || engine->state != MBA::State::Running) return;
        MBA::Interaction hit = engine->FindInteraction();
        if (hit.type == MBA::InteractType::None)
        {
            engine->message = "Move closer to a chest or the shop, then press E.";
            RefreshGameUI(); return;
        }
        ClearKeys(); dialogOpen = true; gameTimer->Stop();
        if (hit.type == MBA::InteractType::Chest)
        {
            const MBA::Question& question = engine->GetQuestion(hit.index);
            array<String^>^ options = gcnew array<String^>((int)question.choices.size());
            for (int i=0;i<options->Length;++i)
                options[i] = String::Format("{0}. {1}",
                    ((System::Char)(L'A' + i)),
                    MathChoiceText(question.choices[i]));
            int answer = ShowChoice(
                "Math Treasure Chest",
                MathQuestionText(question.text),
                options
            );
            if (answer >= 0) engine->AnswerChest(hit.index,answer);
        }
        else
        {
            auto products = engine->GetShopProducts();
            array<String^>^ options = gcnew array<String^>((int)products.size());
            for (int i=0;i<options->Length;++i) {
                const auto& p = products[i];
                String^ availability = p.available ? String::Empty : gcnew String(" (unavailable)");
                options[i] = String::Format("{0} - {1} gold{2}", gcnew String(p.name.c_str()), p.price, availability);
            }
            int choice = ShowChoice("Shop",String::Format("Your gold: {0}",engine->player.gold),options);
            if (choice >= 0) engine->Buy(choice);
        }
        dialogOpen = false; ClearKeys(); RefreshGameUI(); clock->Restart(); gameTimer->Start();
    }

    void ArenaPaint(Object^ sender, PaintEventArgs^ e)
    {
        if (engine == nullptr) return;
        if (picArena->ClientSize.Width <= 0 || picArena->ClientSize.Height <= 0) return;

        System::Drawing::Graphics^ g = e->Graphics;
        System::Drawing::Drawing2D::GraphicsState^ saved = g->Save();
        g->ScaleTransform(
            picArena->ClientSize.Width / MBA::MapW,
            picArena->ClientSize.Height / MBA::MapH);

        long long renderStart =
            System::Diagnostics::Stopwatch::GetTimestamp();

        MBA::RenderArena(g, *engine, this->Font, assets);

        long long renderEnd =
            System::Diagnostics::Stopwatch::GetTimestamp();

        double renderMs =
            (renderEnd - renderStart) * 1000.0 /
            System::Diagnostics::Stopwatch::Frequency;

        renderMsSum += renderMs;
        renderSamples++;
        g->Restore(saved);
    }
    private: System::Void hpBar_Click(System::Object^ sender, System::EventArgs^ e) {
    }
private: System::Void btnStart_Click(System::Object^ sender, System::EventArgs^ e) {
}
};
}
