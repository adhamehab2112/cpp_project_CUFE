#include "Input.h"
#include "Output.h"
#include <iostream>
#include <string>

using namespace std;

Input::Input(window* pW)
{
    pWind = pW;
}

void Input::GetPointClicked(int& x, int& y)
{
    pWind->WaitMouseClick(x, y);
}

string Input::GetString(Output* pOut)
{
    string s = "";
    char c;
    pOut->PrintMsg("Enter text: ");
    while (true)
    {
        pWind->WaitKeyPress(c);
        if (c == 27) { pOut->PrintMsg(""); return ""; } // Escape
        if (c == 13) { pOut->PrintMsg(""); return s; }  // Enter
        if (c == 8) { if (!s.empty()) s.pop_back(); pOut->PrintMsg(s); } // Backspace
        else if (c >= 32 && c <= 126) { s += c; pOut->PrintMsg(s); }
    }
    return s;
}

ActionType Input::GetUserAction()
{
    int x, y;
    pWind->WaitMouseClick(x, y);

    if (UI.AppMode == DESIGN)
    {
        // 1. Toolbar Clicks
        if (y >= 0 && y < UI.ToolBarHeight)
        {
            // Calculate which icon was clicked
            int clicked = x / UI.ToolItemWidth;

            switch (clicked)
            {
            case ITM_AND2:      return ADD_AND_GATE_2;
            case ITM_OR2:       return ADD_OR_GATE_2;
            case ITM_NOR2:      return ADD_NOR_GATE_2;
            case ITM_NAND2:     return ADD_NAND_GATE_2;
            case ITEM_XOR2:     return ADD_XOR_GATE_2;
            case ITM_XNOR2:     return ADD_XNOR_GATE_2;
            case ITEM_NOT:      return ADD_INV;
            case ITEM_BUFF:     return ADD_Buff;
            case ITEM_SELECT:   return SELECT;
            case ITEM_CONNECTION: return ADD_CONNECTION;
            case ITEM_DELETE:   return DEL;
            case ITEM_SAVE:     return SAVE;
            case ITEM_DOWNLOAD: return LOAD;
            case ITEM_MOVE:     return MOVE;

                // --- CRITICAL FIX FOR UNDO/REDO ---
            case ITEM_UNDO:     return UNDO;
            case ITEM_REDO:     return REDO;
                // ----------------------------------

            case ITEM_SIM_MODE: return SIM_MODE;
            case ITM_EXIT:      return EXIT;
            default:            return DSN_TOOL;
            }
        }

        // 2. Drawing Area Clicks
        if (y >= UI.ToolBarHeight && y < UI.height - UI.StatusBarHeight)
            return SELECT;

        return STATUS_BAR;
    }
    else // SIMULATION mode
    {
        // 1. Toolbar Clicks
        if (y >= 0 && y < UI.ToolBarHeight)
        {
            // Calculate which icon was clicked
            int clicked = x / UI.ToolItemWidth;

            switch (clicked)
            {
            case ITM_SIM:   return SIMULATE;
            case ITM_TRUTH: return Create_TruthTable;
            case ITM_DSN_MODE: return DSN_MODE;
            default:         return SIM_MODE;
            }
        }

        // 2. Drawing Area Clicks
        if (y >= UI.ToolBarHeight && y < UI.height - UI.StatusBarHeight)
            return SELECT;

        return STATUS_BAR;
    }
}

Input::~Input()
{
}