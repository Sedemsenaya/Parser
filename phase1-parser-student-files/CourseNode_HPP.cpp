//
// Created by Colli on 10/24/2023.
//

#include "CourseNode_HPP.hpp"

CourseNode::CourseNode(std::string courseID) : _courseID(courseID) , _visited(false), _onPath(false), _prereqNodes() {}

std::string CourseNode::courseID() {
    return _courseID;
}

std::vector<CourseNode *> CourseNode::prereqNodes() {
    return _prereqNodes;
}

void CourseNode::addPrereqNode(CourseNode * node) {
    _prereqNodes.push_back(node);
}

int CourseNode::numPrereqs() {
    return _prereqNodes.size();
}

void CourseNode::courseID(std::string courseID) {
    _courseID = courseID;
}

bool &CourseNode::visited() {
    return _visited;
}

bool &CourseNode::onPath() {
    return _onPath;
}

bool CourseNode::hasPrereq() {
    return _prereqNodes.size() > 0;
}
