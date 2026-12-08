using System;
using System.Collections.Generic;
using System.Linq;

namespace Bài_tập_4
{
    internal class Program
    {
        static bool HopLe(string s)
        {
            if (s.Length != 12)
            {
                return false;
            }

            foreach (char c in s)
            {
                if (c < '0' || c > '9')
                {
                    return false;
                }
            }

            return true;
        }
        static void Main(string[] args)
        {

            string[] ab = Console.ReadLine().Split((char[])null,StringSplitOptions.RemoveEmptyEntries);

            if (ab.Length < 2)
            {
                return;
            }

            string A = ab[0];
            string B = ab[1];

            int N = int.Parse(Console.ReadLine());

            BTree tree = new BTree();

           
            for (int i = 0; i < N; i++)
            {
                string phone = Console.ReadLine().Trim();
                tree.Add(phone);
            }

            
            int Q = int.Parse(Console.ReadLine());

           
            for (int i = 0; i < Q; i++)
            {
                string phone = Console.ReadLine().Trim();

                if (!HopLe(phone))
                {
                    Console.WriteLine("INVALID");
                }
                else
                {
                    Console.WriteLine(tree.Search(phone));
                }
            }

        }
    }
}

