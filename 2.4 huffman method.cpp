#include <iostream>
using namespace std;

// Node structure for Huffman Tree
class Node {
public:
    char data;
    int freq;
    Node* left;
    Node* right;

    Node(char d, int f) {
        data = d;
        freq = f;
        left = right = NULL;
    }
};

// Function to print Huffman codes by traversing the tree
void printCodes(Node* root, string code) {
    if(root == NULL)
        return;

    // If leaf node — print character and its code
    if(root->left == NULL && root->right == NULL) {
        cout << root->data << " : " << code << endl;
    }

    printCodes(root->left,  code + "0");   // go left  → append "0"
    printCodes(root->right, code + "1");   // go right → append "1"
}

int main() {
    int n;
    cout << "Enter number of characters: ";
    cin >> n;

    Node* arr[100];  // array of node pointers

    // Input characters and their frequencies
    for(int i = 0; i < n; i++) {
        char ch;
        int f;
        cout << "Enter character: ";
        cin >> ch;
        cout << "Enter frequency: ";
        cin >> f;
        arr[i] = new Node(ch, f);
    }

    // Build Huffman Tree using Greedy + Linear Search
    while(n > 1) {
        // Find the two nodes with minimum frequency
        int min1 = 0, min2 = 1;
        if(arr[min2]->freq < arr[min1]->freq) {
            int temp = min1;
            min1 = min2;
            min2 = temp;
        }
        for(int i = 2; i < n; i++) {
            if(arr[i]->freq < arr[min1]->freq) {
                min2 = min1;
                min1 = i;
            }
            else if(arr[i]->freq < arr[min2]->freq) {
                min2 = i;
            }
        }

        // Create new internal node with combined frequency
        Node* newNode = new Node('#', arr[min1]->freq + arr[min2]->freq);
        newNode->left  = arr[min1];
        newNode->right = arr[min2];

        // Replace min1 with new node, remove min2
        arr[min1] = newNode;
        arr[min2] = arr[n-1];
        n--;
    }

    cout << "\nHuffman Codes:\n";
    printCodes(arr[0], "");
    return 0;
}

/*
=============================================================================
                   VIVA EXPLANATION - HUFFMAN CODING
=============================================================================

PROBLEM STATEMENT:
   Given a set of characters and their frequencies of occurrence, assign
   binary codes to each character such that:
   1. No code is a prefix of another (prefix-free property).
   2. More frequent characters get shorter codes.
   3. The total encoded length is minimized.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Greedy Algorithm
-----------------------------------------------------------------------------

--- WHY HUFFMAN CODING? ---

   In standard ASCII encoding, every character uses 8 bits regardless
   of how often it appears. Huffman coding uses VARIABLE-LENGTH codes:
   - Frequent characters → short codes (e.g., 1 or 2 bits)
   - Rare characters    → long codes  (e.g., 6 or 7 bits)
   This can compress data by 20–90% depending on character distribution.

--- GREEDY STRATEGY ---

   Always merge the TWO nodes with the LOWEST frequency first.
   This ensures high-frequency characters end up closer to the root
   (shorter codes) and low-frequency ones deeper (longer codes).

--- STEP-BY-STEP ALGORITHM ---

   Step 1: Create a leaf node for each character with its frequency.
           Put all nodes into a collection (here: array).

   Step 2: While more than 1 node remains:
      a. Find the two nodes with the MINIMUM frequency (min1, min2).
      b. Create a new INTERNAL node with:
         - freq = min1.freq + min2.freq
         - left child  = min1
         - right child = min2
         - data = '#' (not a real character)
      c. Remove min1 and min2 from the collection.
      d. Insert the new internal node.

   Step 3: The last remaining node is the ROOT of the Huffman Tree.

   Step 4: Traverse the tree to assign codes:
      - Going LEFT  adds a '0' to the code.
      - Going RIGHT adds a '1' to the code.
      - At a LEAF node, print the character and its accumulated code.

--- TRACE EXAMPLE ---

   Characters and frequencies: A=5, B=9, C=12, D=13, E=16, F=45

   Round 1: Min = A(5), B(9) → merge → Node1(14) [A=5(L), B=9(R)]
   Round 2: Min = C(12), D(13) → merge → Node2(25) [C=12(L), D=13(R)]
   Round 3: Min = Node1(14), E(16) → merge → Node3(30) [N1=14(L), E=16(R)]
   Round 4: Min = Node2(25), Node3(30) → merge → Node4(55) [N2(L), N3(R)]
   Round 5: Min = F(45), Node4(55) → merge → Root(100) [F(L), N4(R)]

   Huffman Codes:
   F → 0
   C → 100
   D → 101
   A → 1100
   B → 1101
   E → 111

   Total bits = 45*1 + 12*3 + 13*3 + 5*4 + 9*4 + 16*3 = 224 bits
   Fixed 3-bit encoding: 100*3 = 300 bits → 25% compression!

--- LEAF NODE DETECTION ---

   A node is a LEAF if both left and right children are NULL.
   Only leaf nodes represent actual characters; internal nodes
   (data='#') are just structural nodes for combining frequencies.

--- IMPLEMENTATION DETAIL: Finding Two Minimums ---

   This code uses LINEAR SEARCH to find min1 and min2 each iteration:
   1. Start by assuming min1=0, min2=1. Swap if arr[1] < arr[0].
   2. Scan remaining elements (i=2 to n-1):
      - If arr[i] < arr[min1]: promote min1 to min2, set min1=i
      - Else if arr[i] < arr[min2]: update min2=i
   This finds both minimums in one pass: O(n) per iteration.

   After merging, the new node takes the slot of min1,
   and the last element fills the slot of min2 (compacting the array).

--- COMPLEXITY ANALYSIS ---

   Implementation     | Time Complexity  | Notes
   -------------------|------------------|---------------------------
   This code (array)  | O(n²)            | n iterations × O(n) search
   With Min-Heap      | O(n log n)       | Priority queue / heap
   With sorted insert | O(n log n)       | Insert + extract = O(log n)

   Space Complexity: O(n) — for the n leaf nodes + up to n-1 internal nodes
                          = O(2n-1) = O(n) total tree nodes.

--- PROPERTIES OF HUFFMAN CODES ---

   1. Prefix-free: No code is a prefix of another → unambiguous decoding.
   2. Optimal: Gives minimum total weighted code length among all
      prefix-free codes for the given frequencies.
   3. The tree is always a FULL BINARY TREE (every internal node has 2 children).

--- KEY VIVA POINTS ---

Q: What is Huffman Coding used for?
A: Lossless data compression — used in ZIP files, JPEG images (partially),
   MP3 audio, and many communication protocols.

Q: What is the greedy choice in Huffman Coding?
A: Always combine the two nodes with the lowest frequencies. This ensures
   low-frequency characters get longer codes (placed deeper in the tree).

Q: What is a prefix-free code?
A: A code where no codeword is a prefix of another. This allows
   unambiguous decoding without separator characters. Huffman codes
   are always prefix-free because characters are only at leaf nodes.

Q: How do you decode a Huffman-encoded message?
A: Start at the root. Read bits one by one: 0 → go left, 1 → go right.
   When you reach a leaf node, output its character and return to root.

Q: Why does the greedy algorithm work here?
A: The optimality is proven by "exchange argument": if the two
   least-frequent nodes are not the deepest in any optimal tree,
   swapping them with the deepest nodes gives the same or better result.

Q: What is the time complexity using a min-heap (priority queue)?
A: O(n log n) — extracting min twice and inserting once per iteration
   costs O(log n), done n-1 times.

Q: What does '#' represent in the internal nodes?
A: A dummy character for structural nodes that combine two sub-trees.
   Only leaf nodes (with real characters) contribute to the output codes.

=============================================================================
*/
