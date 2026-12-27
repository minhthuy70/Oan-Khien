#include "RitualManagerComponent.h"

bool URitualManagerComponent::AttemptRitualAction(ERitualStep ActionAttempted)
{
	const int32 ExpectedIndex = static_cast<int32>(CurrentStep) + 1;
	const int32 AttemptIndex = static_cast<int32>(ActionAttempted);

	// Kiểm tra nến tắt ở Bước 2 (Luật 7)
	if (ActionAttempted == ERitualStep::Step2_CandlesIncense && !bAltarCandlesLit)
	{
		MistakeCount++;
		OnRitualMistake.Broadcast(MistakeCount);
		return false;
	}

	if (AttemptIndex == ExpectedIndex && AttemptIndex <= static_cast<int32>(ERitualStep::Step3_MirrorTalisman))
	{
		CurrentStep = ActionAttempted;
		OnRitualStepChanged.Broadcast(CurrentStep);
		if (CurrentStep == ERitualStep::Step3_MirrorTalisman)
		{
			CurrentStep = ERitualStep::Step4_FinalJudgment;
			OnRitualStepChanged.Broadcast(CurrentStep);
		}
		return true;
	}

	MistakeCount++;
	OnRitualMistake.Broadcast(MistakeCount);
	if (MistakeCount >= 2)
	{
		OnEndingTriggered.Broadcast(EOanKhienEnding::Ending3_BiNuotChung);
	}
	return false;
}

void URitualManagerComponent::ResolveFinalEnding(bool bChooseConfess, bool bHasFullTruthD06, bool bHasHaiYenHairpin, float CurrentCurse)
{
	if (CurrentCurse >= 100.0f || MistakeCount >= 2)
	{
		OnEndingTriggered.Broadcast(EOanKhienEnding::Ending3_BiNuotChung);
		return;
	}

	if (bChooseConfess && bHasFullTruthD06 && bHasHaiYenHairpin)
	{
		OnEndingTriggered.Broadcast(EOanKhienEnding::Ending1_SieuDo);
		return;
	}

	OnEndingTriggered.Broadcast(EOanKhienEnding::Ending2_TranYem);
}
