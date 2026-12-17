using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace bai_3
{


    public class PriorityQueue<TElement, TPriority> where TPriority : IComparable<TPriority>
    {
        private List<(TElement Element, TPriority Priority)> _heap = new List<(TElement, TPriority)>();

        public int Count => _heap.Count;

        public void Enqueue(TElement element, TPriority priority)
        {
            _heap.Add((element, priority));
            HeapifyUp(_heap.Count - 1);
        }

        public TElement Dequeue()
        {
            if (_heap.Count == 0)
                throw new InvalidOperationException("Hang doi uu tien dang trong.");

            TElement top = _heap[0].Element;
            int lastIndex = _heap.Count - 1;
            _heap[0] = _heap[lastIndex];
            _heap.RemoveAt(lastIndex);

            if (_heap.Count > 0)
                HeapifyDown(0);

            return top;
        }

        public TElement Peek()
        {
            if (_heap.Count == 0)
                throw new InvalidOperationException("Hang doi uu tien dang trong.");

            return _heap[0].Element;
        }

        public List<TElement> GetSortedList()
        {
            var tempQueue = new PriorityQueue<TElement, TPriority>();
            foreach (var item in _heap)
            {
                tempQueue.Enqueue(item.Element, item.Priority);
            }

            var sortedList = new List<TElement>();
            while (tempQueue.Count > 0)
            {
                sortedList.Add(tempQueue.Dequeue());
            }
            return sortedList;
        }

        private void HeapifyUp(int index)
        {
            while (index > 0)
            {
                int parentIndex = (index - 1) / 2;
                if (_heap[index].Priority.CompareTo(_heap[parentIndex].Priority) >= 0)
                    break;

                Swap(index, parentIndex);
                index = parentIndex;
            }
        }

        private void HeapifyDown(int index)
        {
            int lastIndex = _heap.Count - 1;
            while (true)
            {
                int leftChild = 2 * index + 1;
                int rightChild = 2 * index + 2;
                int smallest = index;

                if (leftChild <= lastIndex && _heap[leftChild].Priority.CompareTo(_heap[smallest].Priority) < 0)
                    smallest = leftChild;

                if (rightChild <= lastIndex && _heap[rightChild].Priority.CompareTo(_heap[smallest].Priority) < 0)
                    smallest = rightChild;

                if (smallest == index)
                    break;

                Swap(index, smallest);
                index = smallest;
            }
        }

        private void Swap(int i, int j)
        {
            var temp = _heap[i];
            _heap[i] = _heap[j];
            _heap[j] = temp;
        }
    }

    public class Order
    {
        public string OrderId { get; set; }
        public int ArrivalOrder { get; set; }
        public long Priority { get; set; }

        public override string ToString()
        {
            return $"{OrderId} {Priority}";
        }
    }

    internal class Program
    {
        static void Main(string[] args)
        {
            Console.Write("Nhap so luong lenh Q (1 <= Q <= 100000): ");
            string dongDau = Console.ReadLine();
            if (string.IsNullOrWhiteSpace(dongDau) || !int.TryParse(dongDau.Trim(), out int Q) || Q < 1 || Q > 100000)
            {
                Console.WriteLine("INVALID");
                return;
            }

            
            HashSet<string> usedOrderIds = new HashSet<string>();

            
            PriorityQueue<Order, (long NegPriority, int ArrivalOrder)> orderQueue = new PriorityQueue<Order, (long, int)>();

            int arrivalCounter = 1;

            Console.WriteLine("\n=== CU PHAP LENH ===");
            Console.WriteLine("1. Them don : ORDER <id> <priority>  (vd: ORDER DH01 5)");
            Console.WriteLine("2. Xu ly don: NEXT                   (lay ra don gap nhat)");
            Console.WriteLine("3. Xem don  : PEEK                   (xem don gap nhat, khong lay ra)");
            Console.WriteLine("4. So luong : SIZE                   (xem so don dang cho)");
            Console.WriteLine("====================\n");

            for (int i = 0; i < Q; i++)
            {
                Console.Write($"Nhap lenh thu {i + 1} (vd: ORDER DH01 2): ");
                string inputLine = Console.ReadLine() ?? "";
                string[] tokens = inputLine.Split(new[] { ' ', '\t' }, StringSplitOptions.RemoveEmptyEntries);

                if (tokens.Length == 0)
                {
                    Console.WriteLine("-> INVALID\n");
                    continue;
                }

                string command = tokens[0];

                switch (command)
                {
                    case "ORDER":
                        
                        if (tokens.Length != 3)
                        {
                            Console.WriteLine("-> INVALID\n");
                            break;
                        }

                        string id = tokens[1];

                        
                        if (id.Length > 20 || !long.TryParse(tokens[2], out long priority) || priority < 1 || priority > 1000000000)
                        {
                            Console.WriteLine("-> INVALID\n");
                            break;
                        }

                       
                        if (usedOrderIds.Contains(id))
                        {
                            Console.WriteLine("-> DUPLICATE\n");
                            break;
                        }

                        Order newOrder = new Order
                        {
                            OrderId = id,
                            ArrivalOrder = arrivalCounter++,
                            Priority = priority
                        };

                        usedOrderIds.Add(id);
                        orderQueue.Enqueue(newOrder, (-newOrder.Priority, newOrder.ArrivalOrder));

                        Console.WriteLine("-> OK\n");
                        break;

                    case "NEXT":
                        
                        if (tokens.Length != 1)
                        {
                            Console.WriteLine("-> INVALID\n");
                            break;
                        }

                        if (orderQueue.Count == 0)
                        {
                            Console.WriteLine("-> EMPTY\n");
                            break;
                        }

                        
                        Order nextOrder = orderQueue.Dequeue();
                        Console.WriteLine($"-> {nextOrder.OrderId} {nextOrder.Priority}\n");
                        break;

                    case "PEEK":
                        
                        if (tokens.Length != 1)
                        {
                            Console.WriteLine("-> INVALID\n");
                            break;
                        }

                        if (orderQueue.Count == 0)
                        {
                            Console.WriteLine("-> EMPTY\n");
                            break;
                        }

                        
                        Order topOrder = orderQueue.Peek();
                        Console.WriteLine($"-> {topOrder.OrderId} {topOrder.Priority}\n");
                        break;

                    case "SIZE":
                        
                        if (tokens.Length != 1)
                        {
                            Console.WriteLine("-> INVALID\n");
                            break;
                        }

                        Console.WriteLine($"-> {orderQueue.Count}\n");
                        break;

                    default:
                        
                        Console.WriteLine("-> INVALID\n");
                        break;
                }
            }

            Console.WriteLine("Hoan thanh! Nhan Enter de thoat...");
            Console.ReadLine();
        }
    }
}
