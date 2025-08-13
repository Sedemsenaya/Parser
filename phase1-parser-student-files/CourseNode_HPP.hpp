//
// Created by Colli on 10/24/2023.
//

#ifndef CANBETAKENTOGETHER_COURSENODE_HPP_HPP
#define CANBETAKENTOGETHER_COURSENODE_HPP_HPP



#include<vector>
#include<string>

class CourseNode {
public:
    explicit CourseNode(std::string);
    std::vector<CourseNode *> prereqNodes();
    void addPrereqNode(CourseNode *);
    int numPrereqs();
    std::string courseID();
    void courseID(std::string nodeName);
    bool &visited();
    bool &onPath();
    bool hasPrereq();

private:
    std::vector<CourseNode *> _prereqNodes;
    bool _visited = false;
    bool _onPath = false;
    std::string _courseID;
};



#endif //CANBETAKENTOGETHER_COURSENODE_HPP_HPP
