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
#include <chrono>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "airfight.lib")
#pragma comment(lib, "d2bmploader.lib")
#pragma comment(lib, "errh.lib")
#pragma comment(lib, "fcheck.lib")
#pragma comment(lib, "gifresizer.lib")

constexpr wchar_t bWinClassName[]{ L"AIRFIGHT" };
constexpr char tmp_file[]{ ".\\res\\data\\temp.dat" };
constexpr wchar_t Ltmp_file[]{ L".\\res\\data\\temp.dat" };
constexpr wchar_t snd_file[]{ L".\\res\\snd\\main.wav" };
constexpr wchar_t rec_file[]{ L".\\res\\data\\record.dat" };
constexpr wchar_t save_file[]{ L".\\res\\data\\save.dat" };
constexpr wchar_t help_file[]{ L".\\res\\data\\help.dat" };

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
ID2D1Bitmap* bmpRiver[89]{ nullptr };

ID2D1Bitmap* bmpHero[6]{ nullptr };

//////////////////////////////////////////////////////////////

int mins{ 0 };
int secs{ 300 };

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

///////////////////////////////////////////////////////////////

air::BAG<air::FIELD*>FieldsBag(2);
air::HERO* Hero{ nullptr };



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
	if (!FreeMem(&bmpBomb))LogErr(L"Error releasing main bmpLoose !");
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
	for (int i = 0; i < 89; ++i)if (!FreeMem(&bmpRiver[i]))LogErr(L"Error releasing main bmpRiver set !");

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

void GameOver()
{
	KillTimer(bHwnd, bTimer);
	PlaySound(NULL, NULL, NULL);




	PostQuitMessage(0);
}
void InitGame()
{
	mins = 0;
	secs = 300;

	level = 1;
	score = 0;

	wcscpy_s(current_player, L"TARLYO");
	name_set = false;
	hero_killed = false;

	//////////////////////////////////////////////////

	if (!FieldsBag.empty())for (int i = 0; i < FieldsBag.size(); ++i)FreeMem(&FieldsBag[i]);
	FieldsBag.clear();
	for (float y = -scr_height; y < 2.0f * scr_height; y += scr_height)
		FieldsBag.push_back(air::FIELD::create(static_cast<fields>(Rand(0, 2)), 0, y));

	if (Hero)delete Hero;
	Hero = new air::HERO(Rand(20.0f, scr_width - 80.0f), Rand(scr_height / 2.0f, ground - 80.0f));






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
			AppendMenu(bStore, MF_STRING, mHoF, L"Зьль нь славата");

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









	default: return DefWindowProc(hwnd, ReceivedMsg, wParam, lParam);
	}

	return (LRESULT)(FALSE);
}













int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
	bIns = hInstance;











	std::remove(tmp_file);
	ReleaseResources();

    return (int) bMsg.wParam;
}