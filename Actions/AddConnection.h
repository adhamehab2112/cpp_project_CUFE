#ifndef _ADD_CONNECTION_H
#define _ADD_CONNECTION_H

#include "action.h"
#include "..\Defs.h"

//Forward declarations
class OutputPin;
class InputPin;
class Gate;
class Connection;

class AddConnection : public Action
{
private:
	//Parameters for the connection
	OutputPin* pSrcPin;		//Source output pin
	InputPin* pDstPin;		//Destination input pin
	GraphicsInfo GfxInfo;	//Graphics info for drawing the connection
public:
	AddConnection(ApplicationManager *pApp);
	virtual ~AddConnection(void);

	//Reads parameters required for action to execute
	virtual void ReadActionParameters();
	//Execute action (code depends on action type)
	virtual void Execute();

	virtual void Undo();
	virtual void Redo();
};

#endif

