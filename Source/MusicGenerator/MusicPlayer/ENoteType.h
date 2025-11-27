#pragma once

#include "CoreMinimal.h"
#include "ENoteType.generated.h"

UENUM(BlueprintType)
enum class ENoteType : uint8
{
    Whole       UMETA(DisplayName = "Ronde"),       
    Half        UMETA(DisplayName = "Blanche"),     
    Quarter     UMETA(DisplayName = "Noire"),       
    Eighth      UMETA(DisplayName = "Croche"),      
    Sixteenth   UMETA(DisplayName = "Double Croche")
};
