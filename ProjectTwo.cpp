//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Carlton Bradford
// Version     : 1.0
// Description : CS 300 Project Two - ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure to hold course information
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    Course() {}

    Course(string number, string title, vector<string> prereqs) {
        courseNumber = number;
        courseTitle = title;
        prerequisites = prereqs;
    }
};

// Internal structure for tree node
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node() {
        left = NULL;
        right = NULL;
    }

    Node(Course aCourse) {
        course = aCourse;
        left = NULL;
        right = NULL;
    }
};

//============================================================================
// Binary Search Tree class definition
//============================================================================
class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrder();
    void Insert(Course course);
    Course Search(string courseNumber);
    bool IsEmpty();
};

/**
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
    root = NULL;
}

/**
 * Destructor to free allocated memory
 */
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

/**
 * Helper to recursively destroy nodes
 */
void BinarySearchTree::destroyTree(Node* node) {
    if (node != NULL) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

/**
 * Insert a course into the tree
 */
void BinarySearchTree::Insert(Course course) {
    if (root == NULL) {
        root = new Node(course);
    } else {
        this->addNode(root, course);
    }
}

/**
 * Internal recursive addNode to place course in alphanumeric order
 */
void BinarySearchTree::addNode(Node* node, Course course) {
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == NULL) {
            node->left = new Node(course);
        } else {
            this->addNode(node->left, course);
        }
    } else {
        if (node->right == NULL) {
            node->right = new Node(course);
        } else {
            this->addNode(node->right, course);
        }
    }
}

/**
 * Public method to trigger in-order traversal
 */
void BinarySearchTree::InOrder() {
    this->inOrder(root);
}

/**
 * Recursive in-order traversal printing courses alphanumerically
 */
void BinarySearchTree::inOrder(Node* node) {
    if (node != NULL) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
        inOrder(node->right);
    }
}

/**
 * Search for a course by courseNumber
 */
Course BinarySearchTree::Search(string courseNumber) {
    Node* current = root;

    while (current != NULL) {
        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return Course();
}

/**
 * Check if tree is empty
 */
bool BinarySearchTree::IsEmpty() {
    return root == NULL;
}

//============================================================================
// Helper Functions
//============================================================================

/**
 * Convert string to uppercase for case-insensitive course lookups
 */
string toUpperCase(string str) {
    string upper = str;
    for (size_t i = 0; i < upper.length(); ++i) {
        upper[i] = toupper(upper[i]);
    }
    return upper;
}

/**
 * Trim leading and trailing whitespace from string
 */
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

/**
 * Split CSV line handling comma delimiters
 */
vector<string> splitCSVLine(const string& line) {
    vector<string> tokens;
    stringstream ss(line);
    string item;
    while (getline(ss, item, ',')) {
        tokens.push_back(trim(item));
    }
    return tokens;
}

/**
 * Load courses from file into the Binary Search Tree
 */
bool loadCourses(string csvPath, BinarySearchTree* bst) {
    ifstream file(csvPath.c_str());
    if (!file.is_open()) {
        cout << "Error: Could not open file " << csvPath << endl;
        return false;
    }

    vector<Course> courseList;
    string line;

    // Read and parse file
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        vector<string> tokens = splitCSVLine(line);

        // Validation: each line must have at least course number and title
        if (tokens.size() < 2) {
            cout << "Data format error in line: " << line << endl;
            file.close();
            return false;
        }

        string number = tokens[0];
        string title = tokens[1];
        vector<string> prereqs;

        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                prereqs.push_back(tokens[i]);
            }
        }

        courseList.push_back(Course(number, title, prereqs));
    }
    file.close();

    // Insert all courses into Binary Search Tree
    for (size_t i = 0; i < courseList.size(); ++i) {
        bst->Insert(courseList[i]);
    }

    cout << "Data successfully loaded." << endl;
    return true;
}

/**
 * Display individual course information and prerequisites
 */
void displayCourseInfo(BinarySearchTree* bst, string courseNumber) {
    string searchKey = toUpperCase(trim(courseNumber));
    Course course = bst->Search(searchKey);

    if (course.courseNumber.empty()) {
        cout << "Course " << courseNumber << " not found." << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.courseTitle << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    } else {
        cout << "Prerequisites: ";
        for (size_t i = 0; i < course.prerequisites.size(); ++i) {
            cout << course.prerequisites[i];
            if (i < course.prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

//============================================================================
// Main execution function
//============================================================================
int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    string csvPath = "";
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << endl;
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        string input;
        if (!getline(cin, input)) {
            break;
        }

        input = trim(input);

        // Validate input is an integer
        stringstream ss(input);
        if (!(ss >> choice) || !(ss.eof())) {
            cout << input << " is not a valid option." << endl;
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "Enter the file name to load: ";
                getline(cin, csvPath);
                csvPath = trim(csvPath);

                // Default filename if user presses Enter
                if (csvPath.empty()) {
                    csvPath = "CS 300 ABCU_Advising_Program_Input.csv";
                }

                // Clean up previous tree if any
                delete bst;
                bst = new BinarySearchTree();

                loadCourses(csvPath, bst);
                break;
            }

            case 2: {
                if (bst->IsEmpty()) {
                    cout << "Please load the data structure first (Option 1)." << endl;
                } else {
                    cout << "Here is a sample schedule:" << endl;
                    cout << endl;
                    bst->InOrder();
                }
                break;
            }

            case 3: {
                if (bst->IsEmpty()) {
                    cout << "Please load the data structure first (Option 1)." << endl;
                } else {
                    string targetCourse;
                    cout << "What course do you want to know about? ";
                    getline(cin, targetCourse);
                    displayCourseInfo(bst, targetCourse);
                }
                break;
            }

            case 9:
                cout << "Thank you for using the course planner!" << endl;
                break;

            default:
                cout << choice << " is not a valid option." << endl;
                break;
        }
    }

    delete bst;
    return 0;
}
