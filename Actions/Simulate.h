#ifndef _SIMULATE_H
#define _SIMULATE_H

#include "action.h"

class Simulate : public Action
{
public:
	Simulate(ApplicationManager *pApp);
	virtual ~Simulate(void);

	//Reads parameters required for action to execute
	virtual void ReadActionParameters();
	//Execute action (code depends on action type)
	virtual void Execute();

	virtual void Undo();
	virtual void Redo();
};

#endif

