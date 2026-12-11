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
            MaHang = "00";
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

        
        static List<KHOHANG> NhapKho()
        {
            List<KHOHANG> Node = new List<KHOHANG>(); //tao danh sach rong moi 

            Console.Write("Nhập số lượng đơn hàng cần thêm vào kho: ");
            int n;
            n = int.Parse(Console.ReadLine()); 

            for (int i = 0; i < n; i++) 
            {
                Console.WriteLine($"\n--- Nhập thông tin đơn hàng thứ {i + 1} ---");

                Console.Write("Mã đơn hàng (0 1 2 3 or 01 02 03 or a b c d): ");
                string code = Console.ReadLine().Trim();

                int col, row;
                while (true)
                {
                    Console.Write("Vị trí Cột (0 - 9): ");
                    col = int.Parse(Console.ReadLine());

                    Console.Write("Vị trí Hàng (0 - 9): ");
                    row = int.Parse(Console.ReadLine());

                    if (row >= 0 && row < 10 && col >= 0 && col < 10)
                        break;

                    Console.WriteLine("Lỗi: Hàng và Cột phải nằm trong phạm vi từ 0 đến 9!");
                }

                Node.Add(new KHOHANG(row, col, code)); //tao 1 don hang moi va them vao danh sach 
            }

            return Node;
        }

        
        static string[,] Matrix(int rows, int cols, List<KHOHANG> ds)
        {
            string[,] matrix = new string[rows, cols];

            
            for (int r = 0; r < rows; r++)
            {
                for (int c = 0; c < cols; c++)
                {
                    
                    matrix[r, c] = $"{r}{c}";
                }
            }

           
            foreach (KHOHANG KH in ds)
            {
                matrix[KH.Row, KH.Col] = KH.MaHang; // ghi de cot va dong cua don hang thanh ma hang 
            }

            return matrix;
        }

        
        static void Xuat_Matrix(string[,] matrix, List<KHOHANG> orders)
        {
            int rows = matrix.GetLength(0);
            int cols = matrix.GetLength(1);


            for (int r = 0; r < rows; r++)
            {
                for (int c = 0; c < cols; c++)
                {
                    
                    bool vuanhap = false;
                    foreach (KHOHANG o in orders)
                    {
                        if (o.Row == r && o.Col == c)
                        {
                            vuanhap = true;
                            break;
                        }
                    }

                    // to mau phan biet vang cho don hang duoc them vao xanh la cho diem xuat phat va xam cho cac o trong
                    if (vuanhap)
                        Console.ForegroundColor = ConsoleColor.Yellow;
                    else if (r == 0 && c == 0)
                        Console.ForegroundColor = ConsoleColor.Green;
                    else
                        Console.ForegroundColor = ConsoleColor.DarkGray;

                    Console.Write($"{matrix[r, c],-5}"); // can le cac o 5 ky tu 
                }
                Console.WriteLine(); 
            }
            Console.ResetColor();
        }
        static KHOHANG Timdonhang(string[,] matrix, string Code)
        {

            for (int r = 0; r < matrix.GetLength(0); r++)
            {
                for (int c = 0; c < matrix.GetLength(1); c++)
                {
                    // so sanh ma nhap vao voi ky tu goc bo qua su khac biet in hoa va thuong vd "A1"="a1" neu giong nhau thi tim thay 
                    if (matrix[r, c].Equals(Code, StringComparison.OrdinalIgnoreCase))
                    {
                        return new KHOHANG(r, c, matrix[r, c]); 
                    }
                }
            }
            return null;
        }

        
        static void timduongngannhatBFS(string[,] matrix, string Code)
        {
            int rows = matrix.GetLength(0);
            int cols = matrix.GetLength(1);


            KHOHANG Node = Timdonhang(matrix, Code);
            if (Node == null)
            {
                Console.WriteLine($"\n=> Không tìm thấy đơn hàng có mã '{Code}' trong kho!");
                return;
            }

            
            bool[,] oldNode = new bool[rows, cols]; // node da di qua

            
            int[,] sobuoc = new int[rows, cols]; // dem so buoc 


            KHOHANG[,] parent = new KHOHANG[rows, cols]; //  lưu ô cha ( ô  ở bước trước đó)

            
            Queue<KHOHANG> queue = new Queue<KHOHANG>(); //tao hang doi


            KHOHANG startNode = new KHOHANG(0, 0, matrix[0, 0]); //dua diem xuat phat ve 0 0 
            queue.Enqueue(startNode);
            oldNode[0, 0] = true;
            sobuoc[0, 0] = 0;

            KHOHANG found = null;

            while (queue.Count > 0)
            {
                KHOHANG current = queue.Dequeue(); // lay tu vi tri dau tien cua hang doi 

                
                if (current.Row == Node.Row && current.Col == Node.Col)
                {
                    found = current; 
                    break;
                }

                
                for (int i = 0; i < 4; i++)
                {
                    int nextRow = current.Row + dRow[i]; // dich vi tri ke tiep tu vi tri dang dung 
                    int nextCol = current.Col + dCol[i];

                    
                    if (nextRow >= 0 && nextRow < rows && nextCol >= 0 && nextCol < cols && !oldNode[nextRow, nextCol])
                    {
                        oldNode[nextRow, nextCol] = true;

                        
                        sobuoc[nextRow, nextCol] = sobuoc[current.Row, current.Col] + 1;

                       
                        parent[nextRow, nextCol] = current;

                        
                        queue.Enqueue(new KHOHANG(nextRow, nextCol, matrix[nextRow, nextCol])); // tao 1 doi tuong moi  va luu no vao o cuoi cung hang doi 
                    }
                }
            }

            
            if (found != null) // da tim thay 
            {
                int minSteps = sobuoc[found.Row, found.Col]; 
                Console.WriteLine($"\n=> ĐÃ TÌM THẤY ĐƠN HÀNG '{Code}' TẠI VỊ TRÍ [{found.Row},{found.Col}]!");
                Console.WriteLine($"=> Biến đếm số bước ngắn nhất: {minSteps} bước.");

              
                List<KHOHANG> shortestPath = new List<KHOHANG>();
                KHOHANG curr = found;

                while (curr != null)
                {
                    shortestPath.Add(curr);
                    if (curr.Row == 0 && curr.Col == 0)
                        break;
                    curr = parent[curr.Row, curr.Col];
                }

                shortestPath.Reverse();

               
                Console.WriteLine("\nLộ trình di chuyển ngắn nhất:");
                Console.ForegroundColor = ConsoleColor.Green;
                for (int i = 0; i < shortestPath.Count; i++)
                {
                    Console.Write($"{shortestPath[i].MaHang}[{shortestPath[i].Row},{shortestPath[i].Col}]");
                    if (i < shortestPath.Count - 1)
                    {
                        Console.Write(" --> ");
                    }
                }
                Console.ResetColor();
                Console.WriteLine();
            }
        }

        static void Main(string[] args)
        {
            Console.OutputEncoding = Encoding.UTF8;

            
            List<KHOHANG> inputOrders = NhapKho();

           
            string[,] warehouse = Matrix(10, 10, inputOrders);

            
            Console.WriteLine("\nMA TRẬN KHO HÀNG 10x10 SAU KHI SẮP XẾP ĐƠN HÀNG ===");
            Xuat_Matrix(warehouse, inputOrders);

            
            Console.Write("\nNhập MÃ ĐƠN HÀNG cần xe tới lấy (tính từ [0,0]): ");
            string targetOrderCode = Console.ReadLine().Trim();

            timduongngannhatBFS(warehouse, targetOrderCode);

            Console.ReadLine();
        }
    }
}
