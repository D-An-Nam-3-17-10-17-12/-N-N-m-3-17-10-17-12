using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace BT4
{
    class Nut
    {
        public List<string> DanhSachSo = new List<string>();
        public List<Nut> DanhSachCon = new List<Nut>();
        public bool LaLa { get { return DanhSachCon.Count == 0; } }
    }

    class ChuongTrinh
    {
        const int TOI_DA_SO = 20;
        static Nut goc = new Nut();
        static int ViTriLonHon(List<string> a, string so)
        {
            int dau = 0, cuoi = a.Count;
            while (dau < cuoi)
            {
                int giua = (dau + cuoi) / 2;
                if (string.CompareOrdinal(a[giua], so) <= 0) dau = giua + 1;
                else cuoi = giua;
            }
            return dau;
        }
        static int ViTriKhongNhoHon(List<string> a, string so)
        {
            int dau = 0, cuoi = a.Count;
            while (dau < cuoi)
            {
                int giua = (dau + cuoi) / 2;
                if (string.CompareOrdinal(a[giua], so) < 0) dau = giua + 1;
                else cuoi = giua;
            }
            return dau;
        }
        static bool ChenDeQuy(Nut nut, string so, out string soDayLen, out Nut nutPhaiMoi)
        {
            soDayLen = "";
            nutPhaiMoi = null;

            int i = ViTriLonHon(nut.DanhSachSo, so);
            if (nut.LaLa)
            {
                nut.DanhSachSo.Insert(i, so);
            }
            else
            {
                string soTuCon;
                Nut nutTuCon;
                if (ChenDeQuy(nut.DanhSachCon[i], so, out soTuCon, out nutTuCon))
                {
                    nut.DanhSachSo.Insert(i, soTuCon);
                    nut.DanhSachCon.Insert(i + 1, nutTuCon);
                }
            }

            if (nut.DanhSachSo.Count > TOI_DA_SO)
            {
                int giua = nut.DanhSachSo.Count / 2;
                Nut nutPhai = new Nut();
                soDayLen = nut.DanhSachSo[giua];

                nutPhai.DanhSachSo.AddRange(nut.DanhSachSo.GetRange(giua + 1, nut.DanhSachSo.Count - giua - 1));
                if (!nut.LaLa)
                {
                    nutPhai.DanhSachCon.AddRange(nut.DanhSachCon.GetRange(giua + 1, nut.DanhSachCon.Count - giua - 1));
                    nut.DanhSachCon.RemoveRange(giua + 1, nut.DanhSachCon.Count - giua - 1);
                }
                nut.DanhSachSo.RemoveRange(giua, nut.DanhSachSo.Count - giua);

                nutPhaiMoi = nutPhai;
                return true;
            }
            return false;
        }
        static void ChenSo(string so)
        {
            string soDayLen;
            Nut nutPhaiMoi;
            if (ChenDeQuy(goc, so, out soDayLen, out nutPhaiMoi))
            {
                Nut gocMoi = new Nut();
                gocMoi.DanhSachSo.Add(soDayLen);
                gocMoi.DanhSachCon.Add(goc);
                gocMoi.DanhSachCon.Add(nutPhaiMoi);
                goc = gocMoi;
            }
        }
        static int TimSo(string so)
        {
            Nut nut = goc;
            int soBuoc = 0;
            while (nut != null)
            {
                soBuoc++;
                int i = ViTriKhongNhoHon(nut.DanhSachSo, so);
                if (i < nut.DanhSachSo.Count && nut.DanhSachSo[i] == so) return soBuoc;
                if (nut.LaLa) return -soBuoc;
                nut = nut.DanhSachCon[i];
            }
            return -soBuoc;
        }
        static bool HopLe(string s)
        {
            if (s.Length != 12) return false;
            for (int i = 0; i < s.Length; i++)
                if (s[i] < '0' || s[i] > '9') return false;
            return true;
        } 
        static string DocDongKhacRong()
        {
            string dong;
            while ((dong = Console.ReadLine()) != null)
            {
                dong = dong.Trim();
                if (dong.Length > 0) return dong;
            }
            return "";
        }
        static void Main(string[] args)
        {
            DocDongKhacRong();                           
            int n = int.Parse(DocDongKhacRong());

            for (int i = 0; i < n; i++)
                ChenSo(DocDongKhacRong());              
            int q = int.Parse(DocDongKhacRong());
            StringBuilder ketQua = new StringBuilder();
            for (int i = 0; i < q; i++)
            {
                string dong = Console.ReadLine();
                string so = (dong == null) ? "" : dong.Trim();
                if (!HopLe(so)) ketQua.AppendLine("INVALID");
                else ketQua.AppendLine(TimSo(so).ToString());
            }
            Console.Write(ketQua.ToString());
        }
    }
}

