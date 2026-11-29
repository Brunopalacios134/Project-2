#include "DepartmentTree.h"

#include <iostream>
#include <algorithm>
#include "Utils.h"
using namespace std;

DepartmentTree::DepartmentTree()
{
    root = nullptr;
}

DepartmentTree::~DepartmentTree()
{
    destroyTree(root);
}

bool DepartmentTree::isEmpty() const
{
    return root == nullptr;
}

DepartmentNode* DepartmentTree::getRoot() const
{
    return root;
}

string DepartmentTree::trim(
    const string& str)
{
    size_t first =
        str.find_first_not_of(
            " \t\r\n");

    if(first == string::npos)
    {
        return "";
    }

    size_t last =
        str.find_last_not_of(
            " \t\r\n");

    return str.substr(
        first,
        last - first + 1);
}

vector<string> DepartmentTree::split(
    const string& line,
    char delimiter)
{
    vector<string> fields;

    string current;

    for(char c : line)
    {
        if(c == delimiter)
        {
            fields.push_back(
                trim(current));

            current.clear();
        }
        else
        {
            current += c;
        }
    }

    fields.push_back(
        trim(current));

    return fields;
}

DepartmentNode* DepartmentTree::searchHelper(
    DepartmentNode* node,
    const string& name)
{
    if(node == nullptr)
    {
        return nullptr;
    }

    string nodeName = node->name;
    string targetName = name;

    transform(
        nodeName.begin(),
        nodeName.end(),
        nodeName.begin(),
        ::tolower);

    transform(
        targetName.begin(),
        targetName.end(),
        targetName.begin(),
        ::tolower);

    if(nodeName == targetName)
    {
        return node;
    }

    for(DepartmentNode* child :
        node->children)
    {
        DepartmentNode* found =
            searchHelper(
                child,
                name);

        if(found != nullptr)
        {
            return found;
        }
    }

    return nullptr;
}

DepartmentNode* DepartmentTree::search(
    const string& departmentName)
{
    return searchHelper(
        root,
        departmentName);
}

bool DepartmentTree::loadFromFile(
    const string& filename,
    int& accepted,
    int& rejected)
{
    accepted = 0;
    rejected = 0;

    ifstream file(filename);

    if(!file)
    {
        cout << "ERROR: Cannot open "
             << filename
             << endl;

        return false;
    }

    string line;

    int lineNumber = 0;

    while(getline(file, line))
    {
        lineNumber++;

        line = trim(line);

        if(line.empty())
        {
            continue;
        }

        if(line[0] == '#')
        {
            continue;
        }

        vector<string> fields =
            split(line, '|');

        if(fields.size() != 2)
        {
            cout << "Warning: "
                 << filename
                 << " line "
                 << lineNumber
                 << " rejected "
                 << "(wrong field count)"
                 << endl;

            rejected++;
            continue;
        }

        string department =
            trim(fields[0]);

        string parent =
            trim(fields[1]);

        if(department.empty() ||
           parent.empty())
        {
            cout << "Warning: "
                 << filename
                 << " line "
                 << lineNumber
                 << " rejected "
                 << "(empty field)"
                 << endl;

            rejected++;

            continue;
        }

        if(root == nullptr)
        {
            if(toUpper(parent) != "NONE")
            {
                cout << "Warning: "
                     << filename
                     << " line "
                     << lineNumber
                     << " rejected "
                     << "(first department must use NONE)"
                     << endl;

                rejected++;
                continue;
            }

            root =
                new DepartmentNode(
                    department);

            accepted++;

            continue;
        }

        if(search(department) != nullptr)
        {
            cout << "Warning: "
                 << filename
                 << " line "
                 << lineNumber
                 << " rejected "
                 << "(duplicate department)"
                 << endl;

            rejected++;

            continue;
        }

        DepartmentNode* parentNode =
            search(parent);

        if(parentNode == nullptr)
        {
            cout << "Warning: "
                 << filename
                 << " line "
                 << lineNumber
                 << " rejected "
                 << "(unknown parent: "
                 << parent
                 << ")"
                 << endl;

            rejected++;

            continue;
        }

        DepartmentNode* newNode =
            new DepartmentNode(
                department);

        newNode->parent =
            parentNode;

        parentNode->children.push_back(
            newNode);

        accepted++;
    }

    return true;
}

bool DepartmentTree::addDepartment(
    const string& departmentName,
    const string& parentName)
{
    if(departmentName.empty())
    {
        cout << "Department name cannot be empty.\n";
        return false;
    }

    if(search(departmentName) != nullptr)
    {
        cout << "Duplicate department name.\n";
        return false;
    }

    if(root == nullptr)
    {
        root =
            new DepartmentNode(
                departmentName);

        return true;
    }

    DepartmentNode* parent =
        search(parentName);

    if(parent == nullptr)
    {
        cout << "Parent department not found.\n";
        return false;
    }

    DepartmentNode* newNode =
        new DepartmentNode(
            departmentName);

    newNode->parent =
        parent;

    parent->children.push_back(
        newNode);

    return true;
}

int DepartmentTree::calculateDepth(
    DepartmentNode* node)
{
    int depth = 0;

    while(node &&
          node->parent)
    {
        depth++;
        node = node->parent;
    }

    return depth;
}

void DepartmentTree::displayDepartmentInfo(
    const string& departmentName)
{
    DepartmentNode* node =
        search(departmentName);

    if(node == nullptr)
    {
        cout << "Department not found.\n";
        return;
    }

    cout << "Name: "
         << node->name
         << endl;

    if(node->parent == nullptr)
    {
        cout << "Parent: None\n";
    }
    else
    {
        cout << "Parent: "
             << node->parent->name
             << endl;
    }

    cout << "Direct Children: "
         << node->children.size()
         << endl;

    cout << "Depth: "
         << calculateDepth(node)
         << endl;
}

void DepartmentTree::displayHierarchyHelper(
    DepartmentNode* node,
    int depth)
{
    if(node == nullptr)
    {
        return;
    }

    for(int i = 0;
        i < depth;
        i++)
    {
        cout << "    ";
    }

    cout << node->name << endl;

    for(DepartmentNode* child :
        node->children)
    {
        displayHierarchyHelper(
            child,
            depth + 1);
    }
}

void DepartmentTree::displayHierarchy()
{
    if(root == nullptr)
    {
        cout << "No departments loaded.\n";
        return;
    }

    displayHierarchyHelper(
        root,
        0);
}

void DepartmentTree::preorderHelper(
    DepartmentNode* node)
{
    if(node == nullptr)
    {
        return;
    }

    cout << node->name << endl;

    for(DepartmentNode* child :
        node->children)
    {
        preorderHelper(child);
    }
}

void DepartmentTree::preorderTraversal()
{
    if(root == nullptr)
    {
        cout << "No departments loaded.\n";
        return;
    }

    preorderHelper(root);
}

void DepartmentTree::postorderHelper(
    DepartmentNode* node)
{
    if(node == nullptr)
    {
        return;
    }

    for(DepartmentNode* child :
        node->children)
    {
        postorderHelper(child);
    }

    cout << node->name << endl;
}

void DepartmentTree::postorderTraversal()
{
    if(root == nullptr)
    {
        cout << "No departments loaded.\n";
        return;
    }

    postorderHelper(root);
}

void DepartmentTree::levelOrderTraversal()
{
    if(root == nullptr)
    {
        cout << "No departments loaded.\n";
        return;
    }

    queue<DepartmentNode*> q;

    q.push(root);

    while(!q.empty())
    {
        DepartmentNode* current =
            q.front();

        q.pop();

        cout << current->name
             << endl;

        for(DepartmentNode* child :
            current->children)
        {
            q.push(child);
        }
    }
}

int DepartmentTree::countNodesHelper(
    DepartmentNode* node)
{
    if(node == nullptr)
    {
        return 0;
    }

    int count = 1;

    for(DepartmentNode* child :
        node->children)
    {
        count +=
            countNodesHelper(child);
    }

    return count;
}

int DepartmentTree::countLeavesHelper(
    DepartmentNode* node)
{
    if(node == nullptr)
    {
        return 0;
    }

    if(node->children.empty())
    {
        return 1;
    }

    int leaves = 0;

    for(DepartmentNode* child :
        node->children)
    {
        leaves +=
            countLeavesHelper(child);
    }

    return leaves;
}

int DepartmentTree::heightHelper(
    DepartmentNode* node)
{
    if(node == nullptr)
    {
        return -1;
    }

    if(node->children.empty())
    {
        return 0;
    }

    int maxHeight = 0;

    for(DepartmentNode* child :
        node->children)
    {
        int currentHeight =
            heightHelper(child);

        if(currentHeight >
           maxHeight)
        {
            maxHeight =
                currentHeight;
        }
    }

    return maxHeight + 1;
}

void DepartmentTree::displayStatistics()
{
    if(root == nullptr)
    {
        cout << "No departments loaded.\n";

        cout << "Total departments: 0\n";
        cout << "Leaf departments: 0\n";
        cout << "Tree height: N/A\n";

        return;
    }

    cout << "Total departments: "
         << countNodesHelper(root)
         << endl;

    cout << "Leaf departments: "
         << countLeavesHelper(root)
         << endl;

    cout << "Tree height: "
         << heightHelper(root)
         << endl;
}

void DepartmentTree::destroyTree(
    DepartmentNode* node)
{
    if(node == nullptr)
    {
        return;
    }

    for(DepartmentNode* child :
        node->children)
    {
        destroyTree(child);
    }

    delete node;
}
