using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Bai_2
{
    internal class Program
    {
        static void Main(string[] args)
        {
            

            
            Queue<string> hangDoiKho = new Queue<string>();

            
            Dictionary<string, int> thongTinDonHang = new Dictionary<string, int>();

            
            int thuTuHienTai = 1;

            while (true)
            {
                Console.WriteLine("\n================  (FIFO) ================");
                Console.WriteLine("1. nhap don hang vao kho");
                Console.WriteLine("2. xuat don hang trong kho (FIFO)");
                Console.WriteLine("3. Xem danh sach don hang trong kho");
                Console.WriteLine("0. thoat ");
                Console.Write("-> Chon : ");

                string luaChon = Console.ReadLine();

                switch (luaChon)
                {
                    case "1": 
                        Console.Write("\nNhap ma don hang (vd: 01, 02, DH03...): ");
                        string maDon = Console.ReadLine().Trim();

                        
                        if (string.IsNullOrEmpty(maDon))
                        {
                            Console.WriteLine("Ma khong the de trong ");
                            break;
                        }

                        
                        if (thongTinDonHang.ContainsKey(maDon))
                        {
                            Console.WriteLine($"ma don hang '{maDon}' da ton tai ( o thu tu  {thongTinDonHang[maDon]})!");
                        }
                        else
                        {
                            
                            thongTinDonHang.Add(maDon, thuTuHienTai);

                            
                            hangDoiKho.Enqueue(maDon);

                            Console.WriteLine($"da nhap don thanh cong '{maDon}' | Thu tu : {thuTuHienTai}");

                            
                            thuTuHienTai++;
                        }
                        break;

                    case "2": 
                        if (hangDoiKho.Count == 0)
                        {
                            Console.WriteLine("\nkho trong !");
                        }
                        else
                        {
                            
                            string maDonXuat = hangDoiKho.Dequeue();

                            
                            int thuTuCuaDon = thongTinDonHang[maDonXuat];

                           
                            thongTinDonHang.Remove(maDonXuat);

                            Console.WriteLine($"\nDon hang : '{maDonXuat}' (don co thu tu nhap : {thuTuCuaDon})");
                        }
                        break;

                    case "3": 
                        Console.WriteLine("\n--- danh sach cac don hang trong kho ( tu cu toi moi ) ---");
                        if (hangDoiKho.Count == 0)
                        {
                            Console.WriteLine("Kho trong .");
                        }
                        else
                        {
                           
                            foreach (string ma in hangDoiKho)
                            {
                                
                                int thuTu = thongTinDonHang[ma];
                                Console.WriteLine($"- Ma don: {ma} \t| Thu tu nhap : {thuTu}");
                            }
                            Console.WriteLine($"Tong so don cho xuat : {hangDoiKho.Count}");
                        }
                        break;

                    case "0":
                        Console.WriteLine("Da thoat chuong trinh .");
                        return;

                    default:
                        Console.WriteLine("khong hop le vui long chon lai !");
                        break;
                }
            }
        }
    }
}
