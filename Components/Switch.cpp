#include "Switch.h"

Switch::Switch(const GraphicsInfo &r_GfxInfo, int r_FanOut):Gate(2, r_FanOut)
{
	m_GfxInfo.x1 = r_GfxInfo.x1;
	m_GfxInfo.y1 = r_GfxInfo.y1;
	m_GfxInfo.x2 = r_GfxInfo.x2;
	m_GfxInfo.y2 = r_GfxInfo.y2;
}


void Switch::Operate()
{
	//calculate the output status as the XORing of the two input pins
	//XOR: output is HIGH when inputs are different
	bool in1 = (m_InputPins[0].getStatus() == HIGH);
	bool in2 = (m_InputPins[1].getStatus() == HIGH);
	m_OutputPin.setStatus((in1 != in2) ? HIGH : LOW);
}


// Function Draw
// Draws 2-input XOR gate
void Switch::Draw(Output* pOut)
{
	//Call output class and pass gate drawing info to it.
	pOut->DrawSWITCH(m_GfxInfo);
}

//returns status of outputpin
int Switch::GetOutPinStatus()	
{
	return m_OutputPin.getStatus();
}


//returns status of Inputpin #n
int Switch::GetInputPinStatus(int n)	
{
	return m_InputPins[n-1].getStatus();	//n starts from 1 but array index starts from 0.
}

//Set status of an input pin ot HIGH or LOW
void Switch::setInputPinStatus(int n, STATUS s)
{
	m_InputPins[n-1].setStatus(s);
}

