#include "CreateTruthTable.h"
#include "..\ApplicationManager.h"
#include "..\Components\Component.h"
#include "..\Components\Gate.h"
#include "..\Components\Connection.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

CreateTruthTable::CreateTruthTable(ApplicationManager *pApp):Action(pApp)
{
}

CreateTruthTable::~CreateTruthTable(void)
{
}

void CreateTruthTable::ReadActionParameters()
{
	//No parameters needed
}

void CreateTruthTable::Execute()
{
	Output* pOut = pManager->GetOutput();
	
	//Find all input gates (gates with no input connections - these are the inputs)
	//For simplicity, we'll assume gates with all LOW inputs are circuit inputs
	//In a real implementation, you'd identify switches or specific input components
	
	vector<Gate*> inputGates;
	vector<Gate*> outputGates;
	
	//Find gates that could be inputs (gates with unconnected input pins)
	for(int i = 0; i < pManager->GetComponentCount(); i++)
	{
		Component* pComp = pManager->GetComponentAt(i);
		Gate* pGate = dynamic_cast<Gate*>(pComp);
		if(pGate != NULL)
		{
			//Check if this gate has unconnected input pins (potential input)
			bool hasUnconnectedInput = false;
			for(int j = 1; j <= pGate->getInputsCount(); j++)
			{
				InputPin* pPin = pGate->getInputPin(j);
				if(pPin != NULL && !pPin->isConnected())
				{
					hasUnconnectedInput = true;
					break;
				}
			}
			
			//Check if this gate's output is not connected to anything (potential output)
			OutputPin* pOutPin = pGate->getOutputPin();
			bool isOutput = false;
			//We'll consider gates with outputs as potential outputs
			//In a real implementation, you'd check for LEDs or specific output components
			
			if(hasUnconnectedInput)
			{
				inputGates.push_back(pGate);
			}
			//For now, we'll consider all gates as potential outputs
			//You can refine this logic based on your circuit structure
		}
	}
	
	if(inputGates.empty())
	{
		pOut->PrintMsg("No input gates found. Circuit may need switches or input components.");
		return;
	}
	
	//For simplicity, let's generate truth table for first few input gates
	//Calculate number of inputs
	int numInputs = inputGates.size();
	if(numInputs > 8)
	{
		pOut->PrintMsg("Too many inputs for truth table (max 8). Showing first 8 inputs.");
		numInputs = 8;
	}
	
	//Calculate number of rows (2^numInputs)
	int numRows = 1;
	for(int i = 0; i < numInputs; i++)
		numRows *= 2;
	
	//Clear status bar and prepare output
	pOut->ClearStatusBar();
	
	//Print truth table header
	stringstream ss;
	ss << "Truth Table:\n";
	ss << "Inputs: ";
	for(int i = 0; i < numInputs && i < (int)inputGates.size(); i++)
	{
		ss << "I" << (i+1) << " ";
	}
	ss << "| Outputs\n";
	ss << string(30, '-') << "\n";
	
	//Generate truth table
	for(int row = 0; row < numRows; row++)
	{
		//Set input values based on row number (binary representation)
		for(int i = 0; i < numInputs && i < (int)inputGates.size(); i++)
		{
			Gate* pInputGate = inputGates[i];
			//Get the bit value for this input
			int bitValue = (row >> (numInputs - 1 - i)) & 1;
			STATUS inputStatus = (bitValue == 1) ? HIGH : LOW;
			
			//Set all input pins of this gate
			for(int j = 1; j <= pInputGate->getInputsCount(); j++)
			{
				pInputGate->setInputPinStatus(j, inputStatus);
			}
		}
		
		//Simulate the circuit
		//Operate all components multiple times until stable
		bool changed = true;
		int iterations = 0;
		while(changed && iterations < 100)
		{
			changed = false;
			iterations++;
			
			//Operate all gates
			for(int i = 0; i < pManager->GetComponentCount(); i++)
			{
				Component* pComp = pManager->GetComponentAt(i);
				if(pComp != NULL)
				{
					int oldStatus = pComp->GetOutPinStatus();
					pComp->Operate();
					int newStatus = pComp->GetOutPinStatus();
					if(oldStatus != newStatus)
						changed = true;
				}
			}
			
			//Operate all connections
			for(int i = 0; i < pManager->GetComponentCount(); i++)
			{
				Component* pComp = pManager->GetComponentAt(i);
				Connection* pConn = dynamic_cast<Connection*>(pComp);
				if(pConn != NULL)
				{
					pConn->Operate();
				}
			}
		}
		
		//Print input values
		for(int i = 0; i < numInputs && i < (int)inputGates.size(); i++)
		{
			int bitValue = (row >> (numInputs - 1 - i)) & 1;
			ss << bitValue << "  ";
		}
		ss << "| ";
		
		//Print output values (from all gates for now)
		//In a real implementation, you'd identify specific output gates
		for(int i = 0; i < pManager->GetComponentCount(); i++)
		{
			Component* pComp = pManager->GetComponentAt(i);
			Gate* pGate = dynamic_cast<Gate*>(pComp);
			if(pGate != NULL)
			{
				int outStatus = pGate->GetOutPinStatus();
				ss << outStatus << " ";
			}
		}
		ss << "\n";
	}
	
	//Display the truth table (truncate if too long for status bar)
	string tableStr = ss.str();
	if(tableStr.length() > 100)
	{
		//Show first part in status bar
		pOut->PrintMsg("Truth table generated. Check console for full table.");
		//Print full table to console
		cout << "\n========== TRUTH TABLE ==========\n";
		cout << tableStr;
		cout << "==================================\n" << endl;
	}
	else
	{
		pOut->PrintMsg(tableStr);
		cout << "\n========== TRUTH TABLE ==========\n";
		cout << tableStr;
		cout << "==================================\n" << endl;
	}
}

void CreateTruthTable::Undo()
{
	//TODO: Implement undo functionality
}

void CreateTruthTable::Redo()
{
	//TODO: Implement redo functionality
}

