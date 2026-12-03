/**
 * @file    graph_rep.h
 * @brief   Graph structure common structures.
 */
#if !defined(DATA_STRUCTS_GRAPH_REP_H)
#define DATA_STRUCTS_GRAPH_REP_H

#include <stddef.h>  /* size_t    */
#include <stdint.h>  /* INT16_MAX */

/**
 * @brief Number of a graph vertex.
 *
 * A graph with `n` vertices numbers them from `0` to `n - 1`.
 */
typedef size_t vertex;

/**
 * @brief One edge, stored in the graph `edge_list` of the vertex it starts from.
 *
 * The graph allocates these records and owns them.
 */
typedef struct {
  int16_t weight;         /*!< Edge weight, greater than `0` and less than
                               `UNUSED_WEIGHT`. */
  vertex vertex_number;   /*!< Vertex at the other end of the edge. */
} edge_data_t;

/**
 * @brief Weight that means "not reachable".
 *
 * `Graph_add_edge` accepts only smaller weights, so no stored edge has this value.
 * @hideinitializer
 */
#define UNUSED_WEIGHT (INT16_MAX)

/**
 * @brief Kind of graph, chosen when it is created.
 */
typedef enum {
  GRAPH_DIRECTED,    /*!< An edge goes from the first vertex to the second only. */
  GRAPH_UNDIRECTED   /*!< An edge goes both ways and is stored at both ends. */
} graph_type_et;

#endif  /* DATA_STRUCTS_GRAPH_REP_H */
