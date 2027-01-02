#include "OanKhienGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "OanKhienCharacterBase.h"
#include "OanKhienPlayerController.h"
#include "OanKhienSettingsSubsystem.h"
#include "OanKhienMainMenuWidgetBase.h"
#include "OanKhienSaveGame.h"
#include "InventoryComponent.h"
#include "RuleManagerComponent.h"
#include "EvidenceBoardComponent.h"
#include "OanKhienDoorActor.h"
#include "OanKhienCombinationLockActor.h"
#include "EngineUtils.h"

AOanKhienGameMode::AOanKhienGameMode()
{
	DefaultPawnClass = AOanKhienCharacterBase::StaticClass();
	PlayerControllerClass = AOanKhienPlayerController::StaticClass();
}

void AOanKhienGameMode::RestartPlayer(AController* NewPlayer)
{
	Super::RestartPlayer(NewPlayer);

	if (!NewPlayer || !GetGameInstance())
	{
		return;
	}

	if (UOanKhienSettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<UOanKhienSettingsSubsystem>())
	{
		if (Settings->bPendingContinueFromSave)
		{
			Settings->bPendingContinueFromSave = false;
			LoadGameProgress(NewPlayer->GetPawn());
		}
	}
}

bool AOanKhienGameMode::DoesSaveExist() const
{
	return UGameplayStatics::DoesSaveGameExist(ActiveSaveSlotName, 0);
}

bool AOanKhienGameMode::LoadGameProgress(AActor* PlayerActor)
{
	if (!DoesSaveExist())
	{
		return false;
	}

	UOanKhienSaveGame* Loaded = Cast<UOanKhienSaveGame>(UGameplayStatics::LoadGameFromSlot(ActiveSaveSlotName, 0));
	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(PlayerActor);
	if (!Loaded || !Player)
	{
		return false;
	}

	Player->SetActorTransform(Loaded->PlayerTransform);
	Player->BatteryPercent = Loaded->SavedBattery;

	if (Player->RuleManager)
	{
		Player->RuleManager->CurrentCurse = Loaded->SavedCurse;
		Player->RuleManager->bMainAltarIncenseLit = Loaded->bMainAltarIncenseLit;
	}

	if (Player->Inventory)
	{
		Player->Inventory->Items = Loaded->InventoryItems;
		Player->Inventory->BaguaMirrorUsesLeft = Loaded->BaguaMirrorUsesLeft;
	}

	if (Player->EvidenceBoard)
	{
		Player->EvidenceBoard->CollectedClues = Loaded->CollectedClues;
		Player->EvidenceBoard->UnlockedDeductions = Loaded->UnlockedDeductions;
	}

	Player->UnlockedDoorIDs = Loaded->OpenedDoorsOrSolvedPuzzles;
	for (TActorIterator<AOanKhienDoorActor> It(GetWorld()); It; ++It)
	{
		if (AOanKhienDoorActor* Door = *It)
		{
			if (Door->DoorSaveID != NAME_None && Player->UnlockedDoorIDs.Contains(Door->DoorSaveID))
			{
				Door->RestoreUnlockedState();
			}
		}
	}
	for (TActorIterator<AOanKhienCombinationLockActor> It(GetWorld()); It; ++It)
	{
		if (AOanKhienCombinationLockActor* Lock = *It)
		{
			if (Lock->LockSaveID != NAME_None && Player->UnlockedDoorIDs.Contains(Lock->LockSaveID))
			{
				Lock->RestoreSolvedState();
			}
		}
	}

	return true;
}

void AOanKhienGameMode::RecordAndTriggerEnding(EOanKhienEnding Ending)
{
	UOanKhienMainMenuWidgetBase::RecordUnlockedEnding(Ending);
	OnGameModeEndingTriggered.Broadcast(Ending);
}
