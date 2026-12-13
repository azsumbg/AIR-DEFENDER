#include "framework.h"
#include "AIR DEFENDER.h"
#include <mmsystem.h>
#include <d2d1.h>
#include <dwrite.h>
#include "airfight.h"
#include "D2BMPLOADER.h"
#include "ErrH.h"
#include "FCheck.h"
#include "gifresizer.h"
#include "TextDecoder.h"
#include <chrono>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "airfight.lib")
#pragma comment(lib, "d2bmploader.lib")
#pragma comment(lib, "errh.lib")
#pragma comment(lib, "fcheck.lib")
#pragma comment(lib, "gifresizer.lib")
#pragma comment(lib, "textdecoder.lib")

constexpr wchar_t bWinClassName[]{ L"AIRFIGHT" };
constexpr char tmp_file[]{ ".\\res\\data\\temp.dat" };
constexpr wchar_t Ltmp_file[]{ L".\\res\\data\\temp.dat" };
constexpr wchar_t snd_file[]{ L".\\res\\snd\\main.wav" };
constexpr wchar_t rec_file[]{ L".\\res\\data\\record.dat" };
constexpr wchar_t save_file[]{ L".\\res\\data\\save.dat" };
constexpr wchar_t help_file[]{ L".\\res\\data\\help.dat" };
constexpr wchar_t config_file[]{ L".\\res\\data\\config.dat" };

constexpr int mNew{ 1001 };
constexpr int mLvl{ 1002 };
constexpr int mExit{ 1003 };
constexpr int mSave{ 1004 };
constexpr int mLoad{ 1005 };
constexpr int mHoF{ 1006 };

constexpr int first_record{ 2001 };
constexpr int no_record{ 2002 };
constexpr int record{ 2003 };

WNDCLASS bWinClass{};
HINSTANCE bIns{ nullptr };
HICON mainIcon{ nullptr };
HCURSOR mainCur{ nullptr };
HCURSOR outCur{ nullptr };
HMENU bBar{ nullptr };
HMENU bStore{ nullptr };
HMENU bMain{ nullptr };
HWND bHwnd{ nullptr };

MSG bMsg{};
BOOL bRet{ 0 };

POINT cur_pos{};

UINT bTimer{ 0 };

D2D1_RECT_F b1Rect{ 50.0f, 10.0f, scr_width / 3.0f - 40.0f, 40.0f };
D2D1_RECT_F b2Rect{ scr_width / 3.0f + 50.0f, 10.0f, scr_width * 2.0f / 3.0f - 40.0f, 40.0f };
D2D1_RECT_F b3Rect{ scr_width * 2.0f / 3.0f + 50.0f, 10.0f, scr_width - 50.0f, 40.0f };

D2D1_RECT_F b1TxtRect{ 80.0f, 15.0f, scr_width / 3.0f - 40.0f, 40.0f };
D2D1_RECT_F b2TxtRect{ scr_width / 3.0f + 80.0f, 15.0f, scr_width * 2.0f / 3.0f - 40.0f, 40.0f };
D2D1_RECT_F b3TxtRect{ scr_width * 2.0f / 3.0f + 70.0f, 15.0f, scr_width - 50.0f, 40.0f };

air::RANDIT Rand{};

ID2D1Factory* iFactory{ nullptr };
ID2D1HwndRenderTarget* Draw{ nullptr };

ID2D1RadialGradientBrush* b1BckgBrush{ nullptr };
ID2D1RadialGradientBrush* b2BckgBrush{ nullptr };
ID2D1RadialGradientBrush* b3BckgBrush{ nullptr };
ID2D1RadialGradientBrush* SunBrush{ nullptr };

ID2D1SolidColorBrush* statBrush{ nullptr };
ID2D1SolidColorBrush* txtBrush{ nullptr };
ID2D1SolidColorBrush* hgltBrush{ nullptr };
ID2D1SolidColorBrush* inactBrush{ nullptr };
ID2D1SolidColorBrush* blackBrush{ nullptr };
ID2D1SolidColorBrush* lifeBrush{ nullptr };

IDWriteFactory* iWriteFactory{ nullptr };
IDWriteTextFormat* nrmText{ nullptr };
IDWriteTextFormat* midText{ nullptr };
IDWriteTextFormat* bigText{ nullptr };

ID2D1Bitmap* bmpBomb{ nullptr };
ID2D1Bitmap* bmpBullet{ nullptr };

ID2D1Bitmap* bmpSmallCloud{ nullptr };
ID2D1Bitmap* bmpMidCloud{ nullptr };
ID2D1Bitmap* bmpBigCloud{ nullptr };

ID2D1Bitmap* bmpArmor{ nullptr };
ID2D1Bitmap* bmpGun{ nullptr };
ID2D1Bitmap* bmpLifes{ nullptr };
ID2D1Bitmap* bmpPoints{ nullptr };

ID2D1Bitmap* bmpLogo{ nullptr };
ID2D1Bitmap* bmpLevel{ nullptr };
ID2D1Bitmap* bmpWin{ nullptr };
ID2D1Bitmap* bmpLoose{ nullptr };
ID2D1Bitmap* bmpRecord{ nullptr };

ID2D1Bitmap* bmpExplosion[24]{ nullptr };

ID2D1Bitmap* bmpAmphibia[6]{ nullptr };
ID2D1Bitmap* bmpBomber[6]{ nullptr };
ID2D1Bitmap* bmpBoss1[4]{ nullptr };
ID2D1Bitmap* bmpBoss2[2]{ nullptr };
ID2D1Bitmap* bmpFighter[61]{ nullptr };
ID2D1Bitmap* bmpSmallFighter[10]{ nullptr };

ID2D1Bitmap* bmpIntro[72]{ nullptr };
ID2D1Bitmap* bmpPause[17]{ nullptr };

ID2D1Bitmap* bmpBridge[4]{ nullptr };
ID2D1Bitmap* bmpIsle[10]{ nullptr };
ID2D1Bitmap* bmpRiver[120]{ nullptr };

ID2D1Bitmap* bmpHero[6]{ nullptr };

//////////////////////////////////////////////////////////////

float secs{ 240.0f };

int level{ 1 };
int score{ 0 };

wchar_t current_player[16]{ L"TARLYO" };

bool pause{ false };
bool sound{ true };
bool in_client{ true };
bool show_help{ false };
bool b1Hglt{ false };
bool b2Hglt{ false };
bool b3Hglt{ false };
bool name_set{ false };

bool hero_killed{ false };
bool level_skipped = false;
bool boss_active{ false };

dirs nature_dir = dirs::stop;
bool need_field_up{ false };
bool need_field_down{ false };

bool restarted{ false };

///////////////////////////////////////////////////////////////

float scale_x{ 0 };
float scale_y{ 0 };

D2D1_RECT_F Sun{};

air::BAG<air::FIELD*>FieldsBag(2);
air::FIELD* Intro{ air::FIELD::create(fields::intro, 0, 0) };
air::FIELD* Pause{ air::FIELD::create(fields::pause, 0, 0) };

air::HERO* Hero{ nullptr };

air::BAG<air::FIELD*>bClouds;

air::BAG<air::EVILS*>bEvils;

air::BAG<air::FADING>bAssets;

air::BAG<air::SHOT*>bEvilShots;
air::BAG<air::SHOT*>bHeroShots;

air::BAG<air::EXPLOSION*>bExplosions;

///////////////////////////////////////////////////////////////

template<typename T>concept HasRelease = requires(T check)
{
	check.Release();
};
template<HasRelease T>bool FreeMem(T** var)
{
	if ((*var))
	{
		(*var)->Release();
		(*var) = nullptr;
		return true;
	}

	return false;
}
void LogErr(const wchar_t* txt)
{
	std::wofstream err{ L".\\res\\data\\error.log",std::ios::app };

	err << txt << L" Time stamp: " << std::chrono::system_clock::now() << std::endl;

	err.close();
}
void ReleaseResources()
{
	if (!FreeMem(&iFactory))LogErr(L"Error releasing main D2D1Factory !");
	if (!FreeMem(&Draw))LogErr(L"Error releasing main D2D1HwndRenderTarget !");

	if (!FreeMem(&b1BckgBrush))LogErr(L"Error releasing b1BckgBrush !");
	if (!FreeMem(&b2BckgBrush))LogErr(L"Error releasing b2BckgBrush !");
	if (!FreeMem(&b3BckgBrush))LogErr(L"Error releasing b3BckgBrush !");
	if (!FreeMem(&SunBrush))LogErr(L"Error releasing SunBrush !");
	if (!FreeMem(&txtBrush))LogErr(L"Error releasing txtBrush !");
	if (!FreeMem(&hgltBrush))LogErr(L"Error releasing hgltBrush !");
	if (!FreeMem(&inactBrush))LogErr(L"Error releasing inactBrush !");
	if (!FreeMem(&statBrush))LogErr(L"Error releasing statBrush !");
	if (!FreeMem(&blackBrush))LogErr(L"Error releasing blackBrush !");
	if (!FreeMem(&lifeBrush))LogErr(L"Error releasing lifeBrush !");

	if (!FreeMem(&iWriteFactory))LogErr(L"Error releasing main D2D1WriteFactory !");
	if (!FreeMem(&nrmText))LogErr(L"Error releasing main nrmText !");
	if (!FreeMem(&midText))LogErr(L"Error releasing main midText !");
	if (!FreeMem(&bigText))LogErr(L"Error releasing main bigText !");

	if (!FreeMem(&bmpBomb))LogErr(L"Error releasing main bmpBomb !");
	if (!FreeMem(&bmpBullet))LogErr(L"Error releasing main bmpBullet !");
	if (!FreeMem(&bmpSmallCloud))LogErr(L"Error releasing main bmpSmallCloud !");
	if (!FreeMem(&bmpMidCloud))LogErr(L"Error releasing main bmpMidCloud !");
	if (!FreeMem(&bmpBigCloud))LogErr(L"Error releasing main bmpBigCloud !");

	if (!FreeMem(&bmpArmor))LogErr(L"Error releasing main bmpArmor !");
	if (!FreeMem(&bmpGun))LogErr(L"Error releasing main bmpGun !");
	if (!FreeMem(&bmpLifes))LogErr(L"Error releasing main bmpLifes !");
	if (!FreeMem(&bmpPoints))LogErr(L"Error releasing main bmpPoints !");

	if (!FreeMem(&bmpLogo))LogErr(L"Error releasing main bmpLogo !");
	if (!FreeMem(&bmpLevel))LogErr(L"Error releasing main bmpLevel !");
	if (!FreeMem(&bmpWin))LogErr(L"Error releasing main bmpWin !");
	if (!FreeMem(&bmpLoose))LogErr(L"Error releasing main bmpLoose !");
	if (!FreeMem(&bmpRecord))LogErr(L"Error releasing main bmpRecord !");

	for (int i = 0; i < 24; ++i)if (!FreeMem(&bmpExplosion[i]))LogErr(L"Error releasing main bmpExplosion set !");

	for (int i = 0; i < 6; ++i)if (!FreeMem(&bmpAmphibia[i]))LogErr(L"Error releasing main bmpAmphibia set !");
	for (int i = 0; i < 6; ++i)if (!FreeMem(&bmpBomber[i]))LogErr(L"Error releasing main bmpBomber set !");
	for (int i = 0; i < 4; ++i)if (!FreeMem(&bmpBoss1[i]))LogErr(L"Error releasing main bmpBoss1 set !");
	for (int i = 0; i < 2; ++i)if (!FreeMem(&bmpBoss2[i]))LogErr(L"Error releasing main bmpBoss2 set !");
	for (int i = 0; i < 61; ++i)if (!FreeMem(&bmpFighter[i]))LogErr(L"Error releasing main bmpFighter set !");
	for (int i = 0; i < 10; ++i)if (!FreeMem(&bmpSmallFighter[i]))LogErr(L"Error releasing main bmpSmallFighter set !");

	for (int i = 0; i < 72; ++i)if (!FreeMem(&bmpIntro[i]))LogErr(L"Error releasing main bmpIntro set !");
	for (int i = 0; i < 17; ++i)if (!FreeMem(&bmpPause[i]))LogErr(L"Error releasing main bmpPause set !");

	for (int i = 0; i < 4; ++i)if (!FreeMem(&bmpBridge[i]))LogErr(L"Error releasing main bmpBridge set !");
	for (int i = 0; i < 10; ++i)if (!FreeMem(&bmpIsle[i]))LogErr(L"Error releasing main bmpIsle set !");
	for (int i = 0; i < 120; ++i)if (!FreeMem(&bmpRiver[i]))LogErr(L"Error releasing main bmpRiver set !");

	for (int i = 0; i < 6; ++i)if (!FreeMem(&bmpHero[i]))LogErr(L"Error releasing main bmpHero set !");
}
void ErrExit(int what_happened)
{
	MessageBeep(MB_ICONERROR);
	MessageBox(bHwnd, ErrHandle(what_happened), L"Критична грешка !", MB_OK | MB_APPLMODAL | MB_ICONERROR);

	std::remove(tmp_file);
	ReleaseResources();
	exit(1);
}
BOOL CheckRecord()
{
	if (score < 1)return no_record;

	int result{ 0 };
	CheckFile(rec_file, &result);

	if (result == FILE_NOT_EXIST)
	{
		std::wofstream rec{ rec_file };
		rec << score << std::endl;
		for (int i = 0; i < 16; ++i)rec << static_cast<int>(current_player[i]) << std::endl;
		rec.close();

		return first_record;
	}
	else
	{
		std::wifstream check(rec_file);
		check >> result;
		check.close();
	}

	if (result < score)
	{
		std::wofstream rec{ rec_file };
		rec << score << std::endl;
		for (int i = 0; i < 16; ++i)rec << static_cast<int>(current_player[i]) << std::endl;
		rec.close();

		return record;
	}

	return no_record;
}
void GameOver()
{
	KillTimer(bHwnd, bTimer);
	PlaySound(NULL, NULL, NULL);

	switch (CheckRecord())
	{
	case no_record:
		Draw->BeginDraw();
		Draw->DrawBitmap(bmpLoose, FULL_SCREEN);
		Draw->EndDraw();
		if (sound)PlaySound(L".\\res\\snd\\loose.wav", NULL, SND_SYNC);
		else Sleep(4000);
		break;

	case first_record:
		Draw->BeginDraw();
		Draw->DrawBitmap(bmpWin, FULL_SCREEN);
		Draw->EndDraw();
		if (sound)PlaySound(L".\\res\\snd\\win.wav", NULL, SND_SYNC);
		else Sleep(4000);
		break;

	case record:
		Draw->BeginDraw();
		Draw->DrawBitmap(bmpRecord, FULL_SCREEN);
		Draw->EndDraw();
		if (sound)PlaySound(L".\\res\\snd\\record.wav", NULL, SND_SYNC);
		else Sleep(4000);
		break;
	}

	PostQuitMessage(0);
}
void InitGame()
{
	secs = 240.0f;

	level = 1;
	score = 0;

	wcscpy_s(current_player, L"TARLYO");
	name_set = false;
	hero_killed = false;
	level_skipped = false;
	boss_active = false;

	//////////////////////////////////////////////////

	nature_dir = dirs::down;
	need_field_up = false;
	need_field_down = false;

	if (!FieldsBag.empty())for (int i = 0; i < FieldsBag.size(); ++i)FreeMem(&FieldsBag[i]);
	FieldsBag.clear();
	for (float y = -700.0f; y < 2.0f * 700.0f; y += 700.0f)
		FieldsBag.push_back(air::FIELD::create(static_cast<fields>(Rand(0, 2)), 0, y));

	if (!bClouds.empty())for (int i = 0; i < bClouds.size(); ++i)FreeMem(&bClouds[i]);
	bClouds.clear();

	if (Hero)delete Hero;
	Hero = new air::HERO(Rand(20.0f, scr_width - 80.0f), Rand(scr_height / 2.0f, ground - 80.0f));

	Sun.left = Rand(50.0f, scr_width - 90.0f);
	Sun.right = Sun.left + 80.0f;
	Sun.top = Rand(sky + 5.0f, sky + 50.0f);
	Sun.bottom = Sun.top + 100.0f;

	if (restarted)
	{
		restarted = false;

		D2D1_GRADIENT_STOP gSunStops[5]{};
		gSunStops[0].position = 0;
		gSunStops[0].color = D2D1::ColorF(D2D1::ColorF::Khaki);
		gSunStops[1].position = 0.25f;
		gSunStops[1].color = D2D1::ColorF(D2D1::ColorF::Yellow);
		gSunStops[2].position = 0.50f;
		gSunStops[2].color = D2D1::ColorF(D2D1::ColorF::Gold);
		gSunStops[3].position = 0.75f;
		gSunStops[3].color = D2D1::ColorF(D2D1::ColorF::DarkOrange);
		gSunStops[4].position = 1.0f;
		gSunStops[4].color = D2D1::ColorF(D2D1::ColorF::Black);

		ID2D1GradientStopCollection* gColl{ nullptr };

		HRESULT hr = Draw->CreateGradientStopCollection(gSunStops, 5, &gColl);
		if (hr != S_OK)
		{
			LogErr(L"Error creating main D2D1 Gradient Stop Collection for Sun Radial Gradient Brush !");
			ErrExit(eD2D);
		}
		if (gColl)
		{
			hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(Sun.left +
				(Sun.right - Sun.left) / 2.0f, Sun.top + (Sun.bottom - Sun.top) / 2.0f), D2D1::Point2F(0, 0),
				(Sun.right - Sun.left) / 2.0f, (Sun.bottom - Sun.top) / 2.0f), gColl, &SunBrush);
			if (hr != S_OK)
			{
				LogErr(L"Error creating main D2D1 Radial Gradient Brush for Sun !");
				ErrExit(eD2D);
			}

			if (!FreeMem(&gColl))
			{
				LogErr(L"Error releasin D2D1 Radial Gradientstop collection !");
				ErrExit(eD2D);
			}
		}
	}

	if (!bEvils.empty())for (size_t i = 0; i < bEvils.size(); ++i)FreeMem(&bEvils[i]);
	bEvils.clear();

	bAssets.clear();

	if (!bEvilShots.empty())for (size_t i = 0; i < bEvilShots.size(); ++i)FreeMem(&bEvilShots[i]);
	bEvilShots.clear();

	if (!bHeroShots.empty())for (size_t i = 0; i < bHeroShots.size(); ++i)FreeMem(&bHeroShots[i]);
	bHeroShots.clear();

	if (!bExplosions.empty())for (size_t i = 0; i < bExplosions.size(); ++i)FreeMem(&bExplosions[i]);
	bExplosions.clear();
}
void HallofFame()
{
	int result{ 0 };

	CheckFile(rec_file, &result);

	if (result == FILE_NOT_EXIST)
	{
		if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
		MessageBox(bHwnd, L"Все още няма рекорд на играта !\n\nПостарай се повече !", L"Липсва файл !",
			MB_OK | MB_APPLMODAL | MB_ICONASTERISK);
		return;
	}

	wchar_t txt[75]{ L"НАЙ-ДОБЪР ПИЛОТ: " };
	wchar_t saved_player[16]{ L"0" };
	wchar_t saved_score[5]{ L"0" };

	result = 0;

	std::wifstream rec{ rec_file };
	rec >> result;
	wsprintf(saved_score, L"%d", result);

	for (int i = 0; i < 16; ++i)
	{
		int letter = 0;
		rec >> letter;

		saved_player[i] = static_cast<wchar_t>(letter);
	}

	rec.close();

	wcscat_s(txt, saved_player);
	wcscat_s(txt, L"\n\nСВЕТОВЕН РЕКОРД: ");
	wcscat_s(txt, saved_score);

	result = 0;

	for (int i = 0; i < 75; ++i)
	{
		if (txt[i] != '\0')++result;
		else break;
	}

	if (bigText && hgltBrush)
	{
		Draw->BeginDraw();
		Draw->Clear(D2D1::ColorF(D2D1::ColorF::DarkViolet));
		Draw->DrawTextW(txt, result, bigText, D2D1::RectF(50.0f, 100.0f, scr_width, scr_height), hgltBrush);
		Draw->EndDraw();
	}
	if (sound)mciSendString(L"play .\\res\\snd\\showrec.wav", NULL, NULL, NULL);

	Sleep(4000);
}
void LevelUp()
{
	if (!level_skipped)
	{
		if (bigText && hgltBrush)
		{

			for (int i = 0; i < level * 20 + 240; ++i)
			{
				wchar_t txt[50]{ L"БОНУС: " };
				wchar_t add[5]{ L"\0" };

				int size = 0;

				wsprintf(add, L"%d", i);
				wcscat_s(txt, add);
				wcscat_s(txt, L" !");

				for (int j = 0; j < 50; ++j)
				{
					if (txt[j] != '\0')++size;
					else break;
				}

				Draw->BeginDraw();
				Draw->DrawBitmap(bmpPause[Pause->get_frame()], FULL_SCREEN);
				Draw->DrawTextW(txt, size, bigText, D2D1::RectF(scr_width / 2.0f - 200.0f, scr_height / 2.0f - 50.0f,
					scr_width, scr_height), hgltBrush);
				Draw->EndDraw();
				if (sound)mciSendString(L"play .\\res\\snd\\click.wav", NULL, NULL, NULL);
				Sleep(10);
			}
		}

		if (sound)mciSendString(L"play .\\res\\snd\\bonus.wav", NULL, NULL, NULL);
		
		score += level * 20 + 240;

		Sleep(2000);
	}

	level_skipped = false;
	boss_active = false;

	++level;

	secs = 240.0f + (float)(level * 20);

	nature_dir = dirs::down;
	need_field_up = false;
	need_field_down = false;

	if (!FieldsBag.empty())for (int i = 0; i < FieldsBag.size(); ++i)FreeMem(&FieldsBag[i]);
	FieldsBag.clear();
	for (float y = -700.0f; y < 2.0f * 700.0f; y += 700.0f)
		FieldsBag.push_back(air::FIELD::create(static_cast<fields>(Rand(0, 2)), 0, y));

	if (!bClouds.empty())for (int i = 0; i < bClouds.size(); ++i)FreeMem(&bClouds[i]);
	bClouds.clear();

	if (Hero)delete Hero;
	Hero = new air::HERO(Rand(20.0f, scr_width - 80.0f), Rand(scr_height / 2.0f, ground - 80.0f));

	Sun.left = Rand(50.0f, scr_width - 90.0f);
	Sun.right = Sun.left + 80.0f;
	Sun.top = Rand(sky + 5.0f, sky + 50.0f);
	Sun.bottom = Sun.top + 100.0f;

	D2D1_GRADIENT_STOP gSunStops[5]{};
	gSunStops[0].position = 0;
	gSunStops[0].color = D2D1::ColorF(D2D1::ColorF::Khaki);
	gSunStops[1].position = 0.25f;
	gSunStops[1].color = D2D1::ColorF(D2D1::ColorF::Yellow);
	gSunStops[2].position = 0.50f;
	gSunStops[2].color = D2D1::ColorF(D2D1::ColorF::Gold);
	gSunStops[3].position = 0.75f;
	gSunStops[3].color = D2D1::ColorF(D2D1::ColorF::DarkOrange);
	gSunStops[4].position = 1.0f;
	gSunStops[4].color = D2D1::ColorF(D2D1::ColorF::Black);

	ID2D1GradientStopCollection* gColl{ nullptr };

	HRESULT hr = Draw->CreateGradientStopCollection(gSunStops, 5, &gColl);
	if (hr != S_OK)
	{
		LogErr(L"Error creating main D2D1 Gradient Stop Collection for Sun Radial Gradient Brush !");
		ErrExit(eD2D);
	}
	if (gColl)
	{
		hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(Sun.left +
			(Sun.right - Sun.left) / 2.0f, Sun.top + (Sun.bottom - Sun.top) / 2.0f), D2D1::Point2F(0, 0),
			(Sun.right - Sun.left) / 2.0f, (Sun.bottom - Sun.top) / 2.0f), gColl, &SunBrush);
		if (hr != S_OK)
		{
			LogErr(L"Error creating main D2D1 Radial Gradient Brush for Sun !");
			ErrExit(eD2D);
		}

		if (!FreeMem(&gColl))
		{
			LogErr(L"Error releasin D2D1 Radial Gradientstop collection !");
			ErrExit(eD2D);
		}

	}


	if (!bEvils.empty())for (size_t i = 0; i < bEvils.size(); ++i)FreeMem(&bEvils[i]);
	bEvils.clear();

	bAssets.clear();

	if (!bEvilShots.empty())for (size_t i = 0; i < bEvilShots.size(); ++i)FreeMem(&bEvilShots[i]);
	bEvilShots.clear();

	if (!bHeroShots.empty())for (size_t i = 0; i < bHeroShots.size(); ++i)FreeMem(&bHeroShots[i]);
	bHeroShots.clear();

	if (!bExplosions.empty())for (size_t i = 0; i < bExplosions.size(); ++i)FreeMem(&bExplosions[i]);
	bExplosions.clear();

	Draw->BeginDraw();
	Draw->DrawBitmap(bmpLevel, FULL_SCREEN);
	Draw->EndDraw();

	if (sound)mciSendString(L"play .\\res\\snd\\levelup.wav", NULL, NULL, NULL);
	Sleep(4000);
}
void SaveGame()
{
	int result{ 0 };
	CheckFile(save_file, &result);

	if (result == FILE_EXIST)
	{
		if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
		if (MessageBox(bHwnd, L"Има друга записана игра, която ще презапишеш !\n\nПотвърди презапис !",
			L"Презапис !", MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION) == IDNO)return;
	}

	std::wofstream save{ save_file };

	save << hero_killed << std::endl;
	save << level_skipped << std::endl;
	save << boss_active << std::endl;

	save << level << std::endl;
	save << score << std::endl;
	save << secs << std::endl;

	for (int i = 0; i < 16; ++i)save << static_cast<int>(current_player[i]) << std::endl;
	save << name_set << std::endl;

	save << Hero->start.x << std::endl;
	save << Hero->start.y << std::endl;
	save << Hero->damage << std::endl;
	save << Hero->armor << std::endl;
	save << Hero->lifes << std::endl;

	save << bEvils.size() << std::endl;
	if (!bEvils.empty())
	{
		for (int i = 0; i < bEvils.size(); ++i)
		{
			save << static_cast<int>(bEvils[i]->type) << std::endl;
			save << bEvils[i]->start.x << std::endl;
			save << bEvils[i]->start.y << std::endl;
			save << bEvils[i]->damage << std::endl;
			save << bEvils[i]->armor << std::endl;
			save << bEvils[i]->lifes << std::endl;
		}
	}

	save << bAssets.size() << std::endl;
	if (!bAssets.empty())
	{
		for (int i = 0; i < bAssets.size(); ++i)
		{
			save << static_cast<int>(bAssets[i].type) << std::endl;
			save << bAssets[i].is_taken() << std::endl;
			save << bAssets[i].position.left << std::endl;
			save << bAssets[i].position.top << std::endl;
		}
	}

	save.close();

	if (sound)mciSendString(L"play .\\res\\snd\\save.wav", NULL, NULL, NULL);

	MessageBox(bHwnd, L"Играта е запазена !", L"Запис !", MB_OK | MB_APPLMODAL | MB_ICONINFORMATION);
}
void LoadGame()
{
	int result{ 0 };

	if (result == FILE_NOT_EXIST)
	{
		if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
		MessageBox(bHwnd, L"Все още няма записана игра !\n\nПостарай се повече !", L"Липсва файл !",
			MB_OK | MB_APPLMODAL | MB_ICONASTERISK);
		return;
	}
	else
	{
		if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
		if (MessageBox(bHwnd, L"Настоящата игра ще бъде загубена !\n\nПотвърди презапис !",
			L"Презапис !", MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION) == IDNO)return;
	}

	nature_dir = dirs::down;
	need_field_up = false;
	need_field_down = false;

	if (!FieldsBag.empty())for (int i = 0; i < FieldsBag.size(); ++i)FreeMem(&FieldsBag[i]);
	FieldsBag.clear();
	for (float y = -700.0f; y < 2.0f * 700.0f; y += 700.0f)
		FieldsBag.push_back(air::FIELD::create(static_cast<fields>(Rand(0, 2)), 0, y));

	if (!bClouds.empty())for (int i = 0; i < bClouds.size(); ++i)FreeMem(&bClouds[i]);
	bClouds.clear();

	if (Hero)delete Hero;
	Hero = new air::HERO(Rand(20.0f, scr_width - 80.0f), Rand(scr_height / 2.0f, ground - 80.0f));

	Sun.left = Rand(50.0f, scr_width - 90.0f);
	Sun.right = Sun.left + 80.0f;
	Sun.top = Rand(sky + 5.0f, sky + 50.0f);
	Sun.bottom = Sun.top + 100.0f;

	D2D1_GRADIENT_STOP gSunStops[5]{};
	gSunStops[0].position = 0;
	gSunStops[0].color = D2D1::ColorF(D2D1::ColorF::Khaki);
	gSunStops[1].position = 0.25f;
	gSunStops[1].color = D2D1::ColorF(D2D1::ColorF::Yellow);
	gSunStops[2].position = 0.50f;
	gSunStops[2].color = D2D1::ColorF(D2D1::ColorF::Gold);
	gSunStops[3].position = 0.75f;
	gSunStops[3].color = D2D1::ColorF(D2D1::ColorF::DarkOrange);
	gSunStops[4].position = 1.0f;
	gSunStops[4].color = D2D1::ColorF(D2D1::ColorF::Black);

	ID2D1GradientStopCollection* gColl{ nullptr };

	HRESULT hr = Draw->CreateGradientStopCollection(gSunStops, 5, &gColl);
	if (hr != S_OK)
	{
		LogErr(L"Error creating main D2D1 Gradient Stop Collection for Sun Radial Gradient Brush !");
		ErrExit(eD2D);
	}
	if (gColl)
	{
		hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(Sun.left +
			(Sun.right - Sun.left) / 2.0f, Sun.top + (Sun.bottom - Sun.top) / 2.0f), D2D1::Point2F(0, 0),
			(Sun.right - Sun.left) / 2.0f, (Sun.bottom - Sun.top) / 2.0f), gColl, &SunBrush);
		if (hr != S_OK)
		{
			LogErr(L"Error creating main D2D1 Radial Gradient Brush for Sun !");
			ErrExit(eD2D);
		}

		if (!FreeMem(&gColl))
		{
			LogErr(L"Error releasin D2D1 Radial Gradientstop collection !");
			ErrExit(eD2D);
		}

	}

	if (!bEvils.empty())for (size_t i = 0; i < bEvils.size(); ++i)FreeMem(&bEvils[i]);
	bEvils.clear();

	bAssets.clear();

	if (!bEvilShots.empty())for (size_t i = 0; i < bEvilShots.size(); ++i)FreeMem(&bEvilShots[i]);
	bEvilShots.clear();

	if (!bHeroShots.empty())for (size_t i = 0; i < bHeroShots.size(); ++i)FreeMem(&bHeroShots[i]);
	bHeroShots.clear();

	if (!bExplosions.empty())for (size_t i = 0; i < bExplosions.size(); ++i)FreeMem(&bExplosions[i]);
	bExplosions.clear();

	///////////////////////////////////////////////////////////

	std::wifstream save{ save_file };

	save >> hero_killed;
	if (hero_killed)GameOver();

	save >> level_skipped;
	save >> boss_active;

	save >> level;
	save >> score;
	save >> secs;

	for (int i = 0; i < 16; ++i)
	{
		int letter{ 0 };

		save >> letter;
		current_player[i] = static_cast<wchar_t>(letter);
	}
	save >> name_set;

	save >> Hero->start.x;
	save >> Hero->start.y;
	Hero->set_edges();
	save >> Hero->damage;
	save >> Hero->armor;
	save >> Hero->lifes;

	save >> result;
	if (result)
	{
		for (int i = 0; i < result; ++i)
		{
			int ttype{ 0 };
			float sx{ 0 };
			float sy{ 0 };
			int tdamage{ 0 };
			int tarmor{ 0 };
			int tlifes{ 0 };

			save >> ttype;
			save >> sx;
			save >> sy;
			save >> tdamage;
			save >> tarmor;
			save >> tlifes;

			bEvils.push_back(air::EVILS::create(static_cast<evils>(ttype), sx, sy));
			bEvils.back()->damage = tdamage;
			bEvils.back()->armor = tarmor;
			bEvils.back()->lifes = tlifes;
		}
	}

	save >> result;
	if (result)
	{
		for (int i = 0; i < result; ++i)
		{
			int ttype{ 0 };
			int ttaken{ 0 };
			float tleft{ 0 };
			float ttop{ 0 };
			
			save >> ttype;
			save >> ttaken;
			save >> tleft;
			save >> ttop;
			
			bAssets.push_back(air::FADING(static_cast<assets>(ttype), tleft, ttop));
			
			if (ttaken)bAssets.back().taken();
		}
	}

	save.close();

	if (sound)mciSendString(L"play .\\res\\snd\\save.wav", NULL, NULL, NULL);

	MessageBox(bHwnd, L"Играта е заредена !", L"Зареждане !", MB_OK | MB_APPLMODAL | MB_ICONINFORMATION);
}
void ShowHelp()
{
	int result{ 0 };

	CheckFile(help_file, &result);

	if (result == FILE_NOT_EXIST)
	{
		if (sound)mciSendString(L"play .\\res\\snd\\negative.wav", NULL, NULL, NULL);
		MessageBox(bHwnd, L"Липсва помощна информация за играта !\n\nСвържете се с разработчика !", L"Липсва файл !",
			MB_OK | MB_APPLMODAL | MB_ICONASTERISK);
		return;
	}

	decode::BAG<wchar_t>help_txt;
	decode::GetString(help_file, help_txt);

	if (midText && hgltBrush)
	{
		Draw->BeginDraw();
		Draw->Clear(D2D1::ColorF(D2D1::ColorF::Brown));
		if (statBrush && txtBrush && hgltBrush && inactBrush && b1BckgBrush && b2BckgBrush && b3BckgBrush && nrmText)
		{
			Draw->FillRectangle(D2D1::RectF(0, 0, scr_width, 50.0f), statBrush);
			Draw->FillRectangle(D2D1::RectF(0, ground, scr_width, scr_height), statBrush);

			Draw->FillRoundedRectangle(D2D1::RoundedRect(b1Rect, 20.0f, 15.0f), b1BckgBrush);
			Draw->FillRoundedRectangle(D2D1::RoundedRect(b2Rect, 20.0f, 15.0f), b2BckgBrush);
			Draw->FillRoundedRectangle(D2D1::RoundedRect(b3Rect, 20.0f, 15.0f), b3BckgBrush);

			if (name_set)Draw->DrawTextW(L"ИМЕ НА КАПИТАН", 15, nrmText, b1TxtRect, inactBrush);
			else
			{
				if (b1Hglt)Draw->DrawTextW(L"ИМЕ НА КАПИТАН", 15, nrmText, b1TxtRect, hgltBrush);
				else Draw->DrawTextW(L"ИМЕ НА КАПИТАН", 15, nrmText, b1TxtRect, txtBrush);
			}
			if (b2Hglt)Draw->DrawTextW(L"ЗВУЦИ ON / OFF", 15, nrmText, b2TxtRect, hgltBrush);
			else Draw->DrawTextW(L"ЗВУЦИ ON / OFF", 15, nrmText, b2TxtRect, txtBrush);
			if (b3Hglt)Draw->DrawTextW(L"ПОМОЩ ЗА ИГРАТА", 16, nrmText, b3TxtRect, hgltBrush);
			else Draw->DrawTextW(L"ПОМОЩ ЗА ИГРАТА", 16, nrmText, b3TxtRect, txtBrush);
		}
		Draw->DrawTextW(help_txt.get_main_ptr(),(UINT32)(help_txt.size() - 2), midText, D2D1::RectF(50.0f, 80.0f, scr_width, scr_height),
			hgltBrush);
		Draw->EndDraw();
	}

	if (sound)mciSendString(L"play .\\res\\snd\\showhelp.wav", NULL, NULL, NULL);
}

INT_PTR CALLBACK DlgProc(HWND hwnd, UINT ReceivedMsg, WPARAM wParam, LPARAM lParam)
{
	switch (ReceivedMsg)
	{
	case WM_INITDIALOG:
		SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)(mainIcon));
		return true;

	case WM_CLOSE:
		EndDialog(hwnd, IDCANCEL);
		break;

	case WM_COMMAND:
		switch(LOWORD(wParam))
		{
		case IDCANCEL:
			EndDialog(hwnd, IDCANCEL);
			break;

		case IDOK:
			if (GetDlgItemText(hwnd, IDC_NAME, current_player, 16) < 1)
			{
				if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);

				MessageBox(bHwnd, L"Ха, ха, ха ! Забрави си името !", L"Забраватор !", MB_OK | MB_APPLMODAL | MB_ICONEXCLAMATION);
				wcscpy_s(current_player, L"TARLYO");

				EndDialog(hwnd, IDCANCEL);
				break;
			}
			EndDialog(hwnd, IDOK);
			break;
		}
	}

	return (INT_PTR)(FALSE);
}
LRESULT CALLBACK WinProc(HWND hwnd, UINT ReceivedMsg, WPARAM wParam, LPARAM lParam)
{
	switch (ReceivedMsg)
	{
	case WM_CREATE:
		if (!bIns)ErrExit(eClass);
		else
		{
			SetTimer(hwnd, bTimer, 1000, NULL);

			bBar = CreateMenu();
			bMain = CreateMenu();
			bStore = CreateMenu();

			AppendMenu(bBar, MF_POPUP, (UINT_PTR)(bMain), L"Основно меню");
			AppendMenu(bBar, MF_POPUP, (UINT_PTR)(bStore), L"Меню за данни");

			AppendMenu(bMain, MF_STRING, mNew, L"Нова игра");
			AppendMenu(bMain, MF_STRING, mLvl, L"Следващо ниво");
			AppendMenu(bMain, MF_SEPARATOR, NULL, NULL);
			AppendMenu(bMain, MF_STRING, mExit, L"Изход");

			AppendMenu(bStore, MF_STRING, mSave, L"Запази игра");
			AppendMenu(bStore, MF_STRING, mLoad, L"Зареди игра");
			AppendMenu(bStore, MF_SEPARATOR, NULL, NULL);
			AppendMenu(bStore, MF_STRING, mHoF, L"Зала на славата");

			SetMenu(hwnd, bBar);

			InitGame();
		}
		break;

	case WM_CLOSE:
		if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
		pause = true;
		if (MessageBox(hwnd, L"Ако играта не е запазена, ще загубиш прогреса по нея !\n\nНаистина ли излизаш ?",
			L"Изход", MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION) == IDNO)
		{
			pause = false;
			break;
		}
		GameOver();
		break;

	case WM_SETCURSOR:
		GetCursorPos(&cur_pos);
		ScreenToClient(hwnd, &cur_pos);
		if (LOWORD(lParam) == HTCLIENT)
		{
			if (!in_client)
			{
				in_client = true;
				pause = false;
			}

			if (cur_pos.y * scale_y <= 50)
			{
				if (cur_pos.x * scale_x >= b1Rect.left && cur_pos.x * scale_x <= b1Rect.right)
				{
					if (!b1Hglt)
					{
						if (sound)mciSendString(L"play.res\\snd\\click.wav", NULL, NULL, NULL);
						b1Hglt = true;
						b2Hglt = false;
						b3Hglt = false;
					}
				}
				else if (cur_pos.x * scale_x >= b2Rect.left && cur_pos.x * scale_x <= b2Rect.right)
				{
					if (!b2Hglt)
					{
						if (sound)mciSendString(L"play.res\\snd\\click.wav", NULL, NULL, NULL);
						b1Hglt = false;
						b2Hglt = true;
						b3Hglt = false;
					}
				}
				else if (cur_pos.x * scale_x >= b3Rect.left && cur_pos.x * scale_x <= b3Rect.right)
				{
					if (!b3Hglt)
					{
						if (sound)mciSendString(L"play.res\\snd\\click.wav", NULL, NULL, NULL);
						b1Hglt = false;
						b2Hglt = false;
						b3Hglt = true;
					}
				}
				else if (b1Hglt || b2Hglt || b3Hglt)
				{
					if (sound)mciSendString(L"play.res\\snd\\click.wav", NULL, NULL, NULL);
					b1Hglt = false;
					b2Hglt = false;
					b3Hglt = false;
				}

				SetCursor(outCur);
				return true;
			}
			else if (b1Hglt || b2Hglt || b3Hglt)
			{
				if (sound)mciSendString(L"play.res\\snd\\click.wav", NULL, NULL, NULL);
				b1Hglt = false;
				b2Hglt = false;
				b3Hglt = false;
			}

			SetCursor(mainCur);

			return true;
		}
		else
		{
			if (in_client)
			{
				in_client = false;
				pause = true;
			}

			if (b1Hglt || b2Hglt || b3Hglt)
			{
				if (sound)mciSendString(L"play.res\\snd\\click.wav", NULL, NULL, NULL);
				b1Hglt = false;
				b2Hglt = false;
				b3Hglt = false;
			}

			SetCursor(LoadCursor(NULL, IDC_ARROW));

			return true;
		}
		break;

	case WM_TIMER:
		if (pause || boss_active)break;
		if (secs > 0)--secs;
		else
		{
			boss_active = true;

			if (Rand(0, 1) == 0)
				bEvils.push_back(air::EVILS::create(evils::boss1, Rand(0.0f, scr_width - 200.0f), -100.0f));
			else 
				bEvils.push_back(air::EVILS::create(evils::boss2, Rand(0.0f, scr_width - 200.0f), -100.0f));

			if (sound)mciSendString(L"play .\\res\\snd\\boss.wav", NULL, NULL, NULL);
		}
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case mNew:
			if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
			pause = true;
			if (MessageBox(hwnd, L"Ако играта не е запазена, ще загубиш прогреса по нея !\n\nНаистина ли рестартираш ?",
				L"Рестарт", MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION) == IDNO)
			{
				pause = false;
				break;
			}
			restarted = true;
			InitGame();
			break;

		case mLvl:
			if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
			pause = true;
			if (MessageBox(hwnd, L"Ако прескочиш нивото, ще загубиш прогреса по него !\n\nНаистина ли прескачаш ниво ?",
				L"Прескочи ниво", MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION) == IDNO)
			{
				pause = false;
				break;
			}
			level_skipped = true;
			LevelUp();
			break;

		case mExit:
			SendMessage(hwnd, WM_CLOSE, NULL, NULL);
			break;

		case mSave:
			pause = true;
			SaveGame();
			pause = false;
			break;

		case mLoad:
			pause = true;
			LoadGame();
			pause = false;
			break;

		case mHoF:
			HallofFame();
			break;
		}
		break;

	case WM_KEYDOWN:
		if (Hero)
		{
			switch (wParam)
			{
			case VK_LEFT:
				Hero->set_angle(dirs::left);
				break;

			case VK_RIGHT:
				Hero->set_angle(dirs::right);
				break;

			case VK_UP:
				if (Hero->get_angle() < 90.0f || Hero->get_angle() > 270.0f)Hero->set_path(Hero->get_move_ex(), sky);
				else if (Hero->get_angle() == 90.0f || Hero->get_angle() == 270.0f)
					Hero->set_path(Hero->get_move_ex(), Hero->start.y);
				else Hero->set_path(Hero->get_move_ex(), ground);
				Hero->move((float)(level));
				break;

			case VK_DOWN:
				if (Hero->get_angle() < 90.0f || Hero->get_angle() > 270.0f)Hero->set_path(Hero->get_move_ex(), ground);
				else if (Hero->get_angle() == 90.0f || Hero->get_angle() == 270.0f)
					Hero->set_path(Hero->get_move_ex(), Hero->start.y);
				else Hero->set_path(Hero->get_move_ex(), sky);
				Hero->move((float)(level));
				break;

			case VK_SHIFT:
				bHeroShots.push_back(air::SHOT::create(ammo::bomb, Hero->center.x, Hero->center.y, Hero->get_move_ex(),
					Hero->get_move_ey(), Hero->damage));
				if (sound)mciSendString(L"play .\\res\\snd\\bomb.wav", NULL, NULL, NULL);
				break;

			case VK_CONTROL:
				if (!bEvils.empty())
				{
					air::BAG<D2D1_RECT_F>bEvilRects(bEvils.size());
					for (size_t i = 0; i < bEvils.size(); ++i)bEvilRects.push_back(bEvils[i]->rect);

					Sort(bEvilRects, Hero->center);

					float shotX = bEvilRects[0].left + (bEvilRects[0].right - bEvilRects[0].left) / 2.0f;
					float shotY = bEvilRects[0].top + (bEvilRects[0].bottom - bEvilRects[0].top) / 2.0f;

					bHeroShots.push_back(air::SHOT::create(ammo::bullet, Hero->center.x, Hero->center.y, shotX,
						shotY, Hero->damage));
					if (sound)mciSendString(L"play .\\res\\snd\\shot.wav", NULL, NULL, NULL);
				}
				else
				{
					bHeroShots.push_back(air::SHOT::create(ammo::bullet, Hero->center.x, Hero->center.y, Hero->get_move_ex(),
						Hero->get_move_ey(), Hero->damage));
					if (sound)mciSendString(L"play .\\res\\snd\\shot.wav", NULL, NULL, NULL);
				}
				break;
			}
		}
		break;

	case WM_LBUTTONDOWN:
		if (HIWORD(lParam) * scale_y > 50)
		{
			if (!pause)
			{
				pause = true;
				break;
			}
			else
			{
				pause = false;
				break;
			}
		}
		else
		{
			if (LOWORD(lParam) * scale_x >= b1Rect.left && LOWORD(lParam) * scale_x <= b1Rect.right)
			{
				if (name_set)
				{
					if (sound)mciSendString(L"play .\\res\\snd\\negative.wav", NULL, NULL, NULL);
					break;
				}
				if (sound)mciSendString(L"play .\\res\\snd\\select.wav", NULL, NULL, NULL);
				if (DialogBox(bIns, MAKEINTRESOURCE(IDD_PLAYER), hwnd, &DlgProc) == IDOK)name_set = true;
				if (sound)
				{
					std::wofstream config{ config_file };
					config << 1 << std::endl;
					for (int i = 0; i < 16; ++i)config << static_cast<int>(current_player[i]) << std::endl;
					config.close();
				}
				else
				{
					std::wofstream config{ config_file };
					config << 0 << std::endl;
					for (int i = 0; i < 16; ++i)config << static_cast<int>(current_player[i]) << std::endl;
					config.close();
				}
				break;
			}
			else if (LOWORD(lParam) * scale_x >= b2Rect.left && LOWORD(lParam) * scale_x <= b2Rect.right)
			{
				mciSendString(L"play .\\res\\snd\\select.wav", NULL, NULL, NULL);

				if (sound)
				{
					sound = false;
					PlaySound(NULL, NULL, NULL);

					std::wofstream config{ config_file };
					config << 0 << std::endl;
					for (int i = 0; i < 16; ++i)config << static_cast<int>(current_player[i]) << std::endl;
					config.close();
					break;
				}
				else
				{
					sound = true;
					PlaySound(snd_file, NULL, SND_ASYNC | SND_LOOP);
					
					std::wofstream config{ config_file };
					config << 1 << std::endl;
					for (int i = 0; i < 16; ++i)config << static_cast<int>(current_player[i]) << std::endl;
					config.close();
					
					break;
				}
			}
			else if (LOWORD(lParam) * scale_x >= b3Rect.left && LOWORD(lParam) * scale_x <= b3Rect.right)
			{
				if (!show_help)
				{
					show_help = true;
					pause = true;
					ShowHelp();
					break;
				}
				else
				{
					show_help = false;
					pause = false;
					break;
				}
			}
		}
		break;

	default: return DefWindowProc(hwnd, ReceivedMsg, wParam, lParam);
	}

	return (LRESULT)(FALSE);
}

void CreateResources()
{
	int result{ 0 };
	CheckFile(Ltmp_file, &result);
	if (result == FILE_EXIST)ErrExit(eStarted);
	else
	{
		std::wofstream start{ Ltmp_file };
		start << L"Game started at: " << std::chrono::system_clock::now();
		start.close();
	}

	int winX{ GetSystemMetrics(SM_CXSCREEN) / 2 - (int)(scr_width / 2.0f) };
	int winY{ 10 };

	if (winX + (int)(scr_width) > GetSystemMetrics(SM_CXSCREEN) || winY + (int)(scr_height) > GetSystemMetrics(SM_CYSCREEN))
		ErrExit(eWindow);

	mainIcon = (HICON)(LoadImage(NULL, L".\\res\\main.ico", IMAGE_ICON, 128, 128, LR_LOADFROMFILE));
	if (!mainIcon)ErrExit(eIcon);

	mainCur = LoadCursorFromFile(L".\\res\\main.ani");
	outCur = LoadCursorFromFile(L".\\res\\out.ani");
	if (!mainCur || !outCur)ErrExit(eCursor);

	bWinClass.lpszClassName = bWinClassName;
	bWinClass.hInstance = bIns;
	bWinClass.lpfnWndProc = &WinProc;
	bWinClass.hbrBackground = CreateSolidBrush(RGB(100, 100, 100));
	bWinClass.hIcon = mainIcon;
	bWinClass.hCursor = mainCur;
	bWinClass.style = CS_DROPSHADOW;

	if (!RegisterClass(&bWinClass))ErrExit(eClass);

	bHwnd = CreateWindow(bWinClassName, L"ВЪЗДУШНИ АСОВЕ !", WS_CAPTION | WS_SYSMENU, winX, winY, (int)(scr_width),
		(int)(scr_height), NULL, NULL, bIns, NULL);
	if (!bHwnd)ErrExit(eWindow);
	else
	{
		ShowWindow(bHwnd, SW_SHOWDEFAULT);

		HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &iFactory);
		if (hr != S_OK)
		{
			LogErr(L"Error creating main D2D1 Factory !");
			ErrExit(eD2D);
		}

		if (iFactory)
		{
			hr = iFactory->CreateHwndRenderTarget(D2D1::RenderTargetProperties(), D2D1::HwndRenderTargetProperties(bHwnd,
				D2D1::SizeU((UINT32)(scr_width), (UINT32)(scr_height))), &Draw);
			if (hr != S_OK)
			{
				LogErr(L"Error creating main D2D1 HwndRenderTarget !");
				ErrExit(eD2D);
			}
		}

		if (Draw)
		{
			RECT dpiRect{};
			D2D1_SIZE_F dipRect{ Draw->GetSize() };

			GetClientRect(bHwnd, &dpiRect);

			scale_x = (dpiRect.right - dpiRect.left) / dipRect.width;
			scale_y = (dpiRect.bottom - dpiRect.top) / dipRect.height;

			hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::DarkSlateGray), &statBrush);
			hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Navy), &txtBrush);
			hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Gold), &hgltBrush);
			hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Maroon), &inactBrush);
			hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Black), &blackBrush);
			hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::LimeGreen), &lifeBrush);

			if (hr != S_OK)
			{
				LogErr(L"Error creating main D2D1 Solid Color Brushes !");
				ErrExit(eD2D);
			}

			D2D1_GRADIENT_STOP gStops[2]{};
			ID2D1GradientStopCollection* gColl{ nullptr };

			gStops[0].position = 0;
			gStops[0].color = D2D1::ColorF(D2D1::ColorF::MediumPurple);
			gStops[1].position = 1.0f;
			gStops[1].color = D2D1::ColorF(D2D1::ColorF::DarkSlateBlue);

			hr = Draw->CreateGradientStopCollection(gStops, 2, &gColl);
			if (hr != S_OK)
			{
				LogErr(L"Error creating main D2D1 Gradient Stop Collection for Radial Gradient Brushes !");
				ErrExit(eD2D);
			}
			if (gColl)
			{
				hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(b1Rect.left +
					(b1Rect.right - b1Rect.left) / 2.0f, 25.0f), D2D1::Point2F(0, 0), (b1Rect.right - b1Rect.left) / 2.0f, 25.0f),
					gColl, &b1BckgBrush);
				hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(b2Rect.left +
					(b2Rect.right - b2Rect.left) / 2.0f, 25.0f), D2D1::Point2F(0, 0), (b2Rect.right - b2Rect.left) / 2.0f, 25.0f),
					gColl, &b2BckgBrush);
				hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(b3Rect.left +
					(b3Rect.right - b3Rect.left) / 2.0f, 25.0f), D2D1::Point2F(0, 0), (b3Rect.right - b3Rect.left) / 2.0f, 25.0f),
					gColl, &b3BckgBrush);
				if (hr != S_OK)
				{
					LogErr(L"Error creating main D2D1 Radial Gradient Brushes for buttons background !");
					ErrExit(eD2D);
				}

				if (!FreeMem(&gColl))
				{
					LogErr(L"Error releasin D2D1 Radial Gradientstop collection !");
					ErrExit(eD2D);
				}
			}

			D2D1_GRADIENT_STOP gSunStops[5]{};
			gSunStops[0].position = 0;
			gSunStops[0].color = D2D1::ColorF(D2D1::ColorF::Khaki);
			gSunStops[1].position = 0.25f;
			gSunStops[1].color = D2D1::ColorF(D2D1::ColorF::Yellow);
			gSunStops[2].position = 0.50f;
			gSunStops[2].color = D2D1::ColorF(D2D1::ColorF::Gold);
			gSunStops[3].position = 0.75f;
			gSunStops[3].color = D2D1::ColorF(D2D1::ColorF::DarkOrange);
			gSunStops[4].position = 1.0f;
			gSunStops[4].color = D2D1::ColorF(D2D1::ColorF::Black);

			hr = Draw->CreateGradientStopCollection(gSunStops, 5, &gColl);
			if (hr != S_OK)
			{
				LogErr(L"Error creating main D2D1 Gradient Stop Collection for Sun Radial Gradient Brush !");
				ErrExit(eD2D);
			}
			if (gColl)
			{
				hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(Sun.left +
					(Sun.right - Sun.left) / 2.0f, Sun.top + (Sun.bottom - Sun.top) / 2.0f), D2D1::Point2F(0, 0),
					(Sun.right - Sun.left) / 2.0f, (Sun.bottom - Sun.top) / 2.0f), gColl, &SunBrush);
				if (hr != S_OK)
				{
					LogErr(L"Error creating main D2D1 Radial Gradient Brush for Sun !");
					ErrExit(eD2D);
				}

				if (!FreeMem(&gColl))
				{
					LogErr(L"Error releasin D2D1 Radial Gradientstop collection !");
					ErrExit(eD2D);
				}

			}
		
			bmpBomb = Load(L".\\res\\img\\bomb.png", Draw);
			if (!bmpBomb)
			{
				LogErr(L"Error loading bmpBomb !");
				ErrExit(eD2D);
			}
			bmpBullet = Load(L".\\res\\img\\Bullet.png", Draw);
			if (!bmpBullet)
			{
				LogErr(L"Error loading bmpBullet !");
				ErrExit(eD2D);
			}
		
			bmpSmallCloud = Load(L".\\res\\img\\field\\sm_Cloud.png", Draw);
			if (!bmpSmallCloud)
			{
				LogErr(L"Error loading bmpSmallCloud !");
				ErrExit(eD2D);
			}
			bmpMidCloud = Load(L".\\res\\img\\field\\mid_Cloud.png", Draw);
			if (!bmpMidCloud)
			{
				LogErr(L"Error loading bmpMidCloud !");
				ErrExit(eD2D);
			}
			bmpBigCloud = Load(L".\\res\\img\\field\\big_Cloud.png", Draw);
			if (!bmpBigCloud)
			{
				LogErr(L"Error loading bmpBigCloud !");
				ErrExit(eD2D);
			}
		
			bmpArmor = Load(L".\\res\\img\\assets\\armor.png", Draw);
			if (!bmpArmor)
			{
				LogErr(L"Error loading bmpArmor !");
				ErrExit(eD2D);
			}
			bmpLifes = Load(L".\\res\\img\\assets\\repair.png", Draw);
			if (!bmpLifes)
			{
				LogErr(L"Error loading bmpLifes !");
				ErrExit(eD2D);
			}
			bmpGun = Load(L".\\res\\img\\assets\\gun.png", Draw);
			if (!bmpGun)
			{
				LogErr(L"Error loading bmpGun !");
				ErrExit(eD2D);
			}
			bmpPoints = Load(L".\\res\\img\\assets\\points.png", Draw);
			if (!bmpPoints)
			{
				LogErr(L"Error loading bmpPoints !");
				ErrExit(eD2D);
			}
		
			bmpLogo = Load(L".\\res\\img\\logos\\logo.png", Draw);
			if (!bmpLogo)
			{
				LogErr(L"Error loading bmpLogo !");
				ErrExit(eD2D);
			}
			bmpLevel = Load(L".\\res\\img\\logos\\level.png", Draw);
			if (!bmpLevel)
			{
				LogErr(L"Error loading bmpLevel !");
				ErrExit(eD2D);
			}
			bmpLoose = Load(L".\\res\\img\\logos\\loose.png", Draw);
			if (!bmpLoose)
			{
				LogErr(L"Error loading bmpLoose !");
				ErrExit(eD2D);
			}
			bmpWin = Load(L".\\res\\img\\logos\\win.png", Draw);
			if (!bmpWin)
			{
				LogErr(L"Error loading bmpWin !");
				ErrExit(eD2D);
			}
			bmpRecord = Load(L".\\res\\img\\logos\\record.png", Draw);
			if (!bmpRecord)
			{
				LogErr(L"Error loading bmpRecord !");
				ErrExit(eD2D);
			}

			for (int i = 0; i < 24; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\explosion\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpExplosion[i] = Load(name, Draw);
				if (!bmpExplosion[i])
				{
					LogErr(L"Error loading bmpExplosion set !");
					ErrExit(eD2D);
				}
			}

			for (int i = 0; i < 6; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\evils\\amphibia\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpAmphibia[i] = Load(name, Draw);
				if (!bmpAmphibia[i])
				{
					LogErr(L"Error loading bmpAmphibia set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 6; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\evils\\bomber\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpBomber[i] = Load(name, Draw);
				if (!bmpBomber[i])
				{
					LogErr(L"Error loading bmpBomber set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 4; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\evils\\boss1\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpBoss1[i] = Load(name, Draw);
				if (!bmpBoss1[i])
				{
					LogErr(L"Error loading bmpBoss1 set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 2; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\evils\\boss2\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpBoss2[i] = Load(name, Draw);
				if (!bmpBoss2[i])
				{
					LogErr(L"Error loading bmpBoss2 set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 61; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\evils\\fighter\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpFighter[i] = Load(name, Draw);
				if (!bmpFighter[i])
				{
					LogErr(L"Error loading bmpFighter set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 10; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\evils\\small_fighter\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpSmallFighter[i] = Load(name, Draw);
				if (!bmpSmallFighter[i])
				{
					LogErr(L"Error loading bmpSmallFighter set !");
					ErrExit(eD2D);
				}
			}

			for (int i = 0; i < 72; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\field\\intro\\0" };
				wchar_t add[5]{ L"\0" };

				if (i < 10)wcscat_s(name, L"0");

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpIntro[i] = Load(name, Draw);
				if (!bmpIntro[i])
				{
					LogErr(L"Error loading bmpIntro set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 120; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\field\\river\\0" };
				wchar_t add[5]{ L"\0" };

				if (i < 10)wcscat_s(name, L"00");
				else if (i < 100)wcscat_s(name, L"0");

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpRiver[i] = Load(name, Draw);
				if (!bmpRiver[i])
				{
					LogErr(L"Error loading bmpRiver set !");
					ErrExit(eD2D);
				}
			}

			for (int i = 0; i < 17; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\field\\pause\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpPause[i] = Load(name, Draw);
				if (!bmpPause[i])
				{
					LogErr(L"Error loading bmpPause set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 4; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\field\\bridge\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpBridge[i] = Load(name, Draw);
				if (!bmpBridge[i])
				{
					LogErr(L"Error loading bmpBridge set !");
					ErrExit(eD2D);
				}
			}
			for (int i = 0; i < 10; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\field\\isle\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpIsle[i] = Load(name, Draw);
				if (!bmpIsle[i])
				{
					LogErr(L"Error loading bmpIsle set !");
					ErrExit(eD2D);
				}
			}

			for (int i = 0; i < 6; ++i)
			{
				wchar_t name[100]{ L".\\res\\img\\hero\\" };
				wchar_t add[5]{ L"\0" };

				wsprintf(add, L"%d", i);

				wcscat_s(name, add);
				wcscat_s(name, L".png");

				bmpHero[i] = Load(name, Draw);
				if (!bmpHero[i])
				{
					LogErr(L"Error loading bmpHero set !");
					ErrExit(eD2D);
				}
			}

		}

		hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), 
			reinterpret_cast<IUnknown**>(&iWriteFactory));
		if (hr != S_OK)
		{
			LogErr(L"Error creating main D2D1 WriteFactory !");
			ErrExit(eD2D);
		}

		if (iWriteFactory)
		{
			hr = iWriteFactory->CreateTextFormat(L"GNABRI", NULL, DWRITE_FONT_WEIGHT_EXTRA_BOLD, DWRITE_FONT_STYLE_OBLIQUE,
				DWRITE_FONT_STRETCH_NORMAL, 18.0f, L"", &nrmText);
			hr = iWriteFactory->CreateTextFormat(L"GNABRI", NULL, DWRITE_FONT_WEIGHT_EXTRA_BOLD, DWRITE_FONT_STYLE_OBLIQUE,
				DWRITE_FONT_STRETCH_NORMAL, 32.0f, L"", &midText);
			hr = iWriteFactory->CreateTextFormat(L"GNABRI", NULL, DWRITE_FONT_WEIGHT_EXTRA_BOLD, DWRITE_FONT_STYLE_OBLIQUE,
				DWRITE_FONT_STRETCH_NORMAL, 72.0f, L"", &bigText);
			if (hr != S_OK)
			{
				LogErr(L"Error creating main D2D1 WriteFactory text formats !");
				ErrExit(eD2D);
			}
		}

		int check_config{ 0 };
		CheckFile(config_file, &check_config);
		if (check_config == FILE_EXIST)
		{
			std::wifstream config{ config_file };
			config >> check_config;
			config.close();
			if (check_config == 0)sound = false;
		}

		if (sound)PlaySound(L".\\res\\snd\\intro.wav", NULL, SND_ASYNC);

		for (int i = 0; i < 280; ++i)
		{
			Draw->BeginDraw();
			Draw->DrawBitmap(bmpIntro[Intro->get_frame()], FULL_SCREEN);
			Draw->DrawBitmap(bmpLogo, FULL_SCREEN);
			Draw->EndDraw();
		}

		if (sound)PlaySound(L".\\res\\snd\\boom.wav", NULL, SND_SYNC);
		else Sleep(2000);
	}
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int 
	nCmdShow)
{
	bIns = hInstance;

	CreateResources();

	int check_config = 0;
	CheckFile(config_file, &check_config);
	if (check_config == FILE_EXIST)
	{
		std::wifstream config{ config_file };

		config >> check_config;

		for (int i = 0; i < 16; ++i)
		{
			int letter{ 0 };
			config >> letter;
			current_player[i] = static_cast<wchar_t>(letter);
		}

		config.close();
	}

	if(sound)PlaySound(snd_file, NULL, SND_ASYNC || SND_LOOP);

	while (bMsg.message != WM_QUIT)
	{
		if ((bRet = PeekMessage(&bMsg, NULL, NULL, NULL, PM_REMOVE)) != 0)
		{
			if (bRet == -1)ErrExit(eMsg);

			TranslateMessage(&bMsg);
			DispatchMessage(&bMsg);
		}

		if (pause)
		{
			if (show_help)continue;

			Draw->BeginDraw();
			Draw->DrawBitmap(bmpPause[Pause->get_frame()], Pause->rect);
			if (bigText && hgltBrush)Draw->DrawTextW(L"ПАУЗА", 6, bigText, D2D1::RectF(scr_width / 2.0f - 100.0f,
				scr_height / 2.0f - 50.0f, scr_width, scr_height), hgltBrush);
			Draw->EndDraw();
			continue;
		}

	///////////////////////////////////////////////////////////////////////

		if (!FieldsBag.empty())
		{
			for (air::BAG<air::FIELD*>::iterator field = FieldsBag.begin(); field < FieldsBag.end(); ++field)
			{
				if (!(*field)->move(nature_dir, (float)(level)))
				{
					(*field)->Release();
					FieldsBag.erase(field);

					switch (nature_dir)
					{
					case dirs::down:
						need_field_up = true;
						break;

					case dirs::up:
						need_field_down = true;
						break;
					}

					break;
				}
			}
		}
		if (need_field_down)
		{
			need_field_down = false;
			FieldsBag.push_back(air::FIELD::create(static_cast<fields>(Rand(0, 2)), 0, FieldsBag.back()->end.y));
		}
		if (need_field_up)
		{
			need_field_up = false;
			FieldsBag.push_front(air::FIELD::create(static_cast<fields>(Rand(0, 2)), 0, FieldsBag.front()->start.y - 700.0f));
		}

		if (bClouds.size() < 5 && Rand(0, 222) == 66)
		{
			switch (Rand(0, 2))
			{
			case 0:
				bClouds.push_back(air::FIELD::create(static_cast<fields>(3, 5), Rand(0.0f, scr_width - 200.0f), -100.0f));
				bClouds.back()->dir = dirs::down;
				break;

			case 1:
				bClouds.push_back(air::FIELD::create(static_cast<fields>(3, 5), Rand(-100.0f, 0.0f), Rand(sky, ground)));
				bClouds.back()->dir = dirs::right;
				break;

			case 2:
				bClouds.push_back(air::FIELD::create(static_cast<fields>(3, 5), Rand(scr_width, scr_width + 100.0f), 
					Rand(sky, ground)));
				bClouds.back()->dir = dirs::left;
				break;
			}
		}
		if (!bClouds.empty())
		{
			for (air::BAG<air::FIELD*>::iterator cloud = bClouds.begin(); cloud < bClouds.end(); ++cloud)
			{
				if (!(*cloud)->move((*cloud)->dir, (float)(level)))
				{
					(*cloud)->Release();
					bClouds.erase(cloud);
					break;
				}
			}
		}

		if (!boss_active && bEvils.size() < 5 + level && Rand(0, 300) == 66)
		{
			float sx{ Rand(-100.0f,scr_width + 100.0f) };
			float sy{ -50.0f };

			switch (Rand(0, 2))
			{
			case 0:
				bEvils.push_back(air::EVILS::create(static_cast<evils>(Rand(0, 3)), sx, sy));
				break;

			case 1:
				sx = Rand(-100.0f, 0.0f);
				sy = Rand(0.0f, scr_height / 2.0f);
				bEvils.push_back(air::EVILS::create(static_cast<evils>(Rand(0, 3)), sx, sy));
				break;

			case 2:
				sx = Rand(scr_width, scr_width + 100.0f);
				sy = Rand(0.0f, scr_height / 2.0f);
				bEvils.push_back(air::EVILS::create(static_cast<evils>(Rand(0, 3)), sx, sy));
				break;
			}
		}

		if (!bEvils.empty() && Hero)
		{
			air::BAG<D2D1_RECT_F>tempAssets(bAssets.size());

			if (!bAssets.empty())
				for (int i = 0; i < bAssets.size(); ++i)tempAssets[i] = bAssets[i].position;

			for (size_t i = 0; i < bEvils.size(); ++i)
			{
				air::EvilNextMove(bEvils[i], tempAssets, Hero->center);
				int attack_rate{ 0 };

				switch (bEvils[i]->state)
				{
				case states::patrol:
					bEvils[i]->move((float)(level));
					break;

				case states::move:
					bEvils[i]->move((float)(level));
					break;

				case states::attack:
					attack_rate = bEvils[i]->attack();
					if (attack_rate)
						bEvilShots.push_back(air::SHOT::create(ammo::bullet, bEvils[i]->start.x, bEvils[i]->start.y,
							Hero->center.x, Hero->center.y, attack_rate));
					break;
				}
			}
		}

		if (!bHeroShots.empty())
		{
			for (air::BAG<air::SHOT*>::iterator shot = bHeroShots.begin(); shot < bHeroShots.end(); ++shot)
			{
				if (!(*shot)->move((float)(level)))
				{
					if ((*shot)->get_type() == ammo::bomb)bExplosions.push_back(air::EXPLOSION::create((*shot)->start.x,
						(*shot)->start.y, true));
					if (sound)mciSendString(L"play .\\res\\snd\\bomb.wav", NULL, NULL, NULL);
					(*shot)->Release();
					bHeroShots.erase(shot);
					break;
				}
			}
		}

		if (!bEvilShots.empty())
		{
			for (air::BAG<air::SHOT*>::iterator shot = bEvilShots.begin(); shot < bEvilShots.end(); ++shot)
			{
				if (!(*shot)->move((float)(level)))
				{
					(*shot)->Release();
					bEvilShots.erase(shot);
					break;
				}
			}
		}

		if (!bEvils.empty() && !bHeroShots.empty())
		{
			bool killed = false;

			for (air::BAG<air::EVILS*>::iterator evil = bEvils.begin(); evil < bEvils.end(); ++evil)
			{
				for (air::BAG<air::SHOT*>::iterator shot = bHeroShots.begin(); shot < bHeroShots.end(); ++shot)
				{
					if (air::Intersect((*evil)->rect, (*shot)->rect))
					{
						(*evil)->lifes -= ((*shot)->damage - (*evil)->armor);
						
						if ((*evil)->lifes > 0)
						{
							if (sound)mciSendString(L"play .\\res\\snd\\hit.wav", NULL, NULL, NULL);
							bExplosions.push_back(air::EXPLOSION::create((*shot)->center.x, (*shot)->center.y, true));
							(*shot)->Release();
							bHeroShots.erase(shot);
							break;
						}
						else
						{
							if (sound)mciSendString(L"play .\\res\\snd\\boom.wav", NULL, NULL, NULL);
							bExplosions.push_back(air::EXPLOSION::create((*evil)->start.x, (*evil)->start.y, false));
							
							if (Rand(0, 4) == 2)
								bAssets.push_back(air::FADING(static_cast<assets>(Rand(0, 3)), 
									(*evil)->center.x, (*evil)->center.y));

							score += 10 * level;

							(*evil)->Release();
							bEvils.erase(evil);
							killed = true;

							(*shot)->Release();
							bHeroShots.erase(shot);
							break;
						}
					}
				}

				if (killed)break;
			}
		}

		if (!bEvilShots.empty() && Hero)
		{
			for (air::BAG<air::SHOT*>::iterator shot = bEvilShots.begin(); shot < bEvilShots.end(); ++shot)
			{
				if (air::Intersect((*shot)->rect, Hero->rect))
				{
					if (sound)mciSendString(L"play .\\res\\snd\\hit.wav", NULL, NULL, NULL);
					Hero->lifes -= (*shot)->damage - Hero->armor;
					
					if (Hero->lifes > 0)
					{
						bExplosions.push_back(air::EXPLOSION::create((*shot)->center.x, (*shot)->center.y, true));
						(*shot)->Release();
						bEvilShots.erase(shot);
						break;
					}
					else
					{
						bExplosions.push_back(air::EXPLOSION::create(Hero->center.x, Hero->center.y, false));
						hero_killed = true;
						(*shot)->Release();
						bEvilShots.erase(shot);
						delete Hero;
						Hero = nullptr;
						break;
					}
				}
			}
		}

		if (!bAssets.empty() && Hero)
		{
			for (air::BAG<air::FADING>::iterator asset = bAssets.begin(); asset < bAssets.end(); ++asset)
			{
				if (asset->is_taken())continue;
				else if (air::Intersect(Hero->rect, asset->position))
				{
					asset->taken();

					switch (asset->type)
					{
					case assets::armor:
						++Hero->armor;
						if (sound)mciSendString(L"play .\\res\\snd\\armor.wav", NULL, NULL, NULL);
						break;

					case assets::gun:
						++Hero->damage;
						if (sound)mciSendString(L"play .\\res\\snd\\upgrade.wav", NULL, NULL, NULL);
						break;

					case assets::points:
						score += 20 + level;
						if (sound)mciSendString(L"play .\\res\\snd\\points.wav", NULL, NULL, NULL);
						break;

					case assets::repair:
						if (Hero->lifes + 50 <= 100)Hero->lifes += 50;
						else Hero->lifes = 100;
						if (sound)mciSendString(L"play .\\res\\snd\\lifes.wav", NULL, NULL, NULL);
						break;
					}
				}
			}
		}

		if (!bAssets.empty() && !bEvils.empty())
		{
			for (air::BAG<air::EVILS*>::iterator evil = bEvils.begin(); evil < bEvils.end(); ++evil)
			{
				for (air::BAG<air::FADING>::iterator asset = bAssets.begin(); asset < bAssets.end(); ++asset)
				{
					if (asset->is_taken())continue;
					else if (air::Intersect((*evil)->rect, asset->position))
					{
						switch (asset->type)
						{
						case assets::armor:
							++(*evil)->armor;
							break;

						case assets::gun:
							++(*evil)->damage;
							break;

						case assets::repair:
							if ((*evil)->lifes + 20 <= (*evil)->max_lifes)(*evil)->lifes += 20;
							else (*evil)->lifes = (*evil)->max_lifes;
						}

						asset->taken();
						break;
					}
				}
			}
		
		}
		
		
		// DRAW THINGS ******************************************************

		Draw->BeginDraw();

		if (!FieldsBag.empty())
		{
			for (size_t i = 0; i < FieldsBag.size(); ++i)
			{
				switch (FieldsBag[i]->get_type())
				{
				case fields::bridge:
					Draw->DrawBitmap(bmpBridge[FieldsBag[i]->get_frame()], FieldsBag[i]->rect);
					break;

				case fields::isle:
					Draw->DrawBitmap(bmpIsle[FieldsBag[i]->get_frame()], FieldsBag[i]->rect);
					break;

				case fields::river:
					Draw->DrawBitmap(bmpRiver[FieldsBag[i]->get_frame()], FieldsBag[i]->rect);
					break;
				}
			}
		}

		if (SunBrush)Draw->FillEllipse(D2D1::Ellipse(D2D1_POINT_2F(Sun.left + (Sun.right - Sun.left) / 2.0f,
			Sun.top + (Sun.bottom - Sun.top) / 2.0f), (Sun.right - Sun.left) / 2.0f, (Sun.bottom - Sun.top) / 2.0f), SunBrush);

		if (!bEvils.empty())
		{
			for (air::BAG<air::EVILS*>::iterator evil = bEvils.begin(); evil < bEvils.end(); ++evil)
			{
				int aframe{ (*evil)->get_frame() };
				float an_angle{ (*evil)->get_fly_angle() };
				
				if (an_angle != 0 && (*evil)->type != evils::amphibia)
					Draw->SetTransform(D2D1::Matrix3x2F::Rotation(an_angle, (*evil)->center));

				switch ((*evil)->type)
				{
				case evils::amphibia:
					Draw->DrawBitmap(bmpAmphibia[aframe], Resizer(bmpAmphibia[aframe], (*evil)->start.x, (*evil)->start.y));
					break;

				case evils::bomber:
					Draw->DrawBitmap(bmpBomber[aframe], Resizer(bmpBomber[aframe], (*evil)->start.x, (*evil)->start.y));
					break;

				case evils::boss1:
					Draw->DrawBitmap(bmpBoss1[aframe], Resizer(bmpBoss1[aframe], (*evil)->start.x, (*evil)->start.y));
					break;

				case evils::boss2:
					Draw->DrawBitmap(bmpBoss2[aframe], Resizer(bmpBoss2[aframe], (*evil)->start.x, (*evil)->start.y));
					break;

				case evils::fighter:
					Draw->DrawBitmap(bmpFighter[aframe], Resizer(bmpFighter[aframe], (*evil)->start.x, (*evil)->start.y));
					break;

				case evils::small_fighter:
					Draw->DrawBitmap(bmpSmallFighter[aframe], Resizer(bmpSmallFighter[aframe], (*evil)->start.x, 
						(*evil)->start.y));
					break;
				}

				if ((*evil)->type != evils::boss1 && (*evil)->type != evils::boss2)
				{
					Draw->DrawLine(D2D1_POINT_2F((*evil)->start.x, (*evil)->start.y - 5.0f),
						D2D1_POINT_2F((*evil)->start.x + (float)((*evil)->max_lifes) / 1.5f, (*evil)->start.y - 5.0f),
						blackBrush, 5.5f);

					Draw->DrawLine(D2D1_POINT_2F((*evil)->start.x, (*evil)->start.y - 5.0f),
						D2D1_POINT_2F((*evil)->start.x + (float)((*evil)->lifes) / 1.5f, (*evil)->start.y - 5.0f), lifeBrush, 4.0f);
				}
				else
				{
					Draw->DrawLine(D2D1_POINT_2F((*evil)->start.x, (*evil)->start.y - 5.0f),
						D2D1_POINT_2F((*evil)->start.x + (float)((*evil)->max_lifes) / 10.0f, (*evil)->start.y - 5.0f),
						blackBrush, 5.5f);

					Draw->DrawLine(D2D1_POINT_2F((*evil)->start.x, (*evil)->start.y - 5.0f),
						D2D1_POINT_2F((*evil)->start.x + (float)((*evil)->lifes) / 10.0f, (*evil)->start.y - 5.0f), lifeBrush, 4.0f);
				}
				if (an_angle != 0 && (*evil)->type != evils::amphibia)
					Draw->SetTransform(D2D1::Matrix3x2F::Rotation(0, (*evil)->center));
			}
		}

		if (Hero)
		{
			if (Hero->get_angle() != 0)
				Draw->SetTransform(D2D1::Matrix3x2F::Rotation(Hero->get_angle(), Hero->center));

			Draw->DrawBitmap(bmpHero[Hero->get_frame()], Resizer(bmpHero[Hero->get_frame()],
				Hero->start.x, Hero->start.y));

			if (Hero->lifes > 0)
				Draw->DrawLine(D2D1_POINT_2F(Hero->start.x + 15.0f, Hero->end.y - 5.0f),
					D2D1_POINT_2F(Hero->start.x + 100.0f / 1.5f, Hero->end.y - 5.0f), blackBrush, 5.5f);

			if (Hero->lifes > 0)
				Draw->DrawLine(D2D1_POINT_2F(Hero->start.x + 15.0f, Hero->end.y - 5.0f),
					D2D1_POINT_2F(Hero->start.x + (float)(Hero->lifes) / 1.5f, Hero->end.y - 5.0f), lifeBrush, 4.0f);

			if (nrmText && txtBrush)
			{
				int size{ 0 };
				for (int i = 0; i < 16; ++i)
				{
					if (current_player[i] != L'\0')++size;
					else break;
				}
				Draw->DrawTextW(current_player, size, nrmText, D2D1::RectF(Hero->start.x, Hero->end.y + 2.0f,
					Hero->end.x + 30.0f, Hero->end.y + 2.0f), txtBrush);
			}

			if (Hero->get_angle() != 0)
				Draw->SetTransform(D2D1::Matrix3x2F::Rotation(0, Hero->center));
		}
		
		if (!bEvilShots.empty())
		{
			for (air::BAG<air::SHOT*>::iterator shot = bEvilShots.begin(); shot < bEvilShots.end(); ++shot)
			{
				switch ((*shot)->get_type())
				{
				case ammo::bomb:
					Draw->DrawBitmap(bmpBomb, (*shot)->rect);
					break;

				case ammo::bullet:
					Draw->DrawBitmap(bmpBullet, (*shot)->rect);
					break;
				}
			}
		}

		if (!bHeroShots.empty())
		{
			for (air::BAG<air::SHOT*>::iterator shot = bHeroShots.begin(); shot < bHeroShots.end(); ++shot)
			{
				switch ((*shot)->get_type())
				{
				case ammo::bomb:
					Draw->DrawBitmap(bmpBomb, (*shot)->rect);
					break;

				case ammo::bullet:
					Draw->DrawBitmap(bmpBullet, (*shot)->rect);
					break;
				}
			}
		}
		
		if (!bClouds.empty())
		{
			for (int i = 0; i < bClouds.size(); ++i)
			{
				switch (bClouds[i]->get_type())
				{
				case fields::small_cloud:
					Draw->DrawBitmap(bmpSmallCloud, bClouds[i]->rect);
					break;

				case fields::mid_cloud:
					Draw->DrawBitmap(bmpMidCloud, bClouds[i]->rect);
					break;

				case fields::big_cloud:
					Draw->DrawBitmap(bmpBigCloud, bClouds[i]->rect);
					break;
				}
			}
		}

		if (!bExplosions.empty())
		{
			for (air::BAG<air::EXPLOSION*>::iterator expl = bExplosions.begin(); expl < bExplosions.end(); ++expl)
			{
				int aframe = (*expl)->get_frame();

				if (aframe >= 0)Draw->DrawBitmap(bmpExplosion[aframe], (*expl)->rect);
				else
				{
					(*expl)->Release();
					bExplosions.erase(expl);
					if (sound)mciSendString(L"play .\\res\\snd\\explosion.wav", NULL, NULL, NULL);
					break;
				}
			}
		}
		else if (!Hero)
		{
			Draw->EndDraw();
			GameOver();
		}

		if (!bAssets.empty())
		{
			for (int i = 0; i < bAssets.size(); ++i)
			{
				float this_opacity{ bAssets[i].get_opacity() };

				if (this_opacity >= 0)
				{
					switch (bAssets[i].type)
					{
					case assets::armor:
						Draw->DrawBitmap(bmpArmor, bAssets[i].position, this_opacity);
						break;

					case assets::gun:
						Draw->DrawBitmap(bmpGun, bAssets[i].position, this_opacity);
						break;

					case assets::points:
						Draw->DrawBitmap(bmpPoints, bAssets[i].position, this_opacity);
						break;

					case assets::repair:
						Draw->DrawBitmap(bmpLifes, bAssets[i].position, this_opacity);
						break;
					}
				}
				else
				{
					bAssets.erase(i);
					break;
				}
			}
		}

	/////////////////////////////////////////////////////////////////////

		if (statBrush && txtBrush && hgltBrush && inactBrush && b1BckgBrush && b2BckgBrush && b3BckgBrush && nrmText)
		{
			Draw->FillRectangle(D2D1::RectF(0, 0, scr_width, 50.0f), statBrush);
			Draw->FillRectangle(D2D1::RectF(0, ground, scr_width, scr_height), statBrush);

			Draw->FillRoundedRectangle(D2D1::RoundedRect(b1Rect, 20.0f, 15.0f), b1BckgBrush);
			Draw->FillRoundedRectangle(D2D1::RoundedRect(b2Rect, 20.0f, 15.0f), b2BckgBrush);
			Draw->FillRoundedRectangle(D2D1::RoundedRect(b3Rect, 20.0f, 15.0f), b3BckgBrush);

			if (name_set)Draw->DrawTextW(L"ИМЕ НА КАПИТАН", 15, nrmText, b1TxtRect, inactBrush);
			else
			{
				if (b1Hglt)Draw->DrawTextW(L"ИМЕ НА КАПИТАН", 15, nrmText, b1TxtRect, hgltBrush);
				else Draw->DrawTextW(L"ИМЕ НА КАПИТАН", 15, nrmText, b1TxtRect, txtBrush);
			}
			if (b2Hglt)Draw->DrawTextW(L"ЗВУЦИ ON / OFF", 15, nrmText, b2TxtRect, hgltBrush);
			else Draw->DrawTextW(L"ЗВУЦИ ON / OFF", 15, nrmText, b2TxtRect, txtBrush);
			if (b3Hglt)Draw->DrawTextW(L"ПОМОЩ ЗА ИГРАТА", 16, nrmText, b3TxtRect, hgltBrush);
			else Draw->DrawTextW(L"ПОМОЩ ЗА ИГРАТА", 16, nrmText, b3TxtRect, txtBrush);
		}

		// STATUS ***********************************

		if (hgltBrush && nrmText && midText && Hero)
		{
			wchar_t stat_txt[150]{ L"\0" };
			wchar_t add[5]{ L"\0" };
			int txt_size{ 0 };

			swprintf_s(stat_txt, 150, L"%.3f до бойния кораб", secs / 100.0f);

			for (int i = 0; i < 150; ++i)
			{
				if (stat_txt[i] != '\0')++txt_size;
				else break;
			}

			Draw->DrawTextW(stat_txt, txt_size, nrmText, D2D1::RectF(scr_width - 250.0f, sky + 10.0f, scr_width, sky + 150.0f),
				hgltBrush);

			wcscpy_s(stat_txt, L"броня: ");

			wsprintf(add, L"%d", Hero->armor);
			wcscat_s(stat_txt, add);

			wcscat_s(stat_txt, L", сила: ");
			wsprintf(add, L"%d", Hero->damage);
			wcscat_s(stat_txt, add);

			wcscat_s(stat_txt, L", ниво: ");
			wsprintf(add, L"%d", level);
			wcscat_s(stat_txt, add);

			wcscat_s(stat_txt, L", точки: ");
			wsprintf(add, L"%d", score);
			wcscat_s(stat_txt, add);

			txt_size = 0;

			for (int i = 0; i < 150; ++i)
			{
				if (stat_txt[i] != L'\0')++txt_size;
				else break;
			}

			Draw->DrawTextW(stat_txt, txt_size, midText, D2D1::RectF(10.0f, ground + 4.0f, scr_width, scr_height), hgltBrush);
		}


		/////////////////////////////////////////////

		Draw->EndDraw();

		if (boss_active && bEvils.empty() && bExplosions.empty())LevelUp();
	}

	std::remove(tmp_file);
	ReleaseResources();

    return (int) bMsg.wParam;
}