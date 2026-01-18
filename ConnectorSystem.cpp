//#include "ConnectorSystem.h"
//#include "FrontConnector.h"
//#include "BackConnector.h"
//
//ConnectorSystem::ConnectorSystem() {
//    frontRight=new FrontConnector(60.0f);
//    frontLeft=new FrontConnector(-60.0f);
//    backRight=new BackConnector(120.0f);
//    backLeft=new BackConnector(-120.0f);
//}
//
//ConnectorSystem::~ConnectorSystem() {
//    if(frontRight) delete frontRight;
//    if(frontLeft)  delete frontLeft;
//    if(backRight)  delete backRight;
//    if(backLeft)   delete backLeft;
//}
//
//void ConnectorSystem::draw() {
//    if(frontRight) frontRight->draw();
//    if(frontLeft)  frontLeft->draw();
//    if(backRight)  backRight->draw();
//    if(backLeft)   backLeft->draw();
//}