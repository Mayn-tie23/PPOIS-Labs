#include <gtest/gtest.h>
#include "Sorting.h"
#include "DirectedGraph.h"
#include "Student.h"
#include <sstream>
TEST(Sorting, ArraysAndVectors){
    int array[]={4,-2,4,1}; insertionSort(array);
    EXPECT_TRUE(std::is_sorted(std::begin(array),std::end(array)));
    std::vector<int> values={4,-2,4,1}; countingSort(values);
    EXPECT_EQ(values,(std::vector<int>{-2,1,4,4}));
    countingSort(array); insertionSort(values);
    EXPECT_TRUE(std::is_sorted(values.begin(),values.end()));
    std::vector<int> empty; countingSort(empty); insertionSort(empty);
    std::vector<int> wide={0,2000000}; EXPECT_THROW(countingSort(wide),std::length_error);
}
TEST(Sorting, Objects){
    Student students[]={{"A",3},{"B",1},{"C",3}};
    countingSort(students,[](const Student& student){return student.mark;});
    EXPECT_EQ(students[0].name,"B"); EXPECT_EQ(students[1].name,"A");
    std::vector<Student> values(std::begin(students),std::end(students));
    insertionSort(values,[](const Student& a,const Student& b){return a.mark>b.mark;});
    EXPECT_EQ(values.front().mark,3);
}
TEST(Graph, Operations){
    DirectedGraph<int> graph;
    EXPECT_TRUE(graph.empty()); graph.addVertex(1); graph.addVertex(2);
    graph.addEdge(1,2); graph.addEdge(1,1);
    EXPECT_FALSE(graph.empty()); EXPECT_EQ(graph.vertexCount(),2);
    EXPECT_EQ(graph.edgeCount(),2); EXPECT_FALSE(graph.containsEdge(2,1));
    EXPECT_EQ(graph.inDegree(1),1); EXPECT_EQ(graph.outDegree(1),2);
    EXPECT_EQ(graph.vertexDegree(1),3); EXPECT_EQ(graph.edgeDegree(1,2),1);
    EXPECT_EQ(graph.edgeDegree(1,1),1);
    EXPECT_THROW(graph.addVertex(1),std::invalid_argument);
    EXPECT_THROW(graph.addEdge(1,2),std::invalid_argument);
    EXPECT_THROW(graph.addEdge(1,3),std::out_of_range);
    EXPECT_THROW(graph.removeVertex(3),std::out_of_range);
    EXPECT_THROW(graph.removeEdge(2,1),std::out_of_range);
    EXPECT_THROW(graph.edgeDegree(2,1),std::out_of_range);
    EXPECT_THROW(graph.vertexDegree(3),std::out_of_range);
    graph.removeVertex(1); EXPECT_EQ(graph.edgeCount(),0);
    graph.clear(); EXPECT_TRUE(graph.empty());
}
TEST(Graph, CopyComparison){
    DirectedGraph<int> graph; graph.addVertex(1);
    auto copy=graph; EXPECT_EQ(copy,graph); copy.addVertex(2);
    EXPECT_NE(copy,graph); EXPECT_LT(graph,copy); EXPECT_GT(copy,graph);
    EXPECT_LE(graph,copy); EXPECT_GE(copy,graph);
    graph=copy; EXPECT_EQ(graph,copy); EXPECT_LE(graph,copy); EXPECT_GE(graph,copy);
}
TEST(Graph, Iterators){
    DirectedGraph<int> graph; graph.addVertex(1); graph.addVertex(2); graph.addEdge(1,2);
    auto vertices=graph.vertices(); auto position=vertices.begin();
    EXPECT_EQ(*position++,1); EXPECT_EQ(*position,2); EXPECT_EQ(*position--,2);
    EXPECT_EQ(*position,1); EXPECT_EQ(*vertices.rbegin(),2);
    EXPECT_EQ(*vertices.crbegin(),2); EXPECT_EQ(*vertices.cbegin(),1);
    EXPECT_NE(vertices.cbegin(),vertices.cend()); EXPECT_NE(vertices.rbegin(),vertices.rend());
    EXPECT_NE(vertices.crbegin(),vertices.crend());
    auto edges=graph.edges(); EXPECT_EQ(edges.begin()->second,2);
    EXPECT_EQ(graph.incidentEdges(2).begin()->first,1);
    EXPECT_EQ(*graph.adjacentVertices(1).begin(),2);
   
    graph.removeEdge(edges.begin()); graph.removeVertex(vertices.begin());
    EXPECT_EQ(graph.vertexCount(),1); EXPECT_EQ(graph.edgeCount(),0);
}
TEST(Sorting, OtherTypes){
    std::vector<double> decimals={2.5,-1.2,2.5,0.1};
    countingSort(decimals); EXPECT_TRUE(std::is_sorted(decimals.begin(),decimals.end()));
    std::string words[]={"z","a","b"}; countingSort(words);
    EXPECT_TRUE(std::is_sorted(std::begin(words),std::end(words)));
}
