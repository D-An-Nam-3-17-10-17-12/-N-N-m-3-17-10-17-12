namespace bài_3
{
    using System;
    using System.Collections.Generic;

    class DonHang
    {
        public string id;
        public int priority;
        public long stt;

        public DonHang(string id, int priority, long stt)
        {
            this.id = id;
            this.priority = priority;
            this.stt = stt;
        }
    }

    class Program
    {
        static void Main()
        {
            int Q = int.Parse(Console.ReadLine());

            PriorityQueue<DonHang, (int, long)> pq = new PriorityQueue<DonHang, (int, long)>();

            HashSet<string> dsMa = new HashSet<string>();

            long stt = 0;

            for (int i = 0; i < Q; i++)
            {
                string[] p = Console.ReadLine().Split(' ', StringSplitOptions.RemoveEmptyEntries);

                if (p[0] == "ORDER" && p.Length == 3)
                {
                    string id = p[1];

                    if (!int.TryParse(p[2], out int priority)|| priority < 1 || priority > 1000000000|| id.Length > 20)
                    {
                        Console.WriteLine("INVALID");
                    }
                    else if (dsMa.Contains(id))
                    {
                        Console.WriteLine("DUPLICATE");
                    }
                    else
                    {
                        DonHang dh = new DonHang(id, priority, stt);

                        pq.Enqueue(dh, (-priority, stt));

                        dsMa.Add(id);
                        stt++;

                        Console.WriteLine("OK");
                    }
                }
                else if (p[0] == "NEXT" && p.Length == 1)
                {
                    if (pq.Count == 0)
                    {
                        Console.WriteLine("EMPTY");
                    }
                    else
                    {
                        DonHang dh = pq.Dequeue();
                        Console.WriteLine(dh.id + " " + dh.priority);
                    }
                }
                else if (p[0] == "PEEK" && p.Length == 1)
                {
                    if (pq.Count == 0)
                    {
                        Console.WriteLine("EMPTY");
                    }
                    else
                    {
                        DonHang dh = pq.Peek();
                        Console.WriteLine(dh.id + " " + dh.priority);
                    }
                }
                else if (p[0] == "SIZE" && p.Length == 1)
                {
                    Console.WriteLine(pq.Count);
                }
                else
                {
                    Console.WriteLine("INVALID");
                }
            }
        }
    }


}





