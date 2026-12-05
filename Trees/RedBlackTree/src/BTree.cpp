#include <cassert>
#include <string>
#include "RedBlackTree.hpp"
#include "BTree.hpp"




BTreeNode *CreateBTree() {
    BTreeNode *pNode = new BTreeNode;
    
    for (long i = 0; i < NUM_OF_KEYS; i++) {
        pNode->keys[i] = 0;
    }

    for (long i = 0; i < NUM_OF_CHILDREN; i++) {
        pNode->children[i] = nullptr;        
    }

    pNode->nk = 0;

    pNode->leaf = false;

    pNode->visited = false;

    return pNode;

}

void ReleaseBTree(BTreeNode *root) {
    if (root) {
        long nk = root->nk;
        for (long i = 0; i <= nk; i++) {
            ReleaseBTree(root->children[i]);            
        }
        delete root;
    }
}

static void SetKeyAtIndex(BTreeNode *pNode, TreeNodeKeyTy key, long i) {
    assert(i >= 0 && i < NUM_OF_KEYS);
    pNode->keys[i] = key;
}

static void SetChildAtIndex(BTreeNode *pNode, BTreeNode *child, long i) {
    assert(i >= 0 && i < NUM_OF_CHILDREN);
    pNode->children[i] = child;
}

static void SetNumberOfKeys(BTreeNode *pNode, long nk) {
    pNode->nk = nk;
}

static void SetLeafStatus(BTreeNode *pNode, bool leaf) {
    pNode->leaf = leaf;
}


long GetNumberOfChildren(BTreeNode *root) {
    if (root) {
        long nc = root->nk + 1;
        // if (nc > NUM_OF_CHILDREN) {
        //     nc = NUM_OF_CHILDREN;
        // }
        return nc;
    } else {
        return 0;
    }
}

std::string GetBTreeNodeName(BTreeNode *root) {
    long nk = root->nk;
    std::string nodeName;
    // e.g., "10_20_30"
    for (long i = 0; i < nk; i++) {
        if (i != nk - 1) {
            nodeName += std::to_string(root->keys[i]) + "_";
        } else {
            nodeName += std::to_string(root->keys[i]);
        }
    }
    return nodeName;
}

BTreeNode *RBTreeTo234Tree(RBTreeNodePtr root) {
    if (root) {
        assert(root->color == NodeColor::BLACK);
        BTreeNode *pNode = CreateBTree();
        if (hasRedLeft(root) && hasRedRight(root)) {
            /*
                       root (Black)                                                   
                       /   \                         (red1,  root,  red2)                            
                      /     \                        /     |       |    \                     
                    red1    red2        ---->       /      |       |     \                   
                   / \      / \                    /       |       |      \             
                  /   \    /   \                  r1L     r1R      r2L    r2R                     
                r1L   r1R r2L   r2R
             */
            BTreeNode *red1Left = RBTreeTo234Tree(root->left->left);            
            BTreeNode *red1Right = RBTreeTo234Tree(root->left->right);
            BTreeNode *red2Left = RBTreeTo234Tree(root->right->left);
            BTreeNode *red2Right = RBTreeTo234Tree(root->right->right);            
            //
            SetKeyAtIndex(pNode, root->left->value.numVal, 0);
            SetKeyAtIndex(pNode, root->value.numVal, 1);
            SetKeyAtIndex(pNode, root->right->value.numVal, 2);

            SetNumberOfKeys(pNode, 3);

            SetChildAtIndex(pNode, red1Left, 0);
            SetChildAtIndex(pNode, red1Right, 1);
            SetChildAtIndex(pNode, red2Left, 2);
            SetChildAtIndex(pNode, red2Right, 3);            

            SetLeafStatus(pNode, !(red1Left || red1Right || red2Left || red2Right));

        } else if (hasRedLeft(root)) {
            /*
                       root (Black)                                                        
                       /   \                           (red1, root)                                          
                      /     \                          /     |     \                         
                    red1    black2       ---->        /      |      \                                   
                    / \                              /       |       \                                   
                   /   \                           r1L      r1R      black2                          
                 r1L   r1R                                                                                      
             */          
            BTreeNode *red1Left = RBTreeTo234Tree(root->left->left);            
            BTreeNode *red1Right = RBTreeTo234Tree(root->left->right);
            BTreeNode *black2 = RBTreeTo234Tree(root->right);

            SetKeyAtIndex(pNode, root->left->value.numVal, 0);
            SetKeyAtIndex(pNode, root->value.numVal, 1);

            SetNumberOfKeys(pNode, 2);

            SetChildAtIndex(pNode, red1Left, 0);
            SetChildAtIndex(pNode, red1Right, 1);
            SetChildAtIndex(pNode, black2, 2);

            SetLeafStatus(pNode, !(red1Left || red1Right || black2));


        } else if (hasRedRight(root)) {
            /*
                       root (Black)                                                           
                       /   \                             (root, red2)                                    
                      /     \                            /     |     \                             
                   black1    red2         ---->         /      |      \                                 
                             / \                       /       |       \                                  
                            /   \                    black1    r2L      r2R                                    
                          r2L   r2R                                                                       
             */
            BTreeNode *black1 = RBTreeTo234Tree(root->left);
            BTreeNode *red2Left = RBTreeTo234Tree(root->right->left);
            BTreeNode *red2Right = RBTreeTo234Tree(root->right->right);

            SetKeyAtIndex(pNode, root->value.numVal, 0);
            SetKeyAtIndex(pNode, root->right->value.numVal, 1);

            SetNumberOfKeys(pNode, 2);

            SetChildAtIndex(pNode, black1, 0);
            SetChildAtIndex(pNode, red2Left, 1);
            SetChildAtIndex(pNode, red2Right, 2);

            SetLeafStatus(pNode, !(black1 || red2Left || red2Right));

        } else {
            /*
                       root (Black)                    (root)                              
                       /   \             ---->         /    \                               
                      /     \                         /      \                         
                   black1    black2                 black1    black2                                                  
             */
            BTreeNode *black1 = RBTreeTo234Tree(root->left);
            BTreeNode *black2 = RBTreeTo234Tree(root->right);

            SetKeyAtIndex(pNode, root->value.numVal, 0);

            SetNumberOfKeys(pNode, 1);

            SetChildAtIndex(pNode, black1, 0);
            SetChildAtIndex(pNode, black2, 1);

            SetLeafStatus(pNode, !(black1 || black2));
        }
        return pNode;

    } else {
        return nullptr;
    }
}



