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
        public int Priority { get; set; }        

        public override string ToString()
        {
            return $"[Ma don hang: {OrderId} | thu tu den : {ArrivalOrder} | do uu tien : {Priority}]";
        }
    }

    internal class Program
    {
        static void Main(string[] args)
        {
           
            

           
            Dictionary<string, Order> orderMap = new Dictionary<string, Order>();

            
            PriorityQueue<Order, (int NegPriority, int ArrivalOrder)> orderQueue = new PriorityQueue<Order, (int, int)>();

            int arrivalCounter = 1; 

            while (true)
            {
                Console.WriteLine("\n--- Quan ly don hang (uu tien > FIFO) ---");
                Console.WriteLine("1. Nhap don hang");
                Console.WriteLine("2. Xuat 1 don hang tiep theo (uu tien cao nhat > FIFO)");
                Console.WriteLine("3. xuat toan bo don hang theo thu tu ");
                Console.WriteLine("4. Xem danh sach don hang da duoc sap xep ");
                Console.WriteLine("0. Thoat");
                Console.Write("Chon: ");

                string chon = Console.ReadLine();

                switch (chon)
                {
                    case "1":
                        Console.Write("Nhap ma don hang (VD: 01, 02, 05): ");
                        string id = Console.ReadLine()?.Trim();

                        if (string.IsNullOrEmpty(id))
                        {
                            Console.WriteLine("-> ma don hang khong duoc de trong !");
                            break;
                        }

                        if (orderMap.ContainsKey(id))
                        {
                            Console.WriteLine($"-> ma don '{id}' da ton tai!");
                            break;
                        }

                        Console.Write("Nhap do uu tien (cang cao cang uu tien ): ");
                        if (!int.TryParse(Console.ReadLine(), out int priority))
                        {
                            Console.WriteLine("-> do uu tien phai la so nguyen !");
                            break;
                        }

                        Order newOrder = new Order
                        {
                            OrderId = id,
                            ArrivalOrder = arrivalCounter++,
                            Priority = priority
                        };

                        
                        orderMap.Add(id, newOrder);
                        orderQueue.Enqueue(newOrder, (-newOrder.Priority, newOrder.ArrivalOrder));

                        Console.WriteLine($"-> da them: {newOrder}");
                        break;

                    case "2":
                        if (orderQueue.Count == 0)
                        {
                            Console.WriteLine("-> Hang doi trong !");
                            break;
                        }

                        Order nextOrder = orderQueue.Dequeue();
                        orderMap.Remove(nextOrder.OrderId);
                        Console.WriteLine($">>> Xuat don: {nextOrder}");
                        break;

                    case "3":
                        if (orderQueue.Count == 0)
                        {
                            Console.WriteLine("-> Hang doi dang trong !");
                            break;
                        }

                        Console.WriteLine("\n--- Thu tu xuat don hang  ---");
                        while (orderQueue.Count > 0)
                        {
                            Order current = orderQueue.Dequeue();
                            orderMap.Remove(current.OrderId);
                            Console.WriteLine($">>> {current}");
                        }
                        break;

                    case "4":
                        if (orderQueue.Count == 0)
                        {
                            Console.WriteLine("-> Hang doi dang trong !");
                            break;
                        }

                        Console.WriteLine("\n--- Danh sach da duoc sap xep ( Chuan bi xuat ) ---");
                        List<Order> sortedOrders = orderQueue.GetSortedList();
                        for (int i = 0; i < sortedOrders.Count; i++)
                        {
                            Console.WriteLine($"hang {i + 1}: {sortedOrders[i]}");
                        }
                        break;

                    case "0":
                        return;

                    default:
                        Console.WriteLine("-> khong hop le vui long chon lai!");
                        break;
                }
            }
        }
    }

}
