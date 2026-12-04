#pragma once
#include <algorithm>
#include <map>
#include <set>
#include <vector>
#include <iterator>
#include <stdexcept>
#include <ostream>
#include <utility>
#include <memory>
/** Directed adjacency-list graph. Iterators are read-only snapshots; mutation invalidates them logically. */
template<class T>
class DirectedGraph {
public:
    using value_type = T;
    using edge_type = std::pair<T,T>;
    using size_type = std::size_t;
    template<class V> class Iterator {
        std::shared_ptr<const std::vector<V>> values;
        size_type index = 0;
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = V;
        using difference_type = std::ptrdiff_t;
        using pointer = const V*;
        using reference = const V&;
        Iterator() = default;
        Iterator(std::shared_ptr<const std::vector<V>> data,size_type position):values(std::move(data)),index(position){}
        reference operator*() const { return values->at(index); }
        pointer operator->() const { return &**this; }
        Iterator& operator++(){ ++index; return *this; }
        Iterator operator++(int){ auto old=*this; ++*this; return old; }
        Iterator& operator--(){ --index; return *this; }
        Iterator operator--(int){ auto old=*this; --*this; return old; }
        bool operator==(const Iterator& other) const {
            return index == other.index && values == other.values;
        }
        bool operator!=(const Iterator& other) const { return !(*this==other); }
    };
    template<class V> class Range {
        std::shared_ptr<const std::vector<V>> data;
    public:
        explicit Range(std::vector<V> values):data(std::make_shared<const std::vector<V>>(std::move(values))){}
        using iterator = Iterator<V>;
        using const_iterator = iterator;
        iterator begin() const { return {data,0}; }
        iterator end() const { return {data,data->size()}; }
        const_iterator cbegin() const { return begin(); }
        const_iterator cend() const { return end(); }
        auto rbegin() const { return std::make_reverse_iterator(end()); }
        auto rend() const { return std::make_reverse_iterator(begin()); }
        auto crbegin() const { return rbegin(); }
        auto crend() const { return rend(); }
    };
    using vertex_iterator = Iterator<T>;
    using edge_iterator = Iterator<edge_type>;
private:
    std::map<T,std::set<T>> adjacency;
    void requireVertex(const T& vertex) const {
        if (!containsVertex(vertex)) throw std::out_of_range("Vertex not found");
    }
public:
    DirectedGraph() = default;
    DirectedGraph(const DirectedGraph&) = default;
    DirectedGraph& operator=(const DirectedGraph&) = default;
    ~DirectedGraph() = default;
    bool empty() const { return adjacency.empty(); }
    void clear() { adjacency.clear(); }
    bool containsVertex(const T& vertex) const { return adjacency.count(vertex)!=0; }
    bool containsEdge(const T& from,const T& to) const {
        auto found=adjacency.find(from);
        return found!=adjacency.end() && found->second.count(to)!=0;
    }
    size_type vertexCount() const { return adjacency.size(); }
    size_type edgeCount() const {
        size_type count=0;
        for(const auto& entry:adjacency) count+=entry.second.size();
        return count;
    }
    size_type outDegree(const T& vertex) const { requireVertex(vertex); return adjacency.at(vertex).size(); }
    size_type inDegree(const T& vertex) const {
        requireVertex(vertex);
        size_type count=0;
        for(const auto& entry:adjacency) count+=entry.second.count(vertex);
        return count;
    }
    size_type vertexDegree(const T& vertex) const { return inDegree(vertex)+outDegree(vertex); }
    size_type edgeDegree(const T& from,const T& to) const {
        if(!containsEdge(from,to)) throw std::out_of_range("Edge not found");
        size_type count = 0;
        for (const auto& edge : edges())
            if (edge.first==from || edge.second==from || edge.first==to || edge.second==to) ++count;
        return count - 1;
    }
    void addVertex(const T& vertex) {
        if(!adjacency.try_emplace(vertex).second) throw std::invalid_argument("Duplicate vertex");
    }
    void addEdge(const T& from,const T& to) {
        requireVertex(from); requireVertex(to);
        if(!adjacency.at(from).insert(to).second) throw std::invalid_argument("Duplicate edge");
    }
    void removeVertex(const T& vertex) {
        requireVertex(vertex);
        adjacency.erase(vertex);
        for(auto& entry:adjacency) entry.second.erase(vertex);
    }
    void removeEdge(const T& from,const T& to) {
        if(!containsEdge(from,to)) throw std::out_of_range("Edge not found");
        adjacency.at(from).erase(to);
    }
    void removeVertex(vertex_iterator position) { removeVertex(*position); }
    void removeEdge(edge_iterator position) { removeEdge(position->first, position->second); }
    Range<T> vertices() const {
        std::vector<T> result;
        for(const auto& entry:adjacency) result.push_back(entry.first);
        return Range<T>(std::move(result));
    }
    Range<edge_type> edges() const {
        std::vector<edge_type> result;
        for(const auto& entry:adjacency)
            for(const auto& target:entry.second) result.emplace_back(entry.first,target);
        return Range<edge_type>(std::move(result));
    }
    Range<edge_type> incidentEdges(const T& vertex) const {
        requireVertex(vertex);
        std::vector<edge_type> result;
        for(const auto& edge:edges())
            if(edge.first==vertex || edge.second==vertex) result.push_back(edge);
        return Range<edge_type>(std::move(result));
    }
    Range<T> adjacentVertices(const T& vertex) const {
        requireVertex(vertex);
        const auto& targets=adjacency.at(vertex);
        return Range<T>(std::vector<T>(targets.begin(),targets.end()));
    }
    bool operator==(const DirectedGraph& other) const { return adjacency==other.adjacency; }
    bool operator!=(const DirectedGraph& other) const { return !(*this==other); }
    bool operator<(const DirectedGraph& other) const { return adjacency<other.adjacency; }
    bool operator>(const DirectedGraph& other) const { return other<*this; }
    bool operator<=(const DirectedGraph& other) const { return !(other<*this); }
    bool operator>=(const DirectedGraph& other) const { return !(*this<other); }
    friend std::ostream& operator<<(std::ostream& out,const DirectedGraph& graph) {
        auto vertices=graph.vertices(); auto edges=graph.edges();
        out<<"Vertices: ";
        std::for_each(vertices.begin(),vertices.end(),[&](const T& vertex){out<<vertex<<" ";});
        out<<"\nEdges: ";
        std::for_each(edges.begin(),edges.end(),[&](const edge_type& edge){out<<edge.first<<" -> "<<edge.second<<"; ";});
        return out;
    }
};
