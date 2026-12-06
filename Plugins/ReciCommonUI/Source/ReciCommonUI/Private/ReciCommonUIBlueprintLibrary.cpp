// Copyright (c) 2026 shjh3117. Licensed under the MIT License; see LICENSE.

#include "ReciCommonUIBlueprintLibrary.h"

#include "Components/Widget.h"
#include "InputAction.h"
#include "Interaction/ReciRoutingEnvironment.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ReciCommonUIBlueprintLibrary)

bool UReciCommonUIBlueprintLibrary::IsKeyMappedToAction(
	const UWidget* SourceWidget,
	const UInputAction* Action,
	const FKey Key)
{
	// Enhanced Input's answer, read as screen-input routing reads it.
	return SourceWidget && Action && Key.IsValid()
		&& UE::ReciCommonUI::Private::GetRoutingEnvironment().GetActionKeys(*SourceWidget, *Action).Contains(Key);
}
