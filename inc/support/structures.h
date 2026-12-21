#ifndef ASSEMBLER_STRUCTURES_H
#define ASSEMBLER_STRUCTURES_H

#include "pch.h"

// [ SCOPE ] -------------------------------------------------------------------+
// This file contains data structures required for assembler to function to the |
// bare minimum required by this project.                                       |
// -----------------------------------------------------------------------------+

// -----------------------------------------------------------------------------+
//  _    _      _          _   _    _    _                                      |
// | |  (_)_ _ | |_____ __| | | |  (_)__| |_        Single Node                 |
// | |__| | ' \| / / -_) _` | | |__| (_-<  _|       Doubly Node                 |
// |____|_|_||_|_\_\___\__,_| |____|_/__/\__|       Unitfied List Node          |
//                                                                              |
// -----------------------------------------------------------------------------+

// Singly Linked List
struct SinglyListNode {
    void* data;
    void* next;
};

// Doubly Linked List
struct DoublyListNode {
    void* data;
    void* next;
    void* prev;
};

// WARN: -----------------------------------------------------------------------+
// WARN: Using intermixing of singly and doubly linked list will cause memory   |
// WARN: leak, avoid using mixture, and make sure to dispose using delete_*     |
// WARN: -----------------------------------------------------------------------+

// alias/shorthand for list node types
typedef struct SinglyListNode SListNode;
typedef struct DoublyListNode DListNode;

// [ INFO ] --------------------------------------------------------------------+
// ListNode is actual structure that is allocated (preferebly on heap) and helps|
// in unifying doubly and sigly liked list.                                     |
//                                                                              |
// node_t:                                                                      |
//      NODE_SINGLY: underlying data is a singly linked list node.              |
//      NODE_DOUBLY: underlying data is a doubly linked list node.              |
// as:                                                                          |
//      .signly: use as singly node.                                            |
//      .doubly: use as doubly node.                                            |
// -----------------------------------------------------------------------------+

struct ListNode {
    enum {
        NODE_SINGLY,
        NODE_DOUBLY,
    } node_t;
    union {
        SListNode* singly;
        DListNode* doubly;
    } as;
};

// Associated helper functions for Linked List Nodes
struct ListNode* create_singly_node(void* value);
struct ListNode* create_doubly_node(void* value);
struct ListNode* traverse_next_or_null(struct ListNode* node);
struct ListNode* traverse_prev_or_null(struct ListNode* node);
bool attach_next_or_not(struct ListNode* node, struct ListNode* next);
bool attach_prev_or_not(struct ListNode* node, struct ListNode* prev);
struct ListNode* detach_next_or_null(struct ListNode* node);
struct ListNode* detach_prev_or_null(struct ListNode* node);
void delete_list_node(struct ListNode* node);


// -----------------------------------------------------------------------------+
//   _____              _  _         _                                          |
//  |_   _| _ ___ ___  | \| |___  __| |___ ___      BinNode                     |
//    | || '_/ -_) -_) | .` / _ \/ _` / -_|_-<      TerNode                     |
//    |_||_| \___\___| |_|\_\___/\__,_\___/__/      TreeNode                    |
//                                                                              |
// -----------------------------------------------------------------------------+

struct BinNode {
    void* data;
    void* l;    // left
    void* r;    // right
};

struct TerNode {
    void* data;
    void* l;    // left
    void* p;    // parent
    void* r;    // right
};

// [ INFO ] --------------------------------------------------------------------+
// TreeNode is the actual structure allocated (preferably on the heap) to unify |
// binary nodes and parent-linked ternary tree nodes.                           |
//                                                                              |
// node_t:                                                                      |
//      TREE_NODE_2: underlying data is a binary tree node (BinNode).           |
//      TREE_NODE_3: underlying data is a parent-linked node (TerNode).         |
// as:                                                                          |
//      .bin: use as a binary tree node.                                        |
//      .ter: use as a binary tree node with a parent pointer.                  |
// -----------------------------------------------------------------------------+

struct TreeNode {
    enum {
        TREE_NODE_2,
        TREE_NODE_3,
    } node_t;
    union {
        struct BinNode* bin;
        struct TerNode* ter;
    } as;
};

// Associated helper functions for Tree Nodes
struct TreeNode* create_bin_tree_node(void* data);
struct TreeNode* create_ter_tree_node(void* data);
struct TreeNode* traverse_l_or_null(struct TreeNode* node);
struct TreeNode* traverse_p_or_null(struct TreeNode* node);
struct TreeNode* traverse_r_or_null(struct TreeNode* node);
bool attach_l_or_not(struct TreeNode* node, struct TreeNode* l);
bool attach_r_or_not(struct TreeNode* node, struct TreeNode* r);
struct TreeNode* detach_l_or_null(struct TreeNode* node);
struct TreeNode* detach_r_or_null(struct TreeNode* node);
void delete_tree_node(struct TreeNode* node);

// Functions that are not possible
// bool attach_p_or_not(struct TreeNode* node, struct TreeNode* p);
// struct TreeNode* detach_p_or_null(struct TreeNode* node);

#endif
