#pragma once

#include "CoreMinimal.h"
#include "ENoteType.h"
#include "FPlayableNote.generated.h"

USTRUCT(BlueprintType)
struct FPlayableNote
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Index = 39; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StartTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EndTime;
};
