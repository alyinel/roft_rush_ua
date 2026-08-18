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

#if WITH_EDITOR
FText UKosucuModuProjeAyarlari::GetSectionText() const
{
    return LOCTEXT("SectionText", "Koşucu Modu");
}
#endif

#undef LOCTEXT_NAMESPACE
