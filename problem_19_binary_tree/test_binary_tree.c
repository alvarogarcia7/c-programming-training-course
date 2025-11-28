#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct tree_node {
// TODO: implement this
} tree_node;

tree_node* add(tree_node *root, int value);
tree_node* search(tree_node *root, int value);
void print_inorder(tree_node *root);
int max(tree_node *root);
int min(tree_node *root);
void free_tree(tree_node *root);

// todo: implement these functions above

void test_add() {
    printf("Testing add...\n");

    // Test 1: Add to empty tree
    tree_node *root = NULL;
    root = add(root, 50);
    assert(root != NULL);
    assert(root->value == 50);
    assert(root->left == NULL);
    assert(root->right == NULL);
    printf("  ✓ Add to empty tree test passed\n");

    // Test 2: Add values maintaining BST property
    root = add(root, 30);
    root = add(root, 70);
    assert(root->left->value == 30);
    assert(root->right->value == 70);
    printf("  ✓ Add with BST property test passed\n");

    // Test 3: Add more complex tree
    root = add(root, 20);
    root = add(root, 40);
    root = add(root, 60);
    root = add(root, 80);
    assert(root->left->left->value == 20);
    assert(root->left->right->value == 40);
    assert(root->right->left->value == 60);
    assert(root->right->right->value == 80);
    printf("  ✓ Complex tree structure test passed\n");

    // Test 4: Add duplicate values
    root = add(root, 50);  // Add duplicate root
    assert(root->right->left->left != NULL);  // Should go right then left
    printf("  ✓ Duplicate values test passed\n");

    free_tree(root);
    printf("All add tests passed!\n\n");
}

void test_search() {
    printf("Testing search...\n");

    // Test 1: Search in empty tree
    tree_node *root = NULL;
    tree_node *result = search(root, 50);
    assert(result == NULL);
    printf("  ✓ Search empty tree test passed\n");

    // Test 2: Search for root
    root = add(root, 50);
    result = search(root, 50);
    assert(result != NULL);
    assert(result->value == 50);
    printf("  ✓ Search for root test passed\n");

    // Test 3: Search for values in subtrees
    root = add(root, 30);
    root = add(root, 70);
    root = add(root, 20);
    root = add(root, 40);
    root = add(root, 60);
    root = add(root, 80);

    result = search(root, 20);
    assert(result != NULL && result->value == 20);
    printf("  ✓ Search left subtree test passed\n");

    result = search(root, 80);
    assert(result != NULL && result->value == 80);
    printf("  ✓ Search right subtree test passed\n");

    // Test 4: Search for non-existent value
    result = search(root, 100);
    assert(result == NULL);
    printf("  ✓ Search non-existent value test passed\n");

    // Test 5: Search for intermediate value
    result = search(root, 40);
    assert(result != NULL && result->value == 40);
    printf("  ✓ Search intermediate value test passed\n");

    free_tree(root);
    printf("All search tests passed!\n\n");
}

void test_print_inorder() {
    printf("Testing print_inorder...\n");

    // Test 1: Print empty tree (should print nothing)
    printf("  Empty tree: ");
    tree_node *root = NULL;
    print_inorder(root);
    printf("\n");
    printf("  ✓ Empty tree test passed\n");

    // Test 2: Print single node
    root = add(root, 50);
    printf("  Single node: ");
    print_inorder(root);
    printf("\n");
    printf("  ✓ Single node test passed\n");

    // Test 3: Print balanced tree (in-order should be sorted)
    root = add(root, 30);
    root = add(root, 70);
    root = add(root, 20);
    root = add(root, 40);
    root = add(root, 60);
    root = add(root, 80);
    printf("  Balanced tree: ");
    print_inorder(root);
    printf("\n");
    printf("  ✓ Balanced tree test passed (verify output is sorted)\n");

    // Test 4: Print skewed tree (left heavy)
    free_tree(root);
    root = NULL;
    root = add(root, 50);
    root = add(root, 40);
    root = add(root, 30);
    root = add(root, 20);
    printf("  Left-skewed tree: ");
    print_inorder(root);
    printf("\n");
    printf("  ✓ Left-skewed tree test passed\n");

    free_tree(root);
    printf("All print_inorder tests passed!\n\n");
}

void test_max() {
    printf("Testing max...\n");

    // Test 1: Max of empty tree
    tree_node *root = NULL;
    int result = max(root);
    assert(result == -1);
    printf("  ✓ Max of empty tree test passed\n");

    // Test 2: Max of single node
    root = add(root, 50);
    result = max(root);
    assert(result == 50);
    printf("  ✓ Max of single node test passed\n");

    // Test 3: Max of tree with values
    root = add(root, 30);
    root = add(root, 70);
    root = add(root, 20);
    root = add(root, 40);
    root = add(root, 60);
    root = add(root, 80);
    result = max(root);
    assert(result == 80);
    printf("  ✓ Max of balanced tree test passed\n");

    // Test 4: Max of left-skewed tree
    free_tree(root);
    root = NULL;
    root = add(root, 50);
    root = add(root, 40);
    root = add(root, 30);
    root = add(root, 20);
    result = max(root);
    assert(result == 50);
    printf("  ✓ Max of left-skewed tree test passed\n");

    // Test 5: Max of right-skewed tree
    free_tree(root);
    root = NULL;
    root = add(root, 20);
    root = add(root, 30);
    root = add(root, 40);
    root = add(root, 50);
    result = max(root);
    assert(result == 50);
    printf("  ✓ Max of right-skewed tree test passed\n");

    free_tree(root);
    printf("All max tests passed!\n\n");
}

void test_min() {
    printf("Testing min...\n");

    // Test 1: Min of empty tree
    tree_node *root = NULL;
    int result = min(root);
    assert(result == -1);
    printf("  ✓ Min of empty tree test passed\n");

    // Test 2: Min of single node
    root = add(root, 50);
    result = min(root);
    assert(result == 50);
    printf("  ✓ Min of single node test passed\n");

    // Test 3: Min of tree with values
    root = add(root, 30);
    root = add(root, 70);
    root = add(root, 20);
    root = add(root, 40);
    root = add(root, 60);
    root = add(root, 80);
    result = min(root);
    assert(result == 20);
    printf("  ✓ Min of balanced tree test passed\n");

    // Test 4: Min of left-skewed tree
    free_tree(root);
    root = NULL;
    root = add(root, 50);
    root = add(root, 40);
    root = add(root, 30);
    root = add(root, 20);
    result = min(root);
    assert(result == 20);
    printf("  ✓ Min of left-skewed tree test passed\n");

    // Test 5: Min of right-skewed tree
    free_tree(root);
    root = NULL;
    root = add(root, 20);
    root = add(root, 30);
    root = add(root, 40);
    root = add(root, 50);
    result = min(root);
    assert(result == 20);
    printf("  ✓ Min of right-skewed tree test passed\n");

    free_tree(root);
    printf("All min tests passed!\n\n");
}

void test_integration() {
    printf("Testing integration of all operations...\n");

    // Build a more complex tree
    tree_node *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    int num_values = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < num_values; i++) {
        root = add(root, values[i]);
    }

    // Test that all values can be found
    for (int i = 0; i < num_values; i++) {
        tree_node *found = search(root, values[i]);
        assert(found != NULL);
        assert(found->value == values[i]);
    }
    printf("  ✓ All values found in tree\n");

    // Test min and max
    assert(min(root) == 10);
    assert(max(root) == 80);
    printf("  ✓ Min and max correct\n");

    // Test that non-existent values are not found
    assert(search(root, 999) == NULL);
    assert(search(root, -999) == NULL);
    printf("  ✓ Non-existent values correctly return NULL\n");

    // Print in-order (should be sorted)
    printf("  In-order traversal: ");
    print_inorder(root);
    printf("\n");
    printf("  ✓ In-order traversal complete\n");

    free_tree(root);
    printf("All integration tests passed!\n\n");
}

int main() {
    printf("=== Binary Search Tree Tests ===\n\n");
    test_add();
    test_search();
    test_print_inorder();
    test_max();
    test_min();
    test_integration();
    printf("=== All tests passed! ===\n");
    return 0;
}
