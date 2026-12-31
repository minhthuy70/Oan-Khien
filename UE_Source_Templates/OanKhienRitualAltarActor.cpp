#include "OanKhienRitualAltarActor.h"
#include "OanKhienCharacterBase.h"
#include "InventoryComponent.h"
#include "RitualManagerComponent.h"
#include "EvidenceBoardComponent.h"
#include "RuleManagerComponent.h"
#include "TimerManager.h"

void AOanKhienRitualAltarActor::OnInteract_Implementation(AActor* Interactor)
{
	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor);
	if (!Player || !Player->RitualManager || !Player->Inventory)
	{
		return;
	}

	URitualManagerComponent* Ritual = Player->RitualManager;
	UInventoryComponent* Inv = Player->Inventory;

	switch (Ritual->CurrentStep)
	{
	case ERitualStep::Step0_NotStarted:
		if ((Inv->HasItem(FName("ITM_Salt")) && Inv->HasItem(FName("ITM_Ash"))) || Inv->HasItem(FName("ITM_PurifyBundle")))
		{
			if (!Inv->RemoveItem(FName("ITM_PurifyBundle"), 1))
			{
				Inv->RemoveItem(FName("ITM_Salt"), 1);
				Inv->RemoveItem(FName("ITM_Ash"), 1);
			}
			if (Ritual->AttemptRitualAction(ERitualStep::Step1_SaltAndAsh))
			{
				bSaltProtectionCircleActive = true;
				OnProtectionCircleVisuals(true);
				if (UWorld* World = GetWorld())
				{
					World->GetTimerManager().SetTimer(CircleTimerHandle, this, &AOanKhienRitualAltarActor::EndProtectionCircle, 15.0f, false);
				}
			}
		}
		break;

	case ERitualStep::Step1_SaltAndAsh:
		if (Inv->RemoveItem(FName("ITM_Incense"), 1))
		{
			Ritual->AttemptRitualAction(ERitualStep::Step2_CandlesIncense);
		}
		break;

	case ERitualStep::Step2_CandlesIncense:
	{
		const bool bHasMirror = Inv->HasItem(FName("ITM_BaguaMirror")) || Inv->HasItem(FName("ITM_BaguaMirror_Cracked"));
		if (bHasMirror && Inv->RemoveItem(FName("ITM_Talisman"), 1))
		{
			Ritual->AttemptRitualAction(ERitualStep::Step3_MirrorTalisman);
		}
		break;
	}

	case ERitualStep::Step4_FinalJudgment:
	{
		const bool bSolvedD06 = Player->EvidenceBoard && Player->EvidenceBoard->IsFullTruthSolved();
		const bool bHasHairpin = Inv->HasItem(FName("ITM_Hairpin"));
		OnShowFinalJudgmentUI(bSolvedD06 && bHasHairpin);
		break;
	}

	default:
		break;
	}
}

void AOanKhienRitualAltarActor::EndProtectionCircle()
{
	bSaltProtectionCircleActive = false;
	OnProtectionCircleVisuals(false);
}

FText AOanKhienRitualAltarActor::GetInteractPrompt_Implementation() const
{
	return FText::FromString(TEXT("[E] Thực hiện bước Nghi lễ tiếp theo trên Án Thờ"));
}
