# Pharmacy Management System

A high-performance, in-memory **Pharmacy Management System** written in C. This project uses **AVL Trees** (Self-Balancing Binary Search Trees) integrated with dynamic **Linked Lists** to track medications, multi-batch inventories, and supplier metrics efficiently with $O(\log n)$ operations.

---

## 🌟 Key Features

- **AVL Tree Indexing:** Maintains balanced height across Medication IDs and Supplier IDs for optimal query times.
- **Multi-Batch Tracking:** Supports multiple batches per medication using embedded linked lists (`med_data`).
- **Dynamic Rebalancing:** Automatic Left (LL, LR) and Right (RR, RL) rotations during insertion and batch removal.
- **Supplier Relationship Management:** Tracks suppliers, turnover, and total unique medicine offerings.
- **Safe Memory Allocation:** Clean dynamic allocation and heap deallocation (`free_tree`) to eliminate memory leaks.

---

## 🏗️ Project Architecture

```
                       [Medication AVL Tree]
                                 |
                          (Medication ID)
                           /           \
               [Left Subtree]         [Right Subtree]
                     |
              (med_node: 501)
                     |
               [List Head] ---> (Batch 1001) ---> (Batch 1002) ---> NULL
```

---

## 🛠️ Build & Run Instructions

### Prerequisites
- GCC Compiler (`gcc`)
- Make Build Automation System

### Compilation & Execution

1. **Clone the Repository:**
   ```bash
   git clone https://github.com/your-username/pharmacy-management-system.git
   cd pharmacy-management-system
   ```

2. **Build using Makefile:**
   ```bash
   make
   ```

3. **Run the Application:**
   ```bash
   make run
   # OR directly:
   ./pharmacy_system
   ```

4. **Clean Build Files:**
   ```bash
   make clean
   ```

---

## 📊 Complexity Analysis

| Operation | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Search Medication** | $O(\log n)$ | $O(1)$ |
| **Insert Batch** | $O(\log n + k)$ | $O(1)$ |
| **Delete Batch** | $O(\log n + k)$ | $O(1)$ |
| **Inorder Traversal** | $O(n)$ | $O(\log n)$ |

*Where $n$ is the total number of unique medications and $k$ is the number of batches for a medication.*

---

## 📄 License
This project is licensed under the MIT License - see the `LICENSE` file for details.
