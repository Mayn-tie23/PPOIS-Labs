#include "Sorting.h"
#include "DirectedGraph.h"
#include "Student.h"
#include <iostream>
#include <string>
#include <limits>
#include <vector>
void sortingDemo(bool counting) {
    std::vector<int> numbers;
    int number;

    std::cout << "Enter integers, then a non-number to finish: ";

    while (std::cin >> number)
        numbers.push_back(number);

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (counting)
        countingSort(numbers);
    else
        insertionSort(numbers);

    for (int value : numbers)
        std::cout << value << " ";

    std::cout << "\n";

    Student students[] = { {"Alex", 80}, {"Sam", 60}, {"Kim", 90} };

    if (counting) {
        countingSort(students, [](const Student& student) {
            return student.mark;
            });
    }
    else {
        insertionSort(students, [](const Student& a, const Student& b) {
            return a.mark < b.mark;
            });
    }

    for (const auto& student : students)
        std::cout << student.name << ": " << student.mark << "\n";
}

void graphAction(DirectedGraph<std::string>& graph, int choice) {
    std::string first, second;

    if (choice == 7) {
        std::cout << graph << "\n";
        return;
    }

    if (choice == 10) {
        std::cout << graph.vertexCount() << " vertices, "
            << graph.edgeCount() << " edges\n";
        return;
    }

    if (choice == 11) {
        graph.clear();
        return;
    }

    std::cout << "Vertex: ";
    std::cin >> first;

    if (choice == 3)
        graph.addVertex(first);

    if (choice == 4)
        graph.removeVertex(first);

    if (choice == 8)
        std::cout << "Degree: " << graph.vertexDegree(first) << "\n";

    if (choice == 9) {
        for (const auto& vertex : graph.adjacentVertices(first))
            std::cout << vertex << " ";

        std::cout << "\n";
    }

    if (choice == 5 || choice == 6) {
        std::cout << "Target: ";
        std::cin >> second;

        if (choice == 5)
            graph.addEdge(first, second);
        else
            graph.removeEdge(first, second);
    }
}

int main() {
    DirectedGraph<std::string> graph;
    int choice;

    while (true) {
        std::cout << "\n1. Insertion sort\n"
            << "2. Counting sort\n"
            << "3. Add vertex\n"
            << "4. Remove vertex\n"
            << "5. Add edge\n"
            << "6. Remove edge\n"
            << "7. Display graph\n"
            << "8. Vertex degree\n"
            << "9. Adjacent vertices\n"
            << "10. Counts\n"
            << "11. Clear\n"
            << "0. Exit\n"
            << "Choice: ";

        if (!(std::cin >> choice) || choice == 0)
            break;

        try {
            if (choice == 1 || choice == 2)
                sortingDemo(choice == 2);
            else if (choice >= 3 && choice <= 11)
                graphAction(graph, choice);
            else
                std::cout << "Invalid choice\n";
        }
        catch (const std::exception& error) {
            std::cout << error.what() << "\n";
        }
    }

    return 0;
}