#include "Simulate.h"
#include "..\ApplicationManager.h"
#include "..\Components\Component.h"
#include "..\Components\Gate.h"
#include "..\Components\Connection.h"

Simulate::Simulate(ApplicationManager *pApp):Action(pApp)
{
}

Simulate::~Simulate(void)
{
}

void Simulate::ReadActionParameters()
{
	//No parameters needed for simulation
}

void Simulate::Execute()
{
	//Get a Pointer to the Output Interface
	Output* pOut = pManager->GetOutput();
	
	pOut->PrintMsg("Simulating circuit...");
	
	//Simulate the circuit by operating all components
	//We need to operate components in the correct order (topological sort)
	//For simplicity, we'll operate all gates multiple times until stable
	
	int maxIterations = 100; // Maximum iterations to prevent infinite loops
	bool changed = true;
	int iteration = 0;
	
	while(changed && iteration < maxIterations)
	{
		changed = false;
		iteration++;
		
		//First, operate all connections to propagate signals
		for(int i = 0; i < pManager->GetComponentCount(); i++)
		{
			Component* pComp = pManager->GetComponentAt(i);
			Connection* pConn = dynamic_cast<Connection*>(pComp);
			if(pConn != NULL)
			{
				pConn->Operate();
			}
		}
		
		//Then operate all components (gates)
		for(int i = 0; i < pManager->GetComponentCount(); i++)
		{
			Component* pComp = pManager->GetComponentAt(i);
			if(pComp != NULL)
			{
				//Store old output status
				int oldStatus = pComp->GetOutPinStatus();
				
				//Operate the component
				pComp->Operate();
				
				//Check if output changed
				int newStatus = pComp->GetOutPinStatus();
				if(oldStatus != newStatus)
				{
					changed = true;
				}
			}
		}
	}
	
	if(iteration >= maxIterations)
	{
		pOut->PrintMsg("Simulation completed (max iterations reached). Circuit may have issues.");
	}
	else
	{
		pOut->PrintMsg("Simulation completed successfully.");
	}
	
	//Update the interface to show the results
	pManager->UpdateInterface();
}

void Simulate::Undo()
{
	//TODO: Implement undo functionality
}

void Simulate::Redo()
{
	//TODO: Implement redo functionality
}

