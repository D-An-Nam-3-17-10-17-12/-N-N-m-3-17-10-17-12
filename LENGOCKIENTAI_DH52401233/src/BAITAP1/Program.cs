using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace bai1
{
    class KHOHANG
    {
        private int m_row;
        private int m_col;
        private string m_mahang;

        public int Row
        {
            get { return m_row; }
            set { m_row = value; }
        }

        public int Col
        {
            get { return m_col; }
            set { m_col = value; }
        }

        public string MaHang
        {
            get { return m_mahang; }
            set { m_mahang = value; }
        }

        public KHOHANG()
        {
            m_row = 0;
            m_col = 0;
            MaHang = ".";
        }

        public KHOHANG(int row, int col, string orderCode)
        {
            m_row = row;
            m_col = col;
            MaHang = orderCode;
        }
    }

    internal class Program
    {
        static readonly int[] dRow = { -1, 1, 0, 0 };
        static readonly int[] dCol = { 0, 0, -1, 1 };

        
        static int minTotalSteps;
        static List<int> bestOrder;

        
        static string[,] NhapBanDo(int rows, int cols)
        {
            string[,] matrix = new string[rows, cols];
            Console.WriteLine($"\nNhap ban do kho ({rows} dong, moi dong {cols} ky tu '.'(loi di) hoac  '#'(vat can) ):");

            for (int r = 0; r < rows; r++)
            {
                while (true)
                {
                    Console.Write($"Dong {r}: ");
                    string line = (Console.ReadLine() ?? "").Trim();

                    if (line.Length == cols)
                    {
                        bool hopLe = true;
                        for (int c = 0; c < cols; c++)
                        {
                            if (line[c] != '.' && line[c] != '#')
                            {
                                hopLe = false;
                                break;
                            }
                            matrix[r, c] = line[c].ToString();
                        }
                        if (hopLe) break;
                    }
                    Console.WriteLine($" chi duoc nhap {cols} ky tu chi gom '.' va '#'!");
                }
            }
            return matrix;
        }

       
        static List<KHOHANG> NhapDonHang(string[,] matrix)
        {
            int rows = matrix.GetLength(0);
            int cols = matrix.GetLength(1);
            List<KHOHANG> danhSach = new List<KHOHANG>();

            Console.Write("\nNhap so luong don hang them vao kho: ");
            int n = int.Parse(Console.ReadLine());

            for (int i = 0; i < n; i++)
            {
                Console.WriteLine($"\n--- Nhap thong tin don hang {i + 1} ---");
                Console.Write("Ma don hang (vd: A1, B2, 01...): ");
                string code = Console.ReadLine().Trim();

                int row, col;
                while (true)
                {
                    Console.Write($"Vi tri hang (0 - {rows - 1}): ");
                    row = int.Parse(Console.ReadLine());

                    Console.Write($"vi tri cot (0 - {cols - 1}): ");
                    col = int.Parse(Console.ReadLine());

                    if (row < 0 || row >= rows || col < 0 || col >= cols)
                    {
                        Console.WriteLine("toa do nam ngoai vi tri kho!");
                    }
                    else if (matrix[row, col] == "#")
                    {
                        Console.WriteLine("vi tri nay la vat can # vui long chon vi tri khac !");
                    }
                    else
                    {
                        break;
                    }
                }

                matrix[row, col] = code; 
                danhSach.Add(new KHOHANG(row, col, code));
            }

            return danhSach;
        }

        
        static void Xuat_Matrix(string[,] matrix, List<KHOHANG> orders)
        {
            int rows = matrix.GetLength(0);
            int cols = matrix.GetLength(1);

            Console.WriteLine("\n=== Ban do kho hang hien tai ===");
            for (int r = 0; r < rows; r++)
            {
                for (int c = 0; c < cols; c++)
                {
                    
                    foreach (KHOHANG o in orders)
                    {
                        if (o.Row == r && o.Col == c)
                        {
                            
                        }
                    }
            
                    Console.Write($"{matrix[r, c],-5}");
                }
                Console.WriteLine();
            }
            Console.ResetColor();
        }

        
        static KHOHANG TimDonHang(string[,] matrix, List<KHOHANG> orders, string maCanTim)
        {
            foreach (KHOHANG item in orders)
            {
                if (item.MaHang.Equals(maCanTim, StringComparison.OrdinalIgnoreCase))
                {
                    return item;
                }
            }
            return null;
        }

        
        static void ChayBFS(string[,] matrix, KHOHANG startNode, out int[,] sobuoc, out KHOHANG[,] parent)
        {
            int rows = matrix.GetLength(0);
            int cols = matrix.GetLength(1);

            bool[,] oldNode = new bool[rows, cols];
            sobuoc = new int[rows, cols];
            parent = new KHOHANG[rows, cols];

            for (int r = 0; r < rows; r++)
                for (int c = 0; c < cols; c++)
                    sobuoc[r, c] = -1;

            Queue<KHOHANG> queue = new Queue<KHOHANG>();
            queue.Enqueue(startNode);
            oldNode[startNode.Row, startNode.Col] = true;
            sobuoc[startNode.Row, startNode.Col] = 0;

            while (queue.Count > 0)
            {
                KHOHANG current = queue.Dequeue();

                for (int i = 0; i < 4; i++)
                {
                    int nextRow = current.Row + dRow[i];
                    int nextCol = current.Col + dCol[i];

                    
                    if (nextRow >= 0 && nextRow < rows && nextCol >= 0 && nextCol < cols
                        && !oldNode[nextRow, nextCol] && matrix[nextRow, nextCol] != "#")
                    {
                        oldNode[nextRow, nextCol] = true;
                        sobuoc[nextRow, nextCol] = sobuoc[current.Row, current.Col] + 1;
                        parent[nextRow, nextCol] = current;

                        queue.Enqueue(new KHOHANG(nextRow, nextCol, matrix[nextRow, nextCol]));
                    }
                }
            }
        }

        
        static List<KHOHANG> TruyVetDuongDi(KHOHANG[,] parent, KHOHANG startNode, KHOHANG endNode)
        {
            List<KHOHANG> path = new List<KHOHANG>();
            KHOHANG curr = endNode;

            while (curr != null)
            {
                path.Add(curr);
                if (curr.Row == startNode.Row && curr.Col == startNode.Col)
                    break;
                curr = parent[curr.Row, curr.Col];
            }

            path.Reverse();
            return path;
        }

        
        static void TimThuTuToiUu(int k, int count, int currentIdx, int currentSteps, int[,] distMatrix, bool[] visited, List<int> currentOrder)
        {
            if (currentSteps >= minTotalSteps) return;

            if (count == k)
            {
                minTotalSteps = currentSteps;
                bestOrder = new List<int>(currentOrder);
                return;
            }

            for (int nextIdx = 1; nextIdx < k; nextIdx++)
            {
                if (!visited[nextIdx] && distMatrix[currentIdx, nextIdx] != -1)
                {
                    visited[nextIdx] = true;
                    currentOrder.Add(nextIdx);

                    TimThuTuToiUu(k, count + 1, nextIdx, currentSteps + distMatrix[currentIdx, nextIdx], distMatrix, visited, currentOrder);

                    currentOrder.RemoveAt(currentOrder.Count - 1);
                    visited[nextIdx] = false;
                }
            }
        }

        static void Main(string[] args)
        {
            

            
            Console.Write("Nhap so hang (R) cua kho: ");
            int R = int.Parse(Console.ReadLine());
            Console.Write("Nhap so cot (C) cua kho: ");
            int C = int.Parse(Console.ReadLine());

            
            string[,] warehouse = NhapBanDo(R, C);
            List<KHOHANG> allOrders = NhapDonHang(warehouse);

            Xuat_Matrix(warehouse, allOrders);

            
            Console.WriteLine("\n--- Tim duong ngan nhat (Xuat phat tu [0,0]) ---");
            Console.Write("Nhap cac ma don hang can lay (Cach nhau boi dau cach, vd: A1 hoặc A1 B2 C3): ");
            string inputLine = Console.ReadLine() ?? "";
            string[] danhSachMa = inputLine.Split(new[] { ' ', '\t' }, StringSplitOptions.RemoveEmptyEntries);

            
            int k = 1 + danhSachMa.Length;

            
            if (k < 2 || k > 8 || warehouse[0, 0] == "#")
            {
                Console.WriteLine("\n INVALID ");
                Console.WriteLine("Lo trinh: -");
                Console.ReadLine();
                return;
            }

            
            List<KHOHANG> points = new List<KHOHANG>();
            points.Add(new KHOHANG(0, 0, warehouse[0, 0]));

            foreach (string ma in danhSachMa)
            {
                KHOHANG donHang = TimDonHang(warehouse, allOrders, ma);
                if (donHang == null || donHang.Row < 0 || donHang.Row >= R || donHang.Col < 0 || donHang.Col >= C || warehouse[donHang.Row, donHang.Col] == "#")
                {
                    Console.WriteLine($"\n INVALID ");
                    Console.WriteLine("Lo trinh: -");
                    Console.ReadLine();
                    return;
                }
                points.Add(donHang);
            }

            
            int[,] distMatrix = new int[k, k];
            KHOHANG[][,] allParents = new KHOHANG[k][,];

            for (int i = 0; i < k; i++)
            {
                ChayBFS(warehouse, points[i], out int[,] sobuoc, out KHOHANG[,] parent);
                allParents[i] = parent;
                for (int j = 0; j < k; j++)
                {
                    distMatrix[i, j] = sobuoc[points[j].Row, points[j].Col];
                }
            }

            
            for (int j = 1; j < k; j++)
            {
                if (distMatrix[0, j] == -1)
                {
                    Console.WriteLine("\n -1 ");
                    Console.WriteLine("Lo trinh: -");
                    Console.ReadLine();
                    return;
                }
            }

            
            minTotalSteps = int.MaxValue;
            bestOrder = new List<int>();
            bool[] visited = new bool[k];
            visited[0] = true;
            TimThuTuToiUu(k, 1, 0, 0, distMatrix, visited, new List<int> { 0 });

            if (minTotalSteps == int.MaxValue)
            {
                Console.WriteLine("\n -1");
                Console.WriteLine("Lo trinh: -");
                Console.ReadLine();
                return;
            }

            
            Console.WriteLine($"\n=> So buoc it nhat: {minTotalSteps}");

            
            Console.Write("=> Thu tu lay hang toi uu: ");
            for (int i = 0; i < bestOrder.Count; i++)
            {
                int idx = bestOrder[i];
                string tenDiem = (idx == 0) ? "Xuat phat" : $"Don {points[idx].MaHang}";
                Console.Write($"{tenDiem}({points[idx].Row},{points[idx].Col})");
                if (i < bestOrder.Count - 1) Console.Write(" -> ");
            }
            Console.WriteLine();

            
            List<KHOHANG> fullPath = new List<KHOHANG>();
            fullPath.Add(points[0]);
            for (int i = 0; i < bestOrder.Count - 1; i++)
            {
                int fromIdx = bestOrder[i];
                int toIdx = bestOrder[i + 1];
                List<KHOHANG> segment = TruyVetDuongDi(allParents[fromIdx], points[fromIdx], points[toIdx]);
                for (int step = 1; step < segment.Count; step++)
                {
                    fullPath.Add(segment[step]);
                }
            }

           
            Console.Write("=> Lo trinh chi tiet (toi da 10 buoc dau): ");
            
            int limit = Math.Min(fullPath.Count, 11);
            for (int i = 0; i < limit; i++)
            {
                Console.Write($"({fullPath[i].Row},{fullPath[i].Col}) ");
            }
            if (minTotalSteps > 10)
            {
                Console.Write("...");
            }
           
            Console.WriteLine();

            Console.ReadLine();
        }
    }
}
