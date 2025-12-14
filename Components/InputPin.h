#ifndef _INPUTPIN_H
#define _INPUTPIN_H

#include "Pin.h"
class Component; //Forward class declaration
class Connection; //Forward class declaration

class InputPin: public Pin	//inherited from class Pin
{
	Component* pComp; //Component at which this pin is associated
	Connection* m_Connection;	//Pointer to the connection connected to this input pin (NULL if not connected)
public:
	InputPin();
	void setComponent(Component* pCmp);	//sets the component of this input pin
	Component* getComponent();	//returns the component of this input pin
	
	//Connection management
	bool isConnected();	//Returns true if this input pin is already connected
	void setConnection(Connection* pConn);	//Sets the connection to this input pin
	Connection* getConnection();	//Returns the connection connected to this input pin
};

#endif