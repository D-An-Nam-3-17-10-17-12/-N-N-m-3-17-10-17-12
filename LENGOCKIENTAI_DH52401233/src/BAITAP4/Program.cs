using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Bai4
{
    class BTreeNode
    {
        private List<string> m_keys;         
        private List<BTreeNode> m_children;  
        private bool m_isLeaf;              

        public List<string> Keys
        {
            get { return m_keys; }
            set { m_keys = value; }
        }

        public List<BTreeNode> Children
        {
            get { return m_children; }
            set { m_children = value; }
        }

        public bool IsLeaf
        {
            get { return m_isLeaf; }
            set { m_isLeaf = value; }
        }

        public BTreeNode(bool isLeaf)
        {
            m_isLeaf = isLeaf;
            m_keys = new List<string>();
            m_children = new List<BTreeNode>();
        }
    }

    
    class BTree
    {
        private BTreeNode m_root;
        private int m_t; 

        public BTree(int t)
        {
            m_root = null;
            m_t = t;
        }

        
        public int TimKiem(string key)
        {
            if (m_root == null) return 0;

            BTreeNode current = m_root;
            int soBuoc = 0;

            while (current != null)
            {
                
                soBuoc++;

                
                int i = 0;
                while (i < current.Keys.Count && string.CompareOrdinal(key, current.Keys[i]) > 0)
                {
                    i++;
                }

                
                if (i < current.Keys.Count && string.CompareOrdinal(key, current.Keys[i]) == 0)
                {
                    return soBuoc;
                }

                
                if (current.IsLeaf)
                {
                    return -soBuoc;
                }

                
                current = current.Children[i];
            }

            return -soBuoc;
        }

        
        public void Chen(string key)
        {
            
            if (m_root == null)
            {
                m_root = new BTreeNode(true);
                m_root.Keys.Add(key);
                return;
            }

            
            if (m_root.Keys.Count == 2 * m_t - 1)
            {
                BTreeNode newRoot = new BTreeNode(false);
                newRoot.Children.Add(m_root);

                TachNutCon(newRoot, 0, m_root);

                
                int i = 0;
                if (string.CompareOrdinal(key, newRoot.Keys[0]) > 0)
                {
                    i++;
                }
                ChenVaoNutChuaDay(newRoot.Children[i], key);

                m_root = newRoot;
            }
            else
            {
                ChenVaoNutChuaDay(m_root, key);
            }
        }

        
        private void ChenVaoNutChuaDay(BTreeNode node, string key)
        {
            int i = node.Keys.Count - 1;

            if (node.IsLeaf)
            {
                
                while (i >= 0 && string.CompareOrdinal(key, node.Keys[i]) < 0)
                {
                    i--;
                }
                node.Keys.Insert(i + 1, key);
            }
            else
            {
                
                while (i >= 0 && string.CompareOrdinal(key, node.Keys[i]) < 0)
                {
                    i--;
                }
                i++;

                
                if (node.Children[i].Keys.Count == 2 * m_t - 1)
                {
                    TachNutCon(node, i, node.Children[i]);

                    if (string.CompareOrdinal(key, node.Keys[i]) > 0)
                    {
                        i++;
                    }
                }
                ChenVaoNutChuaDay(node.Children[i], key);
            }
        }

        
        private void TachNutCon(BTreeNode parent, int index, BTreeNode fullChild)
        {
            BTreeNode rightNode = new BTreeNode(fullChild.IsLeaf);

            
            for (int j = 0; j < m_t - 1; j++)
            {
                rightNode.Keys.Add(fullChild.Keys[j + m_t]);
            }

            
            if (!fullChild.IsLeaf)
            {
                for (int j = 0; j < m_t; j++)
                {
                    rightNode.Children.Add(fullChild.Children[j + m_t]);
                }
            }

            
            string middleKey = fullChild.Keys[m_t - 1];

            
            fullChild.Keys.RemoveRange(m_t - 1, m_t);
            if (!fullChild.IsLeaf)
            {
                fullChild.Children.RemoveRange(m_t, m_t);
            }

            
            parent.Children.Insert(index + 1, rightNode);
            parent.Keys.Insert(index, middleKey);
        }
    }

    internal class Program
    {
       
        static bool LaSoHopLe(string s)
        {
            if (string.IsNullOrEmpty(s) || s.Length != 12)
                return false;

            for (int i = 0; i < s.Length; i++)
            {
                if (s[i] < '0' || s[i] > '9')
                    return false;
            }
            return true;
        }

        static void Main(string[] args)
        {
            
            Console.Write("Nhap khoang so dien thoai A B (cach nhau dau cach, vd: 840900000000 840999999999): ");
            string lineAB = Console.ReadLine() ?? "";
            string[] ab = lineAB.Split(new[] { ' ', '\t' }, StringSplitOptions.RemoveEmptyEntries);
            string A = ab.Length > 0 ? ab[0] : "";
            string B = ab.Length > 1 ? ab[1] : "";

            
            Console.Write("Nhap so luong so dien thoai trong danh ba N (1 <= N <= 10000): ");
            int N = int.Parse((Console.ReadLine() ?? "0").Trim());

            
            BTree danhBaBTree = new BTree(10);

            Console.WriteLine($"\nNhap {N} so dien thoai (moi so 12 chu so):");
            for (int i = 0; i < N; i++)
            {
                Console.Write($"So thu {i + 1}: ");
                string sdt = (Console.ReadLine() ?? "").Trim();
                if (LaSoHopLe(sdt))
                {
                    danhBaBTree.Chen(sdt);
                }
            }

            
            Console.Write("\nNhap so luong truy van can tim Q (1 <= Q <= 1000): ");
            int Q = int.Parse((Console.ReadLine() ?? "0").Trim());

            Console.WriteLine("\n=== BAT DAU TRA CUU DANH BA ===");
            for (int q = 0; q < Q; q++)
            {
                Console.Write($"Nhap so can tim thu {q + 1} (12 chu so): ");
                string soCanTim = (Console.ReadLine() ?? "").Trim();

               
                if (!LaSoHopLe(soCanTim))
                {
                    Console.WriteLine("-> Ket qua: INVALID\n");
                    continue;
                }

                int ketQuaBuoc = danhBaBTree.TimKiem(soCanTim);
                Console.WriteLine($"-> Ket qua: {ketQuaBuoc}\n");
            }

            Console.WriteLine("Hoan thanh tra cuu! Nhan Enter de thoat...");
            Console.ReadLine();
        }
    }
}
