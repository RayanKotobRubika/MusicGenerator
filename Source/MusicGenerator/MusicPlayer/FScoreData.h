#pragma once

#include "CoreMinimal.h"
#include "ENoteType.h"
#include "FScoreData.generated.h"

struct FMusicNote;

USTRUCT(BlueprintType)
struct FScoreData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Bpm = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ENoteType BpmNoteType = ENoteType::Quarter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NotesPerMesure = 4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ENoteType MeasureNoteType = ENoteType::Quarter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NumMeasures = 16;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FMusicNote> Notes;
};