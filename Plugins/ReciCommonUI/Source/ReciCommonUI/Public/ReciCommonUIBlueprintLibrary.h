// Copyright (c) 2026 shjh3117. Licensed under the MIT License; see LICENSE.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "ReciCommonUIBlueprintLibrary.generated.h"

class UInputAction;
class UWidget;

UCLASS()
class RECICOMMONUI_API UReciCommonUIBlueprintLibrary
	: public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Whether Key is one of Action's keys for the player who owns SourceWidget: their bindings, in the mapping
	 * contexts applied now. A screen that captures raw keys uses it to recognize an action's keys without naming them.
	 */
	UFUNCTION(
		BlueprintPure,
		Category = "Reci Common UI|Input",
		meta = (DefaultToSelf = "SourceWidget"))
	static bool IsKeyMappedToAction(const UWidget* SourceWidget, const UInputAction* Action, FKey Key);
};
