#include "OR2.h"

OR2::OR2(const GraphicsInfo& r_GfxInfo, int r_FanOut) : Gate(2, r_FanOut) // Fixed syntax for constructor
{
m_GfxInfo.x1 = r_GfxInfo.x1;
m_GfxInfo.y1 = r_GfxInfo.y1;
m_GfxInfo.x2 = r_GfxInfo.x2;
m_GfxInfo.y2 = r_GfxInfo.y2;
}

void OR2::Operate()
{
// Calculate the output status as the ORing of the two input pins
m_OutputPin.setStatus(m_InputPins[0].getStatus() == HIGH || m_InputPins[1].getStatus() == HIGH ? HIGH : LOW);
}

void OR2::Draw(Output* pOut)
{
// Call output class and pass gate drawing info to it.
pOut->DrawOR2(m_GfxInfo);
}

int OR2::GetOutPinStatus()
{
return m_OutputPin.getStatus();
}

int OR2::GetInputPinStatus(int n)
{
return m_InputPins[n - 1].getStatus(); // n starts from 1 but array index starts from 0.
}

void OR2::setInputPinStatus(int n, STATUS s)
{
m_InputPins[n - 1].setStatus(s);
}
