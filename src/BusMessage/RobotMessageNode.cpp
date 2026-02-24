#include "RobotMessageNode.h"
#include "RobotMessageManger.h"

//HTYJMessageNode::HTYJMessageNode(const std::string& name) : nodeName(name), manage(nullptr) {}

void RobotMessageNode::setManage(RobotMessageManger *mgr) {
    manage = mgr;
}