/**
 * @file pharmacy_management.c
 * @brief Pharmacy Management System using AVL Trees and Linked Lists in C.
 * @details Implements medication and supplier inventory tracking with dynamic
 *          AVL tree rebalancing, batch tracking via linked lists, and memory management.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEDICINE_NAME_LEN 100
#define SUPPLIER_NAME_LEN 100
#define SIZE 10

typedef enum { FAILURE = 0, SUCCESS = 1 } status_code;

// Struct for dynamic medicine batch linked list
typedef struct medicine_data {
    char medicine_name[MEDICINE_NAME_LEN];
    int batch;
    int quantity;
    int price;
    int expiry; // YYYYMMDD format
    int supplier_id;
    int reorder;
    int total_sales;
    struct medicine_data *next;
} med_data;

// Struct for Medication AVL Tree Node
typedef struct med_node {
    int medication_id;
    med_data *list;
    int height;
    struct med_node *left;
    struct med_node *right;
} med_node;

// Struct for unique medication linked list (Supplier relation)
typedef struct unique_medicine {
    int medication_id;
    struct unique_medicine *next;
} unique_node;

// Struct for Supplier AVL Tree Node
typedef struct supplier_data {
    int supplier_id;
    char supplier_name[SUPPLIER_NAME_LEN];
    int contact_number;
    int turnover;
    int supplier_unique_medicine;
    unique_node *un;
    int height;
    struct supplier_data *left;
    struct supplier_data *right;
} supplier_node;

// Global Analytics Tracker
supplier_node *array_top10[SIZE];

// Helper Utilities
int max_val(int a, int b) {
    return (a > b) ? a : b;
}

int get_med_height(med_node *node) {
    return (node == NULL) ? -1 : node->height;
}

int get_supplier_height(supplier_node *node) {
    return (node == NULL) ? -1 : node->height;
}

int get_med_balance(med_node *node) {
    return (node == NULL) ? 0 : get_med_height(node->left) - get_med_height(node->right);
}

int get_supplier_balance(supplier_node *node) {
    return (node == NULL) ? 0 : get_supplier_height(node->left) - get_supplier_height(node->right);
}

void update_med_height(med_node *node) {
    if (node != NULL) {
        node->height = 1 + max_val(get_med_height(node->left), get_med_height(node->right));
    }
}

void update_supplier_height(supplier_node *node) {
    if (node != NULL) {
        node->height = 1 + max_val(get_supplier_height(node->left), get_supplier_height(node->right));
    }
}

// AVL Rotations for Medication Tree
med_node *rotate_left_med(med_node *y) {
    med_node *x = y->right;
    med_node *T2 = x->left;

    x->left = y;
    y->right = T2;

    update_med_height(y);
    update_med_height(x);

    return x;
}

med_node *rotate_right_med(med_node *x) {
    med_node *y = x->left;
    med_node *T2 = y->right;

    y->right = x;
    x->left = T2;

    update_med_height(x);
    update_med_height(y);

    return y;
}

// AVL Rotations for Supplier Tree
supplier_node *rotate_left_sup(supplier_node *y) {
    supplier_node *x = y->right;
    supplier_node *T2 = x->left;

    x->left = y;
    y->right = T2;

    update_supplier_height(y);
    update_supplier_height(x);

    return x;
}

supplier_node *rotate_right_sup(supplier_node *x) {
    supplier_node *y = x->left;
    supplier_node *T2 = y->right;

    y->right = x;
    x->left = T2;

    update_supplier_height(x);
    update_supplier_height(y);

    return y;
}

// Node Constructors
med_node *create_med_node(int medication_id) {
    med_node *nptr = (med_node *)malloc(sizeof(med_node));
    if (nptr == NULL) {
        printf("[ERROR] Memory allocation failed for Medication Node.\n");
        return NULL;
    }
    nptr->medication_id = medication_id;
    nptr->list = NULL;
    nptr->height = 0;
    nptr->left = NULL;
    nptr->right = NULL;
    return nptr;
}

med_data *create_med_data(const char *name, int batch, int qty, int price, int expiry, int supplier_id, int reorder) {
    med_data *data = (med_data *)malloc(sizeof(med_data));
    if (data == NULL) {
        printf("[ERROR] Memory allocation failed for Medicine Data.\n");
        return NULL;
    }
    strncpy(data->medicine_name, name, MEDICINE_NAME_LEN - 1);
    data->medicine_name[MEDICINE_NAME_LEN - 1] = '\0';
    data->batch = batch;
    data->quantity = qty;
    data->price = price;
    data->expiry = expiry;
    data->supplier_id = supplier_id;
    data->reorder = reorder;
    data->total_sales = 0;
    data->next = NULL;
    return data;
}

supplier_node *create_sup_node(int supplier_id, const char supplier_name[], int contact_number) {
    supplier_node *nptr = (supplier_node *)malloc(sizeof(supplier_node));
    if (nptr == NULL) {
        printf("[ERROR] Memory allocation failed for Supplier Node.\n");
        return NULL;
    }
    nptr->supplier_id = supplier_id;
    strncpy(nptr->supplier_name, supplier_name, SUPPLIER_NAME_LEN - 1);
    nptr->supplier_name[SUPPLIER_NAME_LEN - 1] = '\0';
    nptr->contact_number = contact_number;
    nptr->turnover = 0;
    nptr->supplier_unique_medicine = 0;
    nptr->un = NULL;
    nptr->height = 0;
    nptr->left = NULL;
    nptr->right = NULL;
    return nptr;
}

unique_node *create_unique_node(int medication_id) {
    unique_node *nptr = (unique_node *)malloc(sizeof(unique_node));
    if (nptr == NULL) {
        printf("[ERROR] Memory allocation failed for Unique Node.\n");
        return NULL;
    }
    nptr->medication_id = medication_id;
    nptr->next = NULL;
    return nptr;
}

// Insertion Functions
med_node *insert_medication(med_node *root, int med_id, med_data *data) {
    if (root == NULL) {
        med_node *new_node = create_med_node(med_id);
        new_node->list = data;
        return new_node;
    }

    if (med_id < root->medication_id) {
        root->left = insert_medication(root->left, med_id, data);
    } else if (med_id > root->medication_id) {
        root->right = insert_medication(root->right, med_id, data);
    } else {
        // Medication ID exists: prepend or append batch to list
        data->next = root->list;
        root->list = data;
        return root;
    }

    update_med_height(root);
    int balance = get_med_balance(root);

    // Left Left
    if (balance > 1 && med_id < root->left->medication_id)
        return rotate_right_med(root);

    // Right Right
    if (balance < -1 && med_id > root->right->medication_id)
        return rotate_left_med(root);

    // Left Right
    if (balance > 1 && med_id > root->left->medication_id) {
        root->left = rotate_left_med(root->left);
        return rotate_right_med(root);
    }

    // Right Left
    if (balance < -1 && med_id < root->right->medication_id) {
        root->right = rotate_right_med(root->right);
        return rotate_left_med(root);
    }

    return root;
}

supplier_node *insert_supplier(supplier_node *root, int supplier_id, const char name[], int contact) {
    if (root == NULL) {
        return create_sup_node(supplier_id, name, contact);
    }

    if (supplier_id < root->supplier_id) {
        root->left = insert_supplier(root->left, supplier_id, name, contact);
    } else if (supplier_id > root->supplier_id) {
        root->right = insert_supplier(root->right, supplier_id, name, contact);
    } else {
        printf("[INFO] Supplier ID %d already exists.\n", supplier_id);
        return root;
    }

    update_supplier_height(root);
    int balance = get_supplier_balance(root);

    if (balance > 1 && supplier_id < root->left->supplier_id)
        return rotate_right_sup(root);

    if (balance < -1 && supplier_id > root->right->supplier_id)
        return rotate_left_sup(root);

    if (balance > 1 && supplier_id > root->left->supplier_id) {
        root->left = rotate_left_sup(root->left);
        return rotate_right_sup(root);
    }

    if (balance < -1 && supplier_id < root->right->supplier_id) {
        root->right = rotate_right_sup(root->right);
        return rotate_left_sup(root);
    }

    return root;
}

// Batch Deletion and Tree Rebalancing
med_node *delete_medication_batch(med_node *root, int medication_id, int batch) {
    if (root == NULL) return root;

    if (medication_id < root->medication_id) {
        root->left = delete_medication_batch(root->left, medication_id, batch);
    } else if (medication_id > root->medication_id) {
        root->right = delete_medication_batch(root->right, medication_id, batch);
    } else {
        med_data *curr = root->list;
        med_data *prev = NULL;

        while (curr != NULL && curr->batch != batch) {
            prev = curr;
            curr = curr->next;
        }

        if (curr != NULL) {
            if (prev == NULL) {
                root->list = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            printf("[SUCCESS] Deleted Batch %d for Medication ID %d.\n", batch, medication_id);
        } else {
            printf("[WARNING] Batch %d not found for Medication ID %d.\n", batch, medication_id);
        }

        if (root->list != NULL) return root;

        // Delete tree node if no batches remain
        if (root->left == NULL || root->right == NULL) {
            med_node *temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else {
                *root = *temp;
            }
            free(temp);
        } else {
            med_node *temp = root->right;
            while (temp->left != NULL) temp = temp->left;

            root->medication_id = temp->medication_id;
            root->list = temp->list;
            temp->list = NULL;

            root->right = delete_medication_batch(root->right, temp->medication_id, temp->list ? temp->list->batch : 0);
        }
    }

    if (root == NULL) return root;

    update_med_height(root);
    int balance = get_med_balance(root);

    if (balance > 1 && get_med_balance(root->left) >= 0)
        return rotate_right_med(root);

    if (balance > 1 && get_med_balance(root->left) < 0) {
        root->left = rotate_left_med(root->left);
        return rotate_right_med(root);
    }

    if (balance < -1 && get_med_balance(root->right) <= 0)
        return rotate_left_med(root);

    if (balance < -1 && get_med_balance(root->right) > 0) {
        root->right = rotate_right_med(root->right);
        return rotate_left_med(root);
    }

    return root;
}

// Display / Traversal Functions
void display_inorder_meds(med_node *root) {
    if (root != NULL) {
        display_inorder_meds(root->left);
        printf("\n[Medication ID: %d]\n", root->medication_id);
        med_data *curr = root->list;
        while (curr != NULL) {
            printf("  -> Name: %-15s | Batch: %-5d | Qty: %-4d | Price: $%-5d | Expiry: %d\n",
                   curr->medicine_name, curr->batch, curr->quantity, curr->price, curr->expiry);
            curr = curr->next;
        }
        display_inorder_meds(root->right);
    }
}

void display_inorder_suppliers(supplier_node *root) {
    if (root != NULL) {
        display_inorder_suppliers(root->left);
        printf("Supplier ID: %-5d | Name: %-20s | Contact: %-10d | Turnover: $%d\n",
               root->supplier_id, root->supplier_name, root->contact_number, root->turnover);
        display_inorder_suppliers(root->right);
    }
}

// Memory Cleanup Functions
void free_med_tree(med_node *root) {
    if (root != NULL) {
        free_med_tree(root->left);
        free_med_tree(root->right);
        med_data *curr = root->list;
        while (curr != NULL) {
            med_data *temp = curr;
            curr = curr->next;
            free(temp);
        }
        free(root);
    }
}

void free_supplier_tree(supplier_node *root) {
    if (root != NULL) {
        free_supplier_tree(root->left);
        free_supplier_tree(root->right);
        unique_node *curr = root->un;
        while (curr != NULL) {
            unique_node *temp = curr;
            curr = curr->next;
            free(temp);
        }
        free(root);
    }
}

// Demonstration Main Function
int main() {
    med_node *med_root = NULL;
    supplier_node *sup_root = NULL;

    printf("====================================================\n");
    printf("     PHARMACY MANAGEMENT SYSTEM (AVL DRIVEN)      \n");
    printf("====================================================\n\n");

    // Adding Suppliers
    printf("--> Adding Suppliers...\n");
    sup_root = insert_supplier(sup_root, 101, "PharmaCorp Ltd", 987654321);
    sup_root = insert_supplier(sup_root, 102, "BioHealth Inc", 912345678);
    sup_root = insert_supplier(sup_root, 103, "Apex Remedies", 955512345);

    printf("\n--- Supplier Inventory List ---\n");
    display_inorder_suppliers(sup_root);

    // Adding Medication Inventory
    printf("\n--> Inserting Medication Batches...\n");
    med_data *m1 = create_med_data("Paracetamol", 1001, 150, 5, 20261231, 101, 20);
    med_data *m2 = create_med_data("Paracetamol", 1002, 200, 5, 20270515, 101, 30);
    med_data *m3 = create_med_data("Amoxicillin", 2001, 80, 12, 20250910, 102, 15);
    med_data *m4 = create_med_data("Ibuprofen", 3001, 120, 8, 20260820, 103, 25);

    med_root = insert_medication(med_root, 501, m1);
    med_root = insert_medication(med_root, 501, m2); // Same Med ID, different batch
    med_root = insert_medication(med_root, 502, m3);
    med_root = insert_medication(med_root, 503, m4);

    printf("\n--- Initial Medication Inventory Tree ---");
    display_inorder_meds(med_root);

    // Deleting a specific batch
    printf("\n--> Executing Batch Deletion (Med ID: 501, Batch: 1001)...\n");
    med_root = delete_medication_batch(med_root, 501, 1001);

    printf("\n--- Medication Inventory After Batch Deletion ---");
    display_inorder_meds(med_root);

    // Cleanup memory
    free_med_tree(med_root);
    free_supplier_tree(sup_root);

    printf("\n====================================================\n");
    printf("   Memory freed successfully. Program terminated.   \n");
    printf("====================================================\n");

    return 0;
}
