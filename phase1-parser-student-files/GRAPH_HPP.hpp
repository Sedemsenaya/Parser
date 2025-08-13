//
// Created by Colli on 10/23/2023.
//

#ifndef CANBETAKENTOGETHER_GRAPH_HPP_HPP
#define CANBETAKENTOGETHER_GRAPH_HPP_HPP


#include<map>
#include<vector>
#include<stack>
#include <string>
#include "Parser.hpp"

#include "CourseNode_HPP.hpp"

#include <iostream>
using namespace std;

class Graph {
public:
    Graph();
    void buildGraph(const std::map<std::string, std::vector<std::string>> &);
    void printGraph();

    std::vector<std::string> pathFromTo(std::string fromNodeLabel, std::string toNodeLabel);
    bool canBeTakenConcurrently(std::string node1Label, std::string node2Label);
    void prerequisiteChainsFor(std::string courseID, std::vector<std::vector<std::string>> &prerequisiteChains);
    bool isCyclic();
    int degreeOfDependency(std::string courseID); // How many courses directly depend on this courseID?
    int longestChain();        // among all course IDs
    int longestChain(std::string courseID); // that starts with course ID
    bool isALabel(std::string courseID);    // membership test -- is courseID the label of a graph node?


    void checkAllCoursePairs(const std::map<std::string, std::vector<std::string>>& prerequisiteData);



private:
    std::map<std::string, CourseNode *> graphMap;
    // You will have to define private helper functions for a few of the functions that traverse the
    // graph recursively.

    bool isCyclicDFS(const std::string& current, std::map<std::string, bool>& visited, std::map<std::string, bool>& recursionStack);
    int longestChainDFS(const std::string& courseID, std::map<std::string, bool>& visited) ;



};

#endif //CANBETAKENTOGETHER_GRAPH_HPP_HPP
