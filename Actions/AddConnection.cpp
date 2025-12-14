#include "AddConnection.h"
#include "..\ApplicationManager.h"
#include "..\Components\Gate.h"
#include "..\Components\Connection.h"
#include <cstdlib>

AddConnection::AddConnection(ApplicationManager *pApp):Action(pApp)
{
	pSrcPin = NULL;
	pDstPin = NULL;
}

AddConnection::~AddConnection(void)
{
}

void AddConnection::ReadActionParameters()
{
	//Get a Pointer to the Input / Output Interfaces
	Output* pOut = pManager->GetOutput();
	Input* pIn = pManager->GetInput();

	//Print Action Message
	pOut->PrintMsg("Connection: Click on Source Pin (Output Pin)");

	//Wait for User Input - Click on source pin
	int x1, y1;
	pIn->GetPointClicked(x1, y1);

	//Find the component at (x1, y1)
	Gate* pSrcGate = pManager->FindGate(x1, y1);
	
	if(pSrcGate == NULL)
	{
		pOut->PrintMsg("No gate found at source point. Connection cancelled.");
		return;
	}

	//Check if click is near the output pin (typically on the right side of the gate)
	GraphicsInfo gfx = pSrcGate->getGraphicsInfo();
	//Output pin is typically on the right side of the gate
	//Allow clicking anywhere on the right half of the gate for more flexibility
	int gateWidth = gfx.x2 - gfx.x1;
	int gateCenterX = gfx.x1 + (gateWidth / 2);
	if(x1 < gateCenterX)
	{
		pOut->PrintMsg("Please click on the output pin (right side of gate). Connection cancelled.");
		return;
	}

	pSrcPin = pSrcGate->getOutputPin();
	if(pSrcPin == NULL)
	{
		pOut->PrintMsg("Could not get source output pin. Connection cancelled.");
		return;
	}

	//Clear Status Bar
	pOut->ClearStatusBar();

	//Print Action Message for destination
	pOut->PrintMsg("Connection: Click on Destination Pin (Input Pin)");

	//Wait for User Input - Click on destination pin
	int x2, y2;
	pIn->GetPointClicked(x2, y2);

	//Find the component at (x2, y2)
	Gate* pDstGate = pManager->FindGate(x2, y2);
	
	if(pDstGate == NULL)
	{
		pOut->PrintMsg("No gate found at destination point. Connection cancelled.");
		return;
	}

	//Check if click is near an input pin (typically on the left side of the gate)
	GraphicsInfo dstGfx = pDstGate->getGraphicsInfo();
	//Input pins are typically on the left side of the gate
	//Allow clicking anywhere on the left half of the gate for more flexibility
	int dstGateWidth = dstGfx.x2 - dstGfx.x1;
	int dstGateCenterX = dstGfx.x1 + (dstGateWidth / 2);
	if(x2 > dstGateCenterX)
	{
		pOut->PrintMsg("Please click on an input pin (left side of gate). Connection cancelled.");
		return;
	}

	//Determine which input pin was clicked based on Y position
	int numInputs = pDstGate->getInputsCount();
	int inputPinNum = 1; // Default to first input
	
	//Calculate which input pin based on Y position
	//Input pins are typically distributed vertically on the left side
	int gateHeight = dstGfx.y2 - dstGfx.y1;
	int pinSpacing = gateHeight / (numInputs + 1);
	int relativeY = y2 - dstGfx.y1;
	
	//Find which input pin slot this corresponds to
	//Use a more flexible matching - find the closest input pin
	int minDiff = gateHeight; // Initialize with maximum possible difference
	for(int i = 1; i <= numInputs; i++)
	{
		int pinY = dstGfx.y1 + (i * pinSpacing);
		int diff = relativeY - (pinY - dstGfx.y1);
		if(diff < 0) diff = -diff; // Absolute value
		if(diff < minDiff)
		{
			minDiff = diff;
			inputPinNum = i;
		}
	}

	pDstPin = pDstGate->getInputPin(inputPinNum);
	
	if(pDstPin == NULL)
	{
		pOut->PrintMsg("Could not get destination input pin. Connection cancelled.");
		return;
	}

	//Validate the connection
	if(!Connection::CanConnect(pSrcPin, pDstPin))
	{
		pOut->PrintMsg("Cannot create connection: Input pin already connected or invalid pins.");
		return;
	}

	//Set up graphics info for the connection
	//Calculate connection path (for now, simple straight line)
	GfxInfo.x1 = x1;
	GfxInfo.y1 = y1;
	GfxInfo.x2 = x2;
	GfxInfo.y2 = y2;

	//Clear Status Bar
	pOut->ClearStatusBar();
}

void AddConnection::Execute()
{
	//Read parameters
	ReadActionParameters();
	
	//Check if we have valid pins
	if(pSrcPin == NULL || pDstPin == NULL)
	{
		return; // Connection creation failed
	}

	//Create the connection
	Connection* pConn = new Connection(GfxInfo, pSrcPin, pDstPin);
	
	//Add to component list
	pManager->AddComponent(pConn);
}

void AddConnection::Undo()
{
	//TODO: Implement undo functionality
}

void AddConnection::Redo()
{
	//TODO: Implement redo functionality
}

