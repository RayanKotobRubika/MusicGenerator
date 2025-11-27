#pragma once

#include "CoreMinimal.h"
#include "ENoteType.h"
#include "FMusicNote.generated.h"

USTRUCT(BlueprintType)
struct FMusicNote
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Index = 39;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 StartMesure = 0; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StartTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ENoteType Duration = ENoteType::Quarter;
};
