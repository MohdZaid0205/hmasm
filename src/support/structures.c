#include "structures.h"

// -----------------------------------------------------------------------------+
//  _    _      _          _   _    _    _                                      |
// | |  (_)_ _ | |_____ __| | | |  (_)__| |_        Single Node                 |
// | |__| | ' \| / / -_) _` | | |__| (_-<  _|       Doubly Node                 |
// |____|_|_||_|_\_\___\__,_| |____|_/__/\__|       Unitfied List Node          |
//                                                                              |
// -----------------------------------------------------------------------------+


// create a singly linked list
struct ListNode* create_singly_node(void* value) {
    struct ListNode* node = malloc(sizeof(struct ListNode));
    node->node_t = NODE_SINGLY;
    node->as.singly->data = value;
    node->as.singly->next = NULL;
    return node;
}

// create a doubly linked list
struct ListNode* create_doubly_node(void* value) {
    struct ListNode* node = malloc(sizeof(struct ListNode));
    node->node_t = NODE_DOUBLY;
    node->as.doubly->data = value;
    node->as.doubly->next = NULL;
    node->as.doubly->prev = NULL;
    return node;
}

// traverse a linked list to next (if exists)
struct ListNode* traverse_next_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    switch (node->node_t) {
        case NODE_SINGLY:
            return (struct ListNode*) node->as.singly->next;
        case NODE_DOUBLY:
            return (struct ListNode*) node->as.doubly->next;
        default:
            return NULL;
    }
}

// traverse a linked lisnt to prev (if exists)
// WARN: forgetting previous and failing to delete will cause memory leak
struct ListNode* traverse_prev_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    switch (node->node_t) {
        case NODE_DOUBLY:
            return (struct ListNode*) node->as.doubly->prev;
        default:
            return NULL;
    }
}

// attach a new next node to a given node
// WARN: forgetting next and failing to delete will cause memory leak
// WARN: this overwrites the next node, make sure to detach next before attaching
bool attach_next_or_not(struct ListNode* node, struct ListNode* next) {
    if (node == NULL)
        return false;
    switch (node->node_t) {
        case NODE_SINGLY:
            if (node->as.singly->next == next)
                return true;
            node->as.singly->next = (void*) next;
            attach_prev_or_not(next, node);
            return true;
        case NODE_DOUBLY:
            if (node->as.doubly->next == next)
                return true;
            node->as.doubly->next = (void*) next;
            attach_prev_or_not(next, node);
            return true;
        default:
            return false;
    }
}

// attach a new previous node to given node
// WARN: forgetting previous and failing to delete will cause memory leak
// WARN: this overwrites the next node, make sure to detach next before attaching
bool attach_prev_or_not(struct ListNode* node, struct ListNode* prev) {
    if (node == NULL)
        return false;
    switch (node->node_t) {
        case NODE_SINGLY:
            attach_next_or_not(prev, node);
            return false;
        case NODE_DOUBLY:
            if (node->as.doubly->prev == prev)
                return true;
            node->as.doubly->prev = (void*) prev;
            attach_next_or_not(prev, node);
            return true;
        default:
            return false;
    }
}

// detach next (if possible)
struct ListNode* detach_next_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    struct ListNode* next;
    switch (node->node_t) {
        case NODE_SINGLY:
            next = node->as.singly->next;
            detach_prev_or_null(next);
            node->as.singly->next = NULL;
            return next;
        case NODE_DOUBLY:
            next = node->as.doubly->next;
            detach_prev_or_null(next);
            node->as.doubly->next = NULL;
            return next;
        default:
            return NULL;
    }
}

// detach previous (if possible)
// WARN: forgetting previous and failing to delete will cause memory leak
struct ListNode* detach_prev_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    struct ListNode* prev;
    switch (node->node_t) {
        case NODE_DOUBLY:
            prev = node->as.doubly->prev;
            detach_next_or_null(prev);
            node->as.doubly->prev = NULL;
            return prev;
        default:
            return NULL;
    }
}

// delete given node
// WARN: make sure to detach relavant nodes before deleting
void delete_list_node(struct ListNode *node) {
    if (node == NULL)
        return;
    struct ListNode* prev = detach_prev_or_null(node);
    struct ListNode* next = detach_next_or_null(node);
    free(node);
    delete_list_node(prev);
    delete_list_node(next);
}

// -----------------------------------------------------------------------------+
//   _____              _  _         _                                          |
//  |_   _| _ ___ ___  | \| |___  __| |___ ___      BinNode                     |
//    | || '_/ -_) -_) | .` / _ \/ _` / -_|_-<      TerNode                     |
//    |_||_| \___\___| |_|\_\___/\__,_\___/__/      TreeNode                    |
//                                                                              |
// -----------------------------------------------------------------------------+

// create new binary node
struct TreeNode* create_bin_tree_node(void* data) {
    struct TreeNode* node = malloc(sizeof(struct TreeNode));
    node->node_t = TREE_NODE_2;
    node->as.bin->data = data;
    node->as.bin->l = NULL;
    node->as.bin->r = NULL;
    return node;
}

// create new tertiary node
struct TreeNode* create_ter_tree_node(void* data) {
    struct TreeNode* node = malloc(sizeof(struct TreeNode));
    node->node_t = TREE_NODE_3;
    node->as.ter->data = data;
    node->as.ter->l = NULL;
    node->as.ter->p = NULL;
    node->as.ter->r = NULL;
    return node;
}

// traverse left of treenode if it exists
struct TreeNode* traverse_l_or_null(struct TreeNode* node) {
    if (node == NULL)
        return NULL;
    switch (node->node_t) {
        case TREE_NODE_2:
            return node->as.bin->l;
        case TREE_NODE_3:
            return node->as.ter->l;
        default:
            return NULL;
    }
}

// traverse right of treenode if it exists
struct TreeNode* traverse_r_or_null(struct TreeNode* node) {
    if (node == NULL)
        return NULL;
    switch (node->node_t) {
        case TREE_NODE_2:
            return node->as.bin->r;
        case TREE_NODE_3:
            return node->as.ter->r;
        default:
            return NULL;
    }
}

// traverse parent of treenode if it exists
struct TreeNode* traverse_p_or_null(struct TreeNode* node) {
    if (node == NULL)
        return NULL;
    switch (node->node_t) {
        case TREE_NODE_3:
            return node->as.ter->p;
        default:
            return NULL;
    }
}

// attach left or fail to attach left of treenode
// WARN: forgetting previous left of node after attaching (l) will cause mem leak
// WARN: to avoid memory leak, make sure to detach left befor attaching new
bool attach_l_or_not(struct TreeNode* node, struct TreeNode* l) {
    if (node == NULL)
        return false;

    switch (node->node_t) {
        case TREE_NODE_2:
            node->as.bin->l = l;
            break;
        case TREE_NODE_3:
            node->as.ter->l = l;
            break;
        default:
            break;
    }

    if (l == NULL)
        return true;

    switch (l->node_t) {
        case TREE_NODE_3:
            l->as.ter->p = node;
            break;
        default:
            break;
    }
    return true;
}

// attach right or fail to attach right of treenode
// WARN: forgetting previous right of node after attaching (r) will cause mem leak
// WARN: to avoid memory leak, make sure to detach right befor attaching new
bool attach_r_or_not(struct TreeNode* node, struct TreeNode* r) {
    if (node == NULL)
        return false;

    switch (node->node_t) {
        case TREE_NODE_2:
            node->as.bin->r = r;
            break;
        case TREE_NODE_3:
            node->as.ter->r = r;
            break;
        default:
            break;
    }

    if (r == NULL)
        return true;

    switch (r->node_t) {
        case TREE_NODE_3:
            r->as.ter->p = node;
            break;
        default:
            break;
    }
    return true;
}

// datach left of current node if it exists
struct TreeNode* detach_l_or_null(struct TreeNode* node) {
    if (node == NULL)
        return NULL;
    struct TreeNode* l;
    switch (node->node_t) {
        case TREE_NODE_2:
            l = node->as.bin->l;
            node->as.bin->l = NULL;
            break;
        case TREE_NODE_3:
            l = node->as.ter->l;
            node->as.ter->l = NULL;
            break;
        default:
            l = NULL;
            break;
    }
    switch (l->node_t) {
        case TREE_NODE_3:
            if (l->as.ter->p == node)
                l->as.ter->p = NULL;
            break;
        default:
            break;
    }
    return l;
}

// datach right of current node if it exists
struct TreeNode* detach_r_or_null(struct TreeNode* node) {
    if (node == NULL)
        return NULL;
    struct TreeNode* r;
    switch (node->node_t) {
        case TREE_NODE_2:
            r = node->as.bin->r;
            node->as.bin->r = NULL;
            break;
        case TREE_NODE_3:
            r = node->as.ter->r;
            node->as.ter->r = NULL;
            break;
        default:
            r = NULL;
            break;
    }
    switch (r->node_t) {
        case TREE_NODE_3:
            if (r->as.ter->p == node)
                r->as.ter->p = NULL;
            break;
        default:
            break;
    }
    return r;
}

// delete tree node from memory
// WARN: make sure to detach relavant nodes before deleting (cascade)
// WARN: only deletes the subtree below current node, not the parent
void delete_tree_node(struct TreeNode* node) {
    if (node == NULL)
        return;
    // struct TreeNode* p = traverse_p_or_null(node);
    // delete_tree_node(p);
    struct TreeNode* l = detach_l_or_null(node);
    struct TreeNode* r = detach_r_or_null(node);
    delete_tree_node(l);
    delete_tree_node(r);
    free(node);
}

