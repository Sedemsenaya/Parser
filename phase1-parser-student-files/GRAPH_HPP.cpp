//
// Created by Colli on 10/23/2023.
//

#include "GRAPH_HPP.hpp"
#include <iostream>
#include <queue>
#include <algorithm>


Graph::Graph() {
    graphMap.clear();
}


void Graph::buildGraph(const std::map<std::string, std::vector<std::string>> &adjacencyList) {
    for (auto &node : adjacencyList) {
        CourseNode* currentNode = graphMap[node.first];
        if (!currentNode) {
            currentNode = new CourseNode(node.first);
            graphMap[node.first] = currentNode;
        }

        for (auto &course : node.second) {
            CourseNode* prereqNode = graphMap[course];
            if (!prereqNode) {
                prereqNode = new CourseNode(course);
                graphMap[course] = prereqNode;
            }

            currentNode->addPrereqNode(prereqNode);
        }
    }
}



void Graph::printGraph() {
    std::cout << std::endl;
    for (auto &node : graphMap) {
        std::cout << node.first << ": ";
        for (size_t i = 0; i < node.second->numPrereqs(); ++i) {
            std::cout << node.second->prereqNodes()[i]->courseID();
            if (i < node.second->numPrereqs() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }
}



std::vector<std::string> Graph::pathFromTo(std::string fromNodeLabel, std::string toNodeLabel) {
    //Depth-first search using recursion
    std::vector<std::string> path;
    CourseNode* currentNode = graphMap[fromNodeLabel];
    if ( currentNode->courseID() != toNodeLabel) {
        std::cout << fromNodeLabel << " ";
        currentNode->visited() = true;
        for (auto &node : currentNode->prereqNodes()) {
            if (!node->visited()) {
                path = pathFromTo(node->courseID(), toNodeLabel);
            }
        }
    }
    return path;
}



bool Graph::isCyclic() {
    std::map<std::string, bool> visited;
    std::map<std::string, bool> recursionStack;

    // Initialize visited and recursionStack for all nodes
    for (const auto& pair : graphMap) {
        visited[pair.first] = false;
        recursionStack[pair.first] = false;
    }

    // Call isCyclicDFS for each node
    for (const auto& pair : graphMap) {
        if (!visited[pair.first]) {
            if (isCyclicDFS(pair.first, visited, recursionStack)) {
                return true; // A cycle was found
            }
        }
    }

    return false; // No cycle was found
}

bool Graph::isCyclicDFS(const std::string& current, std::map<std::string, bool>& visited, std::map<std::string, bool>& recursionStack) {
    visited[current] = true;
    recursionStack[current] = true;

    // Visit all adjacent nodes
    for (CourseNode* node : graphMap[current]->prereqNodes()) {
        const std::string& neighbor = node->courseID();

        if (!visited[neighbor]) {
            if (isCyclicDFS(neighbor, visited, recursionStack)) {
                return true; // Cycle found
            }
        }
        else if (recursionStack[neighbor]) {
            return true; // Cycle found
        }
    }

    recursionStack[current] = false; // Remove from recursion stack
    return false;
}







// Define the degreeOfDependency function
int Graph::degreeOfDependency(std::string courseID) {
    // Ensure the specified courseID exists in the graph
    if (graphMap.find(courseID) == graphMap.end()) {
        return 0;  // Course not found, return 0 in-degree
    }

    int inDegree = 0;

    // Iterate through all courses in the graph
    for (const auto& pair : graphMap) {
        if (pair.first != courseID) {  // Exclude the course itself
            for (CourseNode* node : pair.second->prereqNodes()) {
                if (node->courseID() == courseID) {
                    inDegree++;
                    break;  // No need to count multiple times if the same course is a prerequisite multiple times
                }
            }
        }
    }

    return inDegree;
}




int Graph::longestChain() {
    int maxChainLength = 0;

    for (const auto& pair : graphMap) {
        std::string courseID = pair.first;
        std::map<std::string, bool> visited;
        int chainLength = 1 + longestChainDFS(courseID, visited);
        if (chainLength > maxChainLength) {
            maxChainLength = chainLength;
        }
    }

    return maxChainLength;
}

int Graph::longestChain(std::string courseID) {
    if (graphMap.find(courseID) == graphMap.end()) {
        // Handle the case where the courseID doesn't exist in the graph
        return 0;
    }

    std::map<std::string, bool> visited;
    return 1 + longestChainDFS(courseID, visited);
}

int Graph::longestChainDFS(const std::string& courseID, std::map<std::string, bool>& visited) {
    visited[courseID] = true;
    CourseNode* node = graphMap[courseID];

    int maxChainLength = 0;
    for (CourseNode* prereqNode : node->prereqNodes()) {
        if (!visited[prereqNode->courseID()]) {
            int chainLength = 1 + longestChainDFS(prereqNode->courseID(), visited);
            if (chainLength > maxChainLength) {
                maxChainLength = chainLength;
            }
        }
    }

    visited[courseID] = false; // Reset visited status when backtracking
    return maxChainLength;
}


void Graph::prerequisiteChainsFor(std::string courseID, std::vector<std::vector<std::string>> &prerequisiteChains){
//CS 450, CS 315, CS 215, CS 115
//CS 450, CS 315, CS 210, CS 115
//CS 450, CS 315, CS 242, CS 115
//CS 450, CS 315, CS 242, MATH 161
//CS 450, CS 252, CS 242, CS 115
//CS 450, CS 252, CS 215, CS 115
//CS 450, CS 252, CS 242, MATH 161
//You should write a breadth-first algorithm for this option.

    if (graphMap.find(courseID) == graphMap.end()) {
        // Handle the case where the courseID doesn't exist in the graph
        return;
    }

    std::vector<std::string> currentChain; // Store the current chain of prerequisites
    std::queue<std::vector<std::string>> bfsQueue; // Queue for BFS

    currentChain.push_back(courseID);
    bfsQueue.push(currentChain);

    while (!bfsQueue.empty()) {
        currentChain = bfsQueue.front();
        bfsQueue.pop();

        // Get the last course in the current chain
        std::string currentCourse = currentChain.back();

        // If we have reached a course with no prerequisites, add the chain to the result
        if (graphMap[currentCourse]->numPrereqs() == 0) {
            prerequisiteChains.push_back(currentChain);
        } else {
            // Explore prerequisite courses
            for (CourseNode* prereqNode : graphMap[currentCourse]->prereqNodes()) {
                std::vector<std::string> newChain = currentChain;
                newChain.push_back(prereqNode->courseID());
                bfsQueue.push(newChain);
            }
        }
    }
}


bool Graph::canBeTakenConcurrently(std::string node1Label, std::string node2Label) {
    if (graphMap.find(node1Label) == graphMap.end() || graphMap.find(node2Label) == graphMap.end()) {
        // Handle the case where one or both courses don't exist in the graph
        return false; // You can choose to return false in this case
    }

    std::vector<std::vector<std::string>> prerequisiteChains1;
    std::vector<std::vector<std::string>> prerequisiteChains2;

    prerequisiteChainsFor(node1Label, prerequisiteChains1);
    prerequisiteChainsFor(node2Label, prerequisiteChains2);


    // Check if node2 is present in any of the prerequisite chains for node1
    for (const auto& chain1 : prerequisiteChains1) {
        if (std::find(chain1.begin(), chain1.end(), node2Label) != chain1.end()) {
            return false; // Node2 is in a prerequisite chain for node1
        }
    }

    // Check if node1 is present in any of the prerequisite chains for node2
    for (const auto& chain2 : prerequisiteChains2) {
        if (std::find(chain2.begin(), chain2.end(), node1Label) != chain2.end()) {
            return false; // Node1 is in a prerequisite chain for node2
        }
    }

    return true; // Neither course is in the prerequisite chains of the other; they can be taken concurrently
}



void Graph::checkAllCoursePairs(const std::map<std::string, std::vector<std::string>>& prerequisiteData) {
    buildGraph(prerequisiteData); // Build the graph if not already done

    // Get a list of all course IDs
    std::vector<std::string> courseIDs;
    for (const auto& pair : prerequisiteData) {
        courseIDs.push_back(pair.first);
    }

    // Compare each pair of courses
    for (size_t i = 0; i < courseIDs.size(); ++i) {
        for (size_t j = i + 1; j < courseIDs.size(); ++j) {
            std::string course1 = courseIDs[i];
            std::string course2 = courseIDs[j];

            bool canBeTakenTogether = canBeTakenConcurrently(course1, course2);

            if (canBeTakenTogether) {
                std::cout << course1 << " and " << course2 << " can be taken concurrently." << std::endl;
            } else {
                std::cout << course1 << " and " << course2 << " cannot be taken concurrently." << std::endl;
            }
        }
    }
}


bool Graph::isALabel(std::string courseID) {
    // membership test -- is courseID the label of a graph node?
    return graphMap.find(courseID) != graphMap.end();
}