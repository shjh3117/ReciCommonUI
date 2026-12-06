// Copyright (c) 2026 shjh3117. Licensed under the MIT License; see LICENSE.

#pragma once

#include "CommonActivatableWidget.h"
#include "CommonInputTypeEnum.h"
#include "CoreMinimal.h"

#include "ReciActivatableWidget.generated.h"

class SWidget;
class UCommonInputSubsystem;
class UWidget;

/**
 * CommonActivatableWidget for screens and dialogs that keeps focus inside the screen when the input method changes.
 *
 * Author initial focus directly with Class Defaults > Interaction > Desired Focus Widget (a Reci List, button or other
 * focusable widget) or Get Desired Focus Target, with no override to preserve focus. Whenever CommonUI asks for the
 * desired focus target while a visible, enabled control of this widget itself (not of a nested activatable widget)
 * already holds its player's focus, this returns that focused widget so CommonUI leaves focus there without bouncing it
 * or falling through to CommonUI's temporary None-target path.
 */
UCLASS(
	BlueprintType,
	Blueprintable,
	ClassGroup = UI,
	meta = (
		DisplayName = "Reci Activatable Widget",
		Category = "Reci Common UI",
		DisableNativeTick))
class RECICOMMONUI_API UReciActivatableWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

protected:
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual void NativeDestruct() override;

private:
	void BindInputMethodChanged();
	void UnbindInputMethodChanged();

	UFUNCTION()
	void HandleInputMethodChanged(ECommonInputType NewInputType);

	/**
	 * The already-focused Slate widget returned from NativeGetDesiredFocusTarget. UWidget::SetUserFocus queues a delayed
	 * focus request whenever SetUserFocus returns false (as it does for an already-focused widget); HandleInputMethodChanged
	 * cancels that redundant request before Slate routes the input event, so a click on another control is not pulled back.
	 */
	mutable TWeakPtr<SWidget> LastKeptFocusWidget;

	TWeakObjectPtr<UCommonInputSubsystem> BoundInputSubsystem;
};
