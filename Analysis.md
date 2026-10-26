## P1

A max-heap needs two things: every parent must be greater than or equal to its children, and the tree must be complete (filled left to right, except possibly the last level).

| Heap | Heap condition | Complete tree | Valid? | Why? |
|---|---|---|---|---|
| A | Yes | Yes | Yes | 90 is above 70 and 80, and the other parents are also larger than their children. The last level fills left to right. |
| B | Yes | No | No | The values are ordered correctly by parent, but 70 has a right child (40) without a left child. That leaves a gap. |
| C | No | Yes | No | 95 is a child of 90, and 95 > 90. That breaks the max-heap condition. |

## P2

1. It is a valid max-heap because 100 is larger than 80 and 70, 80 is larger than 20 and 60, and 70 is larger than 50 and 40. All levels are full.
2. It is not a BST because a BST puts smaller values on the left and larger values on the right. This tree does not follow that rule. For example, 80 is to the left of 100.
3. No. For 40, I cannot tell which side to follow just from looking at 100. A heap only tells me that the children are smaller.
4. Searching for a random value is generally **O(N)** because I might have to check almost every node.
5. I can get the largest value, **100**, immediately from the root.

## P3

Reading the tree one level at a time, from left to right, gives:

[90, 70, 80, 20, 40, 60, 50]

| Index | Value |
|---|---|
| 0 | 90 |
| 1 | 70 |
| 2 | 80 |
| 3 | 20 |
| 4 | 40 |
| 5 | 60 |
| 6 | 50 |

The formulas are: parent (i - 1) / 2, left child 2 * i + 1, right child 2 * i + 2. The parent formula uses integer division. A child only exists if its index is less than 7 here.

| Index | Parent index | Left child index | Right child index |
|---|---|---|---|
| 1 | 0 | 3 | 4 |
| 2 | 0 | 5 | 6 |
| 4 | 1 | None (9 is out of range) | None (10 is out of range) |
| 5 | 2 | None (11 is out of range) | None (12 is out of range) |

For example, index 2 has parent (2 - 1) / 2 = 0, left child 2(2) + 1 = 5, and right child 2(2) + 2 = 6.

## P4

The last node is always the last element of the vector, at index size - 1. A new value first goes at the end, which is the next open position in a complete tree. Removing that last element also keeps the tree complete because it removes the rightmost node on the bottom level. With linked nodes, I would need another way to find that exact last position, instead of just using the end of an array.

## P5

My MaxHeap class is in [binary_heaps.cpp](binary_heaps.cpp). It uses a private vector<int> and the required index, trickle-up, trickle-down, insert, maximum, remove, size, empty, and display functions. I did not use std::priority_queue.

## P6

```cpp
int parentIndex(int index) const { return (index - 1) / 2; }
int leftChildIndex(int index) const { return 2 * index + 1; }
int rightChildIndex(int index) const { return 2 * index + 2; }
```

1. The root is at index 0 and has no parent. I only call the parent calculation when index > 0.
2. I check childIndex < size() before trying to access a child.
3. These formulas work because the array stores every level in order with no gaps. The left and right positions can be calculated directly.

## P7

I append the new value with push_back() and use trickleUp() to compare it to its parent. If it is bigger, I swap them and keep going.

Starting array: [90, 70, 80, 20, 40, 60, 50]

Insert 85 at index 7: [90, 70, 80, 20, 40, 60, 50, 85]

| Current index | Parent index | Current value | Parent value | Action |
|---|---|---|---|---|
| 7 | 3 | 85 | 20 | Swap 85 and 20 |
| 3 | 1 | 85 | 70 | Swap 85 and 70 |
| 1 | 0 | 85 | 90 | Stop, because 85 < 90 |

Final array: [90, 85, 80, 70, 40, 60, 50, 20]

```text
          90
        /    \
      85      80
     /  \    /  \
    70  40  60  50
   /
  20
```

The new value has to go at the end first so the tree stays complete. After that, swapping it with its parent fixes the ordering without leaving gaps.

## P8

My maximum() function returns heap[0]. Reading it is **O(1)** because I already know the index. Removing it is **O(log N)** because I may need to move the replacement down several levels. If the heap is empty, my function throws an out_of_range exception so it does not try to read a missing element.

## P9

My removeMax() returns false if the heap is empty. If there is only one value, it removes it. Otherwise, it copies the last value to index 0, removes the last array position, and calls trickleDown(0) to fix the heap. It returns true when something was removed.

## P10

Start: [100, 88, 75, 60, 70, 40, 50, 20, 30]

After removing 100, I move the last value (30) to the root and remove its old position:

[30, 88, 75, 60, 70, 40, 50, 20]

| Current index | Left child | Right child | Larger child | Action |
|---|---|---|---|---|
| 0 (30) | 1 (88) | 2 (75) | 1 (88) | Swap 30 and 88 |
| 1 (30) | 3 (60) | 4 (70) | 4 (70) | Swap 30 and 70 |
| 4 (30) | None | None | None | Stop, no children |

Final array: [88, 70, 75, 60, 30, 40, 50, 20]

```text
          88
        /    \
      70      75
     /  \    /  \
    60  30  40  50
   /
  20
```

## P11

1. I should pick **90**, since it is larger than 70.
2. If I swapped 20 with 70 instead, 70 would become the parent of 90. That still breaks the max-heap rule.
3. Choosing 90 puts the biggest of the three values on top. The parent is then larger than both children, so the heap condition is restored at that spot.

## P12

If a node only has a left child, I compare against that one child and swap if the child is larger. I do not try to access a right child that is not there. If the node has no children, the loop stops because it is already at a leaf. My trickleDown() checks the left index before entering the loop, then only compares the right child if it exists.

## P13

The main() function in [main.cpp](main.cpp) tests an empty heap, inserting the first value, inserting several more values, an 85 insertion that swaps up twice, reading the maximum, removing the maximum, and a separate deletion that swaps down twice. It also removes a single value and tries removing from an empty heap.

Some important expected results:

```text
Starting with an empty heap: []
Empty? yes
Try removing from empty heap: nothing to remove
Empty maximum check: Cannot read maximum from an empty heap
Insert 90 into empty heap: [90]
Remove the only value: removed
[]
Insert 85 (moves up more than once): [90, 85, 80, 70, 40, 60, 50, 20]
Maximum: 90
Remove maximum: [85, 70, 80, 20, 40, 60, 50]
Before: [100, 88, 75, 60, 70, 40, 50, 20, 30]
After removing 100: [88, 70, 75, 60, 30, 40, 50, 20]
```

The program also prints the array after every insertion and after each remaining removal, so I can see the heap changing.

## P14

| Operation | Big-O | Explanation |
|---|---|---|
| Read maximum | O(1) | The largest value is always at index 0. |
| Insert | O(log N) | In the worst case, the new value moves up one level at a time, and a complete tree has about log N levels. |
| Remove maximum | O(log N) | The new root may move down through the height of the tree. |
| Search for arbitrary value | O(N) | There is no left-versus-right search rule for a random value, so I may need to check every element. |
| Access last node in array | O(1) | I can directly access heap[size - 1]. |

## P15

| Operation | Ordered array | Binary heap |
|---|---|---|
| Insertion | O(N) | O(log N) |
| Remove highest priority | O(1) | O(log N) |

The ordered array removes the highest priority faster, but insertion is slower because values have to stay sorted. A heap does not sort everything. It only keeps the largest value at the top, so insertion and removal are both O(log N). For a priority queue that gets new tasks often, that is a good tradeoff.

## P16

The priorities are A = 4, B = 9, C = 2, D = 7, and E = 10. I insert them in that order.

| Insert | Heap array after insertion |
|---|---|
| A (4) | [4] |
| B (9) | [9, 4] |
| C (2) | [9, 4, 2] |
| D (7) | [9, 7, 2, 4] |
| E (10) | [10, 9, 2, 4, 7] |

Final heap:

```text
        E:10
       /    \
     B:9    C:2
    /   \
  A:4   D:7
```

**Task E** goes first because it has priority 10. To remove it, I move D (7) to the root and trickle down. It swaps with B (9), giving `[9, 7, 2, 4]`.

```text
       B:9
      /   \
    D:7   C:2
   /
 A:4
```

**Task B** goes next because 9 is now the highest priority. A heap works well here because the next task is always at the root, and adding or removing tasks does not require sorting the whole list.

## A/R

A heap has to be complete so there are no missing positions in the middle of the array representation. It is different from a BST because a heap only compares parents to children, not everything on the left against everything on the right. That is why searching for any random value can take O(N), but finding the maximum is O(1) since it is always at the root.

In my code, insertion starts at the end to keep the complete-tree shape, then trickleUp() fixes the order. Deletion moves the last value to the root because that also keeps the shape complete, then trickleDown() fixes the order by choosing the larger child. The insertion and removal operations are O(log N) because they only need to move through the height of the tree, not through every value. This is useful for a priority queue because I care about getting the highest priority task next, not keeping every single value fully sorted.