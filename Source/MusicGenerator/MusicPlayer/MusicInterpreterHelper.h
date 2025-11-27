#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ENoteType.h"
#include "FScoreData.h"
#include "FMusicNote.h"
#include "FPlayableNote.h"
#include "MusicInterpreterHelper.generated.h"

UCLASS()
class UMusicInterpreterHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category = "Music")
	static float GetNoteRatio(ENoteType Type);

	UFUNCTION(BlueprintPure, Category = "Music")
	static float GetBeatDurationSeconds(const FScoreData& ScoreData);
	
	UFUNCTION(BlueprintPure, Category = "Music")
	static float GetQuarterDurationSeconds(const FScoreData& ScoreData);

	UFUNCTION(BlueprintPure, Category = "Music")
	static float GetNoteDurationSeconds(ENoteType Note, const FScoreData& ScoreData);

	UFUNCTION(BlueprintPure, Category = "Music")
	static float GetMeasureDurationSeconds(const FScoreData& ScoreData);

	UFUNCTION(BlueprintCallable, Category = "Music")
	static FPlayableNote ConvertToPlayable(const FMusicNote& MusicNote, const FScoreData& ScoreData);
};
