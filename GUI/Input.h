#ifndef INPUT_H
#define INPUT_H

#include "..\Defs.h"
#include "UI_Info.h" 
#include "..\CMUgraphicsLib\CMUgraphics.h"
#include <string> // Required for string
using namespace std;

class Output;

class Input
{
private:
	window* pWind;
public:
	Input(window* pW);
	~Input();

	void GetPointClicked(int& x, int& y);
	string GetString(Output* pO); // Added string support
	ActionType GetUserAction();
};

#endif