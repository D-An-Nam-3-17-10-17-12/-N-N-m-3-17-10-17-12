using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Bai_2
{
    

    class LoHang
    {
        private string m_maLo;
        private long m_soLuong;

        public string MaLo
        {
            get { return m_maLo; }
            set { m_maLo = value; }
        }

        public long SoLuong
        {
            get { return m_soLuong; }
            set { m_soLuong = value; }
        }

        public LoHang(string maLo, long soLuong)
        {
            m_maLo = maLo;
            m_soLuong = soLuong;
        }
    }

    internal class Program
    {
        static void Main(string[] args)
        {
            
            Console.Write("Nhap so luong lenh Q (1 <= Q <= 100000): ");
            string dongDau = Console.ReadLine();
            if (string.IsNullOrWhiteSpace(dongDau) || !int.TryParse(dongDau.Trim(), out int Q) || Q < 1)
            {
                Console.WriteLine("INVALID");
                return;
            }

            
            Dictionary<string, Queue<LoHang>> khoTheoSKU = new Dictionary<string, Queue<LoHang>>();

            
            Dictionary<string, long> tongTonKho = new Dictionary<string, long>();

            
            HashSet<string> danhSachMaLo = new HashSet<string>();

            
            Console.WriteLine("\n===  CU PHAP LENH ===");
            Console.WriteLine("1. Nhap kho : IMPORT <sku> <lot> <qty>  (vd: IMPORT MILK L01 40)");
            Console.WriteLine("2. Xuat kho : EXPORT <sku> <qty>        (vd: EXPORT MILK 50)");
            Console.WriteLine("3. Xem ton  : STOCK <sku>               (vd: STOCK MILK)");
            Console.WriteLine("======================\n");

            for (int i = 0; i < Q; i++)
            {
                Console.Write($"Nhap lenh thu {i + 1} (vd: IMPORT A L01 10): ");
                string dongLenh = Console.ReadLine() ?? "";

                
                string[] tokens = dongLenh.Split(new[] { ' ', '\t' }, StringSplitOptions.RemoveEmptyEntries);

                if (tokens.Length == 0)
                {
                    Console.WriteLine("-> Ket qua: INVALID\n");
                    continue;
                }

                string lenh = tokens[0];

                switch (lenh)
                {
                    case "IMPORT":
                       
                        if (tokens.Length != 4)
                        {
                            Console.WriteLine("-> Ket qua: INVALID\n");
                            break;
                        }

                        string skuNhap = tokens[1];
                        string maLo = tokens[2];

                        
                        if (skuNhap.Length > 20 || maLo.Length > 20 ||
                            !long.TryParse(tokens[3], out long qtyNhap) || qtyNhap < 1 || qtyNhap > 1000000000)
                        {
                            Console.WriteLine("-> Ket qua: INVALID\n");
                            break;
                        }

                        
                        if (danhSachMaLo.Contains(maLo))
                        {
                            Console.WriteLine("-> Ket qua: DUPLICATE_LOT\n");
                            break;
                        }

                        
                        if (!khoTheoSKU.ContainsKey(skuNhap))
                        {
                            khoTheoSKU[skuNhap] = new Queue<LoHang>();
                            tongTonKho[skuNhap] = 0;
                        }

                        
                        khoTheoSKU[skuNhap].Enqueue(new LoHang(maLo, qtyNhap));
                        tongTonKho[skuNhap] += qtyNhap;
                        danhSachMaLo.Add(maLo);

                        Console.WriteLine("-> Ket qua: OK\n");
                        break;

                    case "EXPORT":
                        
                        if (tokens.Length != 3)
                        {
                            Console.WriteLine("-> Ket qua: INVALID\n");
                            break;
                        }

                        string skuXuat = tokens[1];

                        
                        if (skuXuat.Length > 20 ||
                            !long.TryParse(tokens[2], out long qtyCanXuat) || qtyCanXuat < 1 || qtyCanXuat > 1000000000)
                        {
                            Console.WriteLine("-> Ket qua: INVALID\n");
                            break;
                        }

                        
                        long tonHienTai = tongTonKho.ContainsKey(skuXuat) ? tongTonKho[skuXuat] : 0;

                        
                        if (tonHienTai < qtyCanXuat)
                        {
                            Console.WriteLine($"-> Ket qua: NOT_ENOUGH {tonHienTai}\n");
                            break;
                        }

                        
                        tongTonKho[skuXuat] -= qtyCanXuat;

                        Queue<LoHang> hangDoiLo = khoTheoSKU[skuXuat];
                        List<string> ketQuaXuat = new List<string>();
                        long conThieu = qtyCanXuat;

                        
                        while (conThieu > 0 && hangDoiLo.Count > 0)
                        {
                            
                            LoHang loDau = hangDoiLo.Peek();

                            if (loDau.SoLuong <= conThieu)
                            {
                                
                                ketQuaXuat.Add($"{loDau.MaLo}:{loDau.SoLuong}");
                                conThieu -= loDau.SoLuong;
                                hangDoiLo.Dequeue();
                            }
                            else
                            {
                                
                                ketQuaXuat.Add($"{loDau.MaLo}:{conThieu}");
                                loDau.SoLuong -= conThieu;
                                conThieu = 0;
                            }
                        }

                        Console.WriteLine($"-> Ket qua: {string.Join(" ", ketQuaXuat)}\n");
                        break;

                    case "STOCK":
                        
                        if (tokens.Length != 2)
                        {
                            Console.WriteLine("-> Ket qua: INVALID\n");
                            break;
                        }

                        string skuXem = tokens[1];

                        if (skuXem.Length > 20)
                        {
                            Console.WriteLine("-> Ket qua: INVALID\n");
                            break;
                        }

                        
                        long soLuongCon = tongTonKho.ContainsKey(skuXem) ? tongTonKho[skuXem] : 0;
                        Console.WriteLine($"-> Ket qua: {soLuongCon}\n");
                        break;

                    default:
                        
                        Console.WriteLine("-> Ket qua: INVALID\n");
                        break;
                }
            }

            Console.WriteLine("Hoan thanh tat ca cac lenh! Nhan Enter de thoat...");
            Console.ReadLine();
        }
    }
}
