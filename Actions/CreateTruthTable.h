#ifndef _CREATE_TRUTH_TABLE_H
#define _CREATE_TRUTH_TABLE_H

#include "action.h"

class CreateTruthTable : public Action
{
public:
	CreateTruthTable(ApplicationManager *pApp);
	virtual ~CreateTruthTable(void);

	//Reads parameters required for action to execute
	virtual void ReadActionParameters();
	//Execute action (code depends on action type)
	virtual void Execute();

	virtual void Undo();
	virtual void Redo();
};

#endif

