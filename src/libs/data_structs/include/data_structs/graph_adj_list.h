/**
 * @file    graph_adj_list.h
 * @brief   Graph structure represented using adjacency list.
 */
#if !defined(DATA_STRUCTS_GRAPH_ADJ_LIST_H)
#define DATA_STRUCTS_GRAPH_ADJ_LIST_H

#include <stddef.h>      /* size_t */
#include "graph_rep.h"
#include "list.h"
#include "lang/extend.h"

/**
 * @brief Graph descriptor.
 *
 * Holds the graph type, the number of vertices and one adjacency list per vertex.
 * The fields are private to `graph_adj_list.c`.
 */
typedef struct graph_descriptor graph_t;

/**
 * @brief Handle to a graph stored as adjacency lists.
 *
 * Vertices are numbered from `0` to `number_of_vertices - 1`. Clients use the handle
 * only through the `Graph_` functions.
 */
typedef graph_t* Graph_T;

/**
 * @brief One edge in an adjacency list.
 *
 * It is a list node whose `DATA` is an `edge_data_t*`, so read it as
 * `((edge_data_t*)DATA(p_edge))->weight`. The graph owns the node and the edge
 * record. Clients must not change or free them.
 */
typedef node_t edge_t;

/**
 * @brief    Initialize a graph structure.
 *
 * It is a checked run-time error for `number_of_vertices` to be zero.
 */
[[nodiscard]] extern Graph_T Graph_new(size_t number_of_vertices, graph_type_et type);

/**
 * Add an edge between `vertex1` and `vertex2` with given weight. If the graph
 * is undirected, place an identical edge between `vertex2` and
 * `vertex1`(mirror).
 */
extern void Graph_add_edge(Graph_T graph, vertex vertex1, vertex vertex2,
                           int16_t weight);

/**
 * Delete the edge from `vertex1` to `vertex2` and, if the graph is
 * undirected, its mirror. Return false if there is no such edge.
 */
extern bool Graph_delete_edge(Graph_T graph, vertex vertex1, vertex vertex2);

/**
 * Return TRUE if there is an edge from vertex1 to vertex2.
 */
extern bool Graph_is_adjacent(Graph_T graph, vertex vertex1, vertex vertex2);

/**
 * Return the number of vertices in `p_vertex_cnt_out` and the number of
 * edges in `p_edge_cnt_out`.
 */
extern void Graph_size(Graph_T graph, size_t* p_vertex_cnt_out, size_t* p_edge_cnt_out);

/**
 * Return all the edges out of `vertex_number` in turn. To start
 * `p_last_return` should be nullptr. In subsequent calls, it should be what
 * was returned in the previous call. When there are no more edges, nullptr is
 * returned.
 */
extern edge_t* Graph_edge_iterator(Graph_T graph, vertex vertex_number,
                                   const edge_t* p_last_return);

/**
 * Delete an entire graph by destroying the lists and then
 * deallocating edges list and the graph header.
 */
void Graph_destroy(Graph_T* p_graph, free_data_FN free_data_fn);

/**
 * @brief Delete an entire graph, including the edge records it allocated.
 *
 * Same as `Graph_destroy` with a `free_data_fn` that frees each `edge_data_t`
 * record. Unlike the `_free` functions of the other containers, it frees the data
 * too, because the graph allocates every edge record itself. Use it to delete a
 * graph unless you need to run extra code for each edge.
 *
 * @param[in,out] p_graph: Graph to delete. Must not be `nullptr`. `*p_graph` is set
 *                         to `nullptr`.
 */
void Graph_free(Graph_T* p_graph);

#endif  /* DATA_STRUCTS_GRAPH_ADJ_LIST_H */
