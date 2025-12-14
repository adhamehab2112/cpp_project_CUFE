#include "InputPin.h"
#include "Connection.h"

InputPin::InputPin()
{
	m_Connection = NULL;	//Initially, input pin is not connected
}

void InputPin::setComponent(Component *pCmp)
{
	this->pComp = pCmp;
}

Component* InputPin::getComponent()
{
	return pComp;
}

//Check if this input pin is already connected
bool InputPin::isConnected()
{
	return (m_Connection != NULL);
}

//Set the connection to this input pin
void InputPin::setConnection(Connection* pConn)
{
	m_Connection = pConn;
}

//Get the connection connected to this input pin
Connection* InputPin::getConnection()
{
	return m_Connection;
}