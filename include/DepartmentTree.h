#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>
#include <queue>
#include <fstream>
#include "DepartmentNode.h"

using namespace std;

class DepartmentTree
{
private:

    DepartmentNode* root;

    // Helper Functions
    DepartmentNode* searchHelper(
        DepartmentNode* node,
        const string& name);

    void displayHierarchyHelper(
        DepartmentNode* node,
        int depth);

    void preorderHelper(
        DepartmentNode* node);

    void postorderHelper(
        DepartmentNode* node);

    void destroyTree(
        DepartmentNode* node);

    int calculateDepth(
        DepartmentNode* node);

    int countNodesHelper(
        DepartmentNode* node);

    int countLeavesHelper(
        DepartmentNode* node);

    int heightHelper(
        DepartmentNode* node);

    string trim(
        const string& str);

    vector<string> split(
        const string& line,
        char delimiter);

public:

    DepartmentTree();

    ~DepartmentTree();

    bool isEmpty() const;

    DepartmentNode* getRoot() const;

    // TREE-2
    bool loadFromFile(
        const string& filename,
        int& accepted,
        int& rejected);

    // TREE-3
    bool addDepartment(
        const string& departmentName,
        const string& parentName = "");

    // TREE-4
    DepartmentNode* search(
        const string& departmentName);

    void displayDepartmentInfo(
        const string& departmentName);

    // TREE-5
    void displayHierarchy();

    // TREE-6
    void preorderTraversal();

    // TREE-7
    void postorderTraversal();

    void levelOrderTraversal();

    // TREE-8
    void displayStatistics();
};

#endif
