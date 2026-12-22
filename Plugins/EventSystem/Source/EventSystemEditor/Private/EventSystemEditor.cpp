#include "Modules/ModuleManager.h"
#include "Editor.h"
#include "Framework/Application/SlateApplication.h"
#include "Framework/Docking/TabManager.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Text/STextBlock.h"
#include "WorkspaceMenuStructure.h"
#include "WorkspaceMenuStructureModule.h"
#include "Core/EventSubsystem.h"

#define LOCTEXT_NAMESPACE "FEventSystemEditorModule"

static const FName MonitorTab("EventChannelMonitor");

static FString BuildText()
{
	if (!GEditor || !GEditor->PlayWorld)
	{
		return TEXT("Inicia Play para ver suscripciones y emisores.");
	}
	
	const UEventSubsystem* EvSys = GEditor->PlayWorld->GetSubsystem<UEventSubsystem>();
	if (!EvSys) return TEXT("El channel no esta disponible");
	
	const FString Report = EvSys->BuildDebugReport();
	return Report.IsEmpty() ? TEXT("Todavia no hay suscripciones ni eventos.") : Report;
}

static TSharedRef<SDockTab> SpawnMonitor(const FSpawnTabArgs&)
{
	TSharedRef<STextBlock> Text = SNew(STextBlock);
	Text->RegisterActiveTimer(0.5f, FWidgetActiveTimerDelegate::CreateLambda(
		[Weak = TWeakPtr<STextBlock>(Text)](double, float)
		{
			if (TSharedPtr<STextBlock> Pinned = Weak.Pin())
			{
				Pinned->SetText(FText::FromString(BuildText()));
			}
			return EActiveTimerReturnType::Continue;
		}));
	
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SScrollBox) + SScrollBox::Slot()
			[
				Text
			]
		];
}

class FEventSystemEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		FGlobalTabmanager::Get()->RegisterNomadTabSpawner(MonitorTab, FOnSpawnTab::CreateStatic(&SpawnMonitor))
			.SetDisplayName(INVTEXT("Event Channel Monitor"))
			.SetGroup(WorkspaceMenu::GetMenuStructure().GetToolsCategory());
	}
	virtual void ShutdownModule() override
	{
		if (FSlateApplication::IsInitialized())
		{
			FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(MonitorTab);
		}
	}
};

#undef LOCTEXT_NAMESPACE
    
IMPLEMENT_MODULE(FEventSystemEditorModule, EventSystemEditor)