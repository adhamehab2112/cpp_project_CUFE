#include "Connection.h"

Connection::Connection(const GraphicsInfo &r_GfxInfo, OutputPin *pSrcPin,InputPin *pDstPin):Component(r_GfxInfo)	
	
{
	SrcPin = pSrcPin;
	DstPin = pDstPin;
	
	//Register this connection with the source output pin
	if(SrcPin != NULL)
	{
		SrcPin->ConnectTo(this);
	}
	
	//Register this connection with the destination input pin
	if(DstPin != NULL)
	{
		DstPin->setConnection(this);
	}
}
void Connection::setSourcePin(OutputPin *pSrcPin)
{	SrcPin = pSrcPin;	}

OutputPin* Connection::getSourcePin()
{	return SrcPin;	}


void Connection::setDestPin(InputPin *pDstPin)
{	DstPin = pDstPin;	}

InputPin* Connection::getDestPin()
{	return DstPin;	}


void Connection::Operate()
{
	//Status of connection destination pin = status of connection source pin
	if(SrcPin != NULL && DstPin != NULL)
	{
		DstPin->setStatus((STATUS)SrcPin->getStatus());
	}
}

void Connection::Draw(Output* pOut)
{
	pOut->DrawConnection(m_GfxInfo);
}

int Connection::GetOutPinStatus()	//returns status of outputpin if LED, return -1
{
	return DstPin->getStatus();
}


int Connection::GetInputPinStatus(int n)	//returns status of Inputpin # n if SWITCH, return -1
{
	return SrcPin->getStatus();	//n is ignored as connection has only one input pin (src pin)	
}

void Connection::setInputPinStatus(int n, STATUS s)
{
	SrcPin->setStatus(s);
}

//Static helper method to validate if a connection can be created
bool Connection::CanConnect(OutputPin* pSrcPin, InputPin* pDstPin)
{
	//Check if pins are valid
	if(pSrcPin == NULL || pDstPin == NULL)
		return false;
	
	//Check if input pin is already connected
	if(pDstPin->isConnected())
		return false;
	
	//Check if output pin has available fan-out (this is checked in ConnectTo, but we can check here too)
	//The ConnectTo method will handle the fan-out check, so we just need to check input pin
	
	return true;
}
