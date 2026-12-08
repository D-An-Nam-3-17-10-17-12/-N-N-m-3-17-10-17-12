using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Bài_tập_4
{
    class BTreeNode
    {
        public List<string> Keys = new List<string>();
        public List<BTreeNode> Children = new List<BTreeNode>();

        public bool IsLeaf
        {
            get { return Children.Count == 0; }
        }
    }

    class SplitResult
    {
        public string Key;
        public BTreeNode Right;

        public SplitResult(string key, BTreeNode right)
        {
            Key = key;
            Right = right;
        }
    }

    class BTree
    {
        const int MAX = 20;
        const int MID = 10;

        BTreeNode root = new BTreeNode();

        SplitResult Split(BTreeNode node)
        {
            string middleKey = node.Keys[MID];

            BTreeNode right = new BTreeNode();
            right.Keys.AddRange(node.Keys.GetRange(MID + 1,node.Keys.Count - MID - 1));

            node.Keys.RemoveRange(MID, node.Keys.Count - MID);

            
            if (!node.IsLeaf)
            {
                right.Children.AddRange( node.Children.GetRange(MID + 1,node.Children.Count - MID - 1));

                node.Children.RemoveRange(MID + 1,node.Children.Count - MID - 1);
            }

            return new SplitResult(middleKey, right);
        }

       
        SplitResult Insert(BTreeNode node, string value)
        {
            int i = 0;

            
            while (i < node.Keys.Count &&
                   string.CompareOrdinal(node.Keys[i], value) < 0)
            {
                i++;
            }

            if (node.IsLeaf)
            {
                node.Keys.Insert(i, value);
            }
            else
            {
                
                SplitResult result = Insert(node.Children[i], value);

                
                if (result != null)
                {
                    node.Keys.Insert(i, result.Key);
                    node.Children.Insert(i + 1, result.Right);
                }
            }

            
            if (node.Keys.Count > MAX)
            {
                return Split(node);
            }

            return null;
        }

        
        public void Add(string value)
        {
            SplitResult result = Insert(root, value);

           
            if (result != null)
            {
                BTreeNode newRoot = new BTreeNode();

                newRoot.Keys.Add(result.Key);
                newRoot.Children.Add(root);
                newRoot.Children.Add(result.Right);

                root = newRoot;
            }
        }

       
        public int Search(string value)
        {
            BTreeNode node = root;
            int steps = 0;

            while (node != null)
            {
               
                steps++;

                int i = 0;

                while (i < node.Keys.Count)
                {
                    int cmp = string.CompareOrdinal(value, node.Keys[i]);

                    if (cmp == 0)
                    {
                        return steps;
                    }

                    if (cmp < 0)
                    {
                        break;
                    }

                    i++;
                }

                
                if (node.IsLeaf)
                {
                    return -steps;
                }

              
                node = node.Children[i];
            }

            return -steps;
        }
    }

    

}
