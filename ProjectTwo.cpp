// =================================================================
// Name   :ProjectTwo
// Author :Yenika Rojas
// Course :CS300
// Date   :December 8, 2026
// Description:ABCU Advising Assistance Program using binary search tree
//==================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>

using namespace std;

//=================================================================
// Global definitons
//=================================================================

// Define a structure for course information
struct Course {
	string courseNumber;
	string courseName;
	vector<string> prerequisites;
};
// Internal structure for tree node
struct Node {
	Course course;
	Node* left;
	Node* right;

	// default constructor
	Node() {
		left = nullptr;
		right = nullptr;

	}
	// initialize with a course
	Node(Course aCourse) :
		Node() {
		course = aCourse;
	}
};
/**
* Define a class containing data numbers and methods to
* implement a binary search tree for course info
*/
class BinarySearchTree {

private:
	Node* root;

	void addNode(Node* node, Course course);
	void inOrder(Node* node);
	void deleteTree(Node* node);

public:
	BinarySearchTree();
	virtual ~BinarySearchTree();
	void InOrder();
	void Insert(Course course);
	Course search(string courseNumber);
	void Clear();

};
// default constructor
BinarySearchTree::BinarySearchTree() {
	// initialize housekeeping variables
	root = nullptr;
}
// destructor
BinarySearchTree::~BinarySearchTree() {
	// release allocate memory
	Clear();
}
// clear courses from tree
void BinarySearchTree::Clear() {
	deleteTree(root);
	root = nullptr;
}
// delete nodes and free memory use by tree
void BinarySearchTree::deleteTree(Node* node) {
	if (node != nullptr) {
		deleteTree(node->left);
		deleteTree(node->right);
		delete node;
	}
}
// insert a course into tree
void BinarySearchTree::Insert(Course course) {
	if (root == nullptr) {
		root = new Node(course);
	}
	else {
		addNode(root, course);
	}
}
// add a course into tree
	void BinarySearchTree::addNode(Node* node, Course course) {
// move to left if course number smaller
if (course.courseNumber < node->course.courseNumber) {
	if (node->left == nullptr) {
		node->left = new Node(course);
	}
	else {
		addNode(node->left, course);
	}
}
// move to right if course number larger
else if (course.courseNumber > node->course.courseNumber) {
	if (node->right == nullptr) {
		node->right = new Node(course);
	}
	else {
		addNode(node->right, course);
	}
}
}

// search a course by its course number
Course BinarySearchTree::search(string courseNumber) {
	// start at the root of the tree
	Node* current = root;

	// continue search until course is found
	while (current != nullptr) {

		// return course if match
		if (current->course.courseNumber == courseNumber) {
			return current->course;
		}

		// move to left child if course number is smaller
		if (courseNumber < current->course.courseNumber) {
			current = current->left;
		}
		else {
			// move to the right child
			current = current->right;
		}
	}

		// return an empty course if no match found
		Course course;
		return course;
	}

// traverse the tree in order
void BinarySearchTree::InOrder() {
	inOrder(root);
}

// display courses in alphanumeric order
void BinarySearchTree::inOrder(Node* node) {
	if (node != nullptr) {
		inOrder(node->left);

		std::cout << node->course.courseNumber << ", "
			<< node->course.courseName << endl;

		inOrder(node->right);
	}
}
//=================================================================
// Course data loading and validation
//=================================================================

// open abd validate course data file
bool loadCourses(string fileName, BinarySearchTree* bst) {

	// open the course data file
	ifstream file(fileName);

	// check if file opened
	if (!file.is_open()) {
		std::cout << "Error opening file." << endl;
		return false;
	}

	// create temp list to store course info and course numbers
	vector<Course> courseList;
	vector<string> courseNumbers;
	string line;


	// read each line from file
	while (getline(file, line)) {

		// skip empty lines
		if (line.empty()) {
			continue;
		}

		// seperate line into individual fields
		stringstream ss(line);
		vector<string> tokens;
		string token;

		// each field seperated by comma
		while (getline(ss, token, ',')) {
			tokens.push_back(token);
		}
		// check that course number and name are present
		if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
			std::cout << "Error: Invalid course format." << endl;
			return false;
		}
		// create a course object
		Course course;
		course.courseNumber = tokens[0];
		course.courseName = tokens[1];

		// store the prerequisites
		for (size_t i = 2; i < tokens.size(); ++i) {
			if (!tokens[i].empty()) {
				course.prerequisites.push_back(tokens[i]);
			}
		}
		// store the course and course number in temp lists
		courseList.push_back(course);
		courseNumbers.push_back(course.courseNumber);
	}
	// validate prerequisites 
	for (Course course : courseList) {

		for (string prerequisite : course.prerequisites) {

			// check if prerequisite exists in the course list
			if (find(courseNumbers.begin(), courseNumbers.end(),
				prerequisite) == courseNumbers.end()) {

				std::cout << "Error: Invalid prerequisite." << endl;
				return false;
			}
		}
	}
	// close the course data file
	file.close();

	// check if the file contained any courses
	if (courseList.empty()) {
		std::cout << "Error: No courses found in file." << endl;
		return false;
	}
	// clear any previously loaded courses
	bst->Clear();

	// insert courses into binary tree
	for (Course course : courseList) {
		bst->Insert(course);
	}

	// return true when loaded succesfully 
	return true;
}
//=================================================================
// Display individual course information
//=================================================================

// search and display course info
void printCourse(BinarySearchTree* bst, string courseNumber) {

	// search for requested course
	Course course = bst->search(courseNumber);

	// check if course exists
	if (course.courseNumber.empty()) {
		std::cout << "Course not found." << endl;
		return;
	}

	// display the course number and name
	std::cout << course.courseNumber << ", "
		<< course.courseName << endl;

	// display prerequisites
	std::cout << "Prerequisites: ";

	if (course.prerequisites.empty()) {
		std::cout << "None" << endl;
	}
	else {
		for (string prerequisite : course.prerequisites) {
			Course prereq = bst->search(prerequisite);

			std::cout << prereq.courseNumber << ", "
				<< prereq.courseName << endl;
		}
	}

}
//=================================================================
// Main function and menu options
//=================================================================

int main() {

	// create binary search tree
	BinarySearchTree* bst = new BinarySearchTree();

	// Initialize variables
	bool dataLoaded = false;
	int choice = 0;
	string fileName;
	string courseNumber;

	std::cout << "Welcome to the course planner." << endl;

	// display menu until user choses exit
	while (choice != 9) {
		std::cout << endl;
		std::cout << "1. Load Data Structure." << endl;
		std::cout << "2. Print Course List." << endl;
		std::cout << "3. Print Course." << endl;
		std::cout << "9. Exit" << endl;
		std::cout << endl;
		std::cout << "What would you like to do? ";
		std::cin >> choice;



		// validate meny input
		if (std::cin.fail()) {
			if (std::cin.eof()) {
				break;
			}
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Invalid option. Please try again." << endl;
			continue;
		}
		switch (choice) {

			// option 1
		case 1:
			std::cout << "Enter the file name: ";
			getline(std::cin >> ws, fileName);

			if (loadCourses(fileName, bst)) {
				dataLoaded = true;
				std::cout << "Courses loaded succesfully." << endl;
			}
			else {
				std::cout << "Unable to load courses." << endl;
			}
			break;
			// option 2
		case 2:
			if (dataLoaded) {
				std::cout << "Here is a sample schedule." << endl;
				std::cout << endl;
				bst->InOrder();
			}
			else {
				std::cout << "Please load the course data first." << endl;
			}
			break;
			// option 3
		case 3:
			if (dataLoaded) {
				std::cout << "What course do you want to know about?" << endl;
				std::cin >> courseNumber;

				// convert course number to uppercase
				for (char& c : courseNumber) {
					c = toupper(c);
				}
				// display course info and prereq
				printCourse(bst, courseNumber);
			}
			else {
				std::cout << "Please load the course data first." << endl;
			}
			break;
			// option 9
		case 9:
			std::cout << "Thank you for using the course planner!" << endl;
			break;

			// handle invalid inputs
		default:
			std::cout << choice << " is not a valid option." << endl;
			break;
		}
	}
	delete bst;
	return 0;
}

