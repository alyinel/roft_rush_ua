#pragma once

#include "Modules/ModuleManager.h"
#include "Containers/Ticker.h"

class FRoftRunnerModeModule final : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
private:
#if WITH_EDITOR
    bool EditorKamerasiniDogrula(float DeltaTime);
    void EditorKarakterMateryaliniDogrula();
    FTSTicker::FDelegateHandle EditorTickerHandle;
#endif
};
