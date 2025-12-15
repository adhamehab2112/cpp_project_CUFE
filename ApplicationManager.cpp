#include "ApplicationManager.h"
#include "Actions\AddANDgate2.h"
#include "Actions\AddORgate2.h"
#include "Actions\AddNANDgate2.h"
#include "Actions\AddNORgate2.h"
#include "Actions\AddXORgate2.h"
#include "Actions\AddXNORgate2.h"
#include "Actions\AddNOTgate.h"
#include "Actions\AddBUFFgate.h"
#include "Actions\AddConnection.h"
#include "Actions\Simulate.h"
#include "Actions\CreateTruthTable.h"
#include "Components\Gate.h"
#include "Actions\AddSwitch.h"


ApplicationManager::ApplicationManager()
{
	CompCount = 0;

	for(int i=0; i<MaxCompCount; i++)
		CompList[i] = NULL;

	//Creates the Input / Output Objects & Initialize the GUI
	OutputInterface = new Output();
	InputInterface = OutputInterface->CreateInput();
}
////////////////////////////////////////////////////////////////////
void ApplicationManager::AddComponent(Component* pComp)
{
	CompList[CompCount++] = pComp;		
}
////////////////////////////////////////////////////////////////////

ActionType ApplicationManager::GetUserAction()
{
	//Call input to get what action is reuired from the user
	return InputInterface->GetUserAction(); 	
}
////////////////////////////////////////////////////////////////////

void ApplicationManager::ExecuteAction(ActionType ActType)
{
	Action* pAct = NULL;
	switch (ActType)
	{
		case ADD_AND_GATE_2:
			pAct= new AddANDgate2(this);	
			break;
		case ADD_OR_GATE_2:
			pAct = new AddORgate2(this);
			break;
		case ADD_NAND_GATE_2:
			pAct = new AddNANDgate2(this);
			break;
		case ADD_NOR_GATE_2:
			pAct = new AddNORgate2(this);
			break;
		case ADD_XOR_GATE_2:
			pAct = new AddXORgate2(this);
			break;
		case ADD_XNOR_GATE_2:
			pAct = new AddXNORgate2(this);
			break;
		case ADD_INV:
			pAct = new AddNOTgate(this);
			break;
		case ADD_Buff:
			pAct = new AddBUFFgate(this);
			break;
		case ADD_CONNECTION:
			pAct = new AddConnection(this);
			break;
		case ADD_SWITCH :
			pAct = new AddSwitch(this);
			break;
		case SIMULATE:
			pAct = new Simulate(this);
			break;
		case Create_TruthTable:
			pAct = new CreateTruthTable(this);
			break;
		case DSN_MODE:
			//Switch to Design mode
			OutputInterface->CreateDesignToolBar();
			OutputInterface->ClearDrawingArea();
			UpdateInterface();
			break;
		case SIM_MODE:
			//Switch to Simulation mode
			OutputInterface->CreateSimulationToolBar();
			OutputInterface->ClearDrawingArea();
			UpdateInterface();
			break;

		case EXIT:
			///TODO: create ExitAction here
			break;
	}
	if(pAct)
	{
		pAct->Execute();
		delete pAct;
		pAct = NULL;
	}
}
////////////////////////////////////////////////////////////////////

void ApplicationManager::UpdateInterface()
{
		for(int i=0; i<CompCount; i++)
			CompList[i]->Draw(OutputInterface);

}

////////////////////////////////////////////////////////////////////
Input* ApplicationManager::GetInput()
{
	return InputInterface;
}

////////////////////////////////////////////////////////////////////
Output* ApplicationManager::GetOutput()
{
	return OutputInterface;
}

////////////////////////////////////////////////////////////////////

Component* ApplicationManager::FindComponent(int x, int y)
{
	//Search through all components to find one at point (x, y)
	for(int i = CompCount - 1; i >= 0; i--) // Search from back to front (top to bottom)
	{
		if(CompList[i] != NULL)
		{
			GraphicsInfo gfx = CompList[i]->getGraphicsInfo();
			//Check if point is inside the component's rectangle
			if(x >= gfx.x1 && x <= gfx.x2 && y >= gfx.y1 && y <= gfx.y2)
			{
				return CompList[i];
			}
		}
	}
	return NULL;
}

////////////////////////////////////////////////////////////////////

Gate* ApplicationManager::FindGate(int x, int y)
{
	Component* pComp = FindComponent(x, y);
	if(pComp != NULL)
	{
		return dynamic_cast<Gate*>(pComp);
	}
	return NULL;
}

////////////////////////////////////////////////////////////////////

int ApplicationManager::GetComponentCount()
{
	return CompCount;
}

////////////////////////////////////////////////////////////////////

Component* ApplicationManager::GetComponentAt(int index)
{
	if(index >= 0 && index < CompCount)
		return CompList[index];
	return NULL;
}

////////////////////////////////////////////////////////////////////

ApplicationManager::~ApplicationManager()
{
	for(int i=0; i<CompCount; i++)
		delete CompList[i];
	delete OutputInterface;
	delete InputInterface;
	
}