#include "KosucuModuProjeAyarlari.h"

#define LOCTEXT_NAMESPACE "KosucuModuProjeAyarlari"

UKosucuModuProjeAyarlari::UKosucuModuProjeAyarlari()
{
    CategoryName = TEXT("Oyun");
    SectionName = TEXT("KosucuModu");
}

FName UKosucuModuProjeAyarlari::GetCategoryName() const
{
    return TEXT("Oyun");
}

FText UKosucuModuProjeAyarlari::GetSectionText() const
{
    return LOCTEXT("SectionText", "Koşucu Modu");
}

#undef LOCTEXT_NAMESPACE
