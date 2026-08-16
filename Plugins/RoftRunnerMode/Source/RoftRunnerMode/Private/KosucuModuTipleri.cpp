#include "KosucuModuTipleri.h"

FKosucuModuAyarlari::FKosucuModuAyarlari()
{
    auto SeviyeEkle = [this](float Metre, float Hiz, EKosucuAnimasyonDurumu Durum, float GecisSuresi)
    {
        FKosucuHizSeviyesi& Seviye = HizSeviyeleri.AddDefaulted_GetRef();
        Seviye.BaslangicMetresi = Metre;
        Seviye.HedefHiz = Hiz;
        Seviye.AnimasyonDurumu = Durum;
        Seviye.HizaGecisSuresi = GecisSuresi;
    };

    SeviyeEkle(0.0f,    450.0f, EKosucuAnimasyonDurumu::NormalKosu, 0.50f);
    SeviyeEkle(200.0f,  600.0f, EKosucuAnimasyonDurumu::HizliKosu,  2.00f);
    SeviyeEkle(500.0f,  750.0f, EKosucuAnimasyonDurumu::Sprint,     2.00f);
    SeviyeEkle(1000.0f, 850.0f, EKosucuAnimasyonDurumu::Sprint,     2.00f);
    SeviyeEkle(1500.0f, 950.0f, EKosucuAnimasyonDurumu::Sprint,     2.00f);
}
