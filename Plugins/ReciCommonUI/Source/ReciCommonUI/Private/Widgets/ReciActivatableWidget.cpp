// Copyright (c) 2026 shjh3117. Licensed under the MIT License; see LICENSE.

#include "Widgets/ReciActivatableWidget.h"

#include "CommonInputSubsystem.h"
#include "Components/Widget.h"
#include "Engine/LocalPlayer.h"
#include "Focus/ReciFocusUtils.h"
#include "Framework/Application/SlateUser.h"
#include "Input/Reply.h"
#include "UObject/UnrealType.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ReciActivatableWidget)

namespace
{
	const FMulticastDelegateProperty* FindInputMethodChangedProperty()
	{
		return FindFProperty<FMulticastDelegateProperty>(
			UCommonInputSubsystem::StaticClass(),
			TEXT("OnInputMethodChanged"));
	}
}

UWidget* UReciActivatableWidget::NativeGetDesiredFocusTarget() const
{
	LastKeptFocusWidget.Reset();
	const ULocalPlayer* LocalPlayer = GetOwningLocalPlayer();
	const TSharedPtr<const FSlateUser> User = LocalPlayer ? LocalPlayer->GetSlateUser() : nullptr;
	if (User)
	{
		const TSharedPtr<SWidget> Focused = User->GetFocusedWidget();
		if (UE::ReciCommonUI::Private::HoldsKeepableFocus(*this, Focused))
		{
			if (UWidget* FocusedWidget = UE::ReciCommonUI::Private::FindFocusedWidget(*this, Focused))
			{
				LastKeptFocusWidget = Focused;
				return FocusedWidget;
			}
			// Private Slate child of a composite UWidget (e.g. SEditableText inside UEditableTextBox): returning the
			// outer UWidget would bounce focus off the inner Slate widget and commit or cancel it.
			return nullptr;
		}
	}
	return Super::NativeGetDesiredFocusTarget();
}

void UReciActivatableWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	BindInputMethodChanged();
}

void UReciActivatableWidget::NativeOnDeactivated()
{
	UnbindInputMethodChanged();
	LastKeptFocusWidget.Reset();
	Super::NativeOnDeactivated();
}

void UReciActivatableWidget::NativeDestruct()
{
	UnbindInputMethodChanged();
	LastKeptFocusWidget.Reset();
	Super::NativeDestruct();
}

void UReciActivatableWidget::BindInputMethodChanged()
{
	UnbindInputMethodChanged();
	const ULocalPlayer* LocalPlayer = GetOwningLocalPlayer();
	UCommonInputSubsystem* InputSubsystem = LocalPlayer && LocalPlayer->GetGameInstance()
		? UCommonInputSubsystem::Get(LocalPlayer)
		: nullptr;
	if (InputSubsystem)
	{
		if (const FMulticastDelegateProperty* Property = FindInputMethodChangedProperty())
		{
			FScriptDelegate Delegate;
			Delegate.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(UReciActivatableWidget, HandleInputMethodChanged));
			Property->AddDelegate(MoveTemp(Delegate), InputSubsystem);
			BoundInputSubsystem = InputSubsystem;
		}
	}
}

void UReciActivatableWidget::UnbindInputMethodChanged()
{
	if (UCommonInputSubsystem* InputSubsystem = BoundInputSubsystem.Get())
	{
		if (const FMulticastDelegateProperty* Property = FindInputMethodChangedProperty())
		{
			FScriptDelegate Delegate;
			Delegate.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(UReciActivatableWidget, HandleInputMethodChanged));
			Property->RemoveDelegate(Delegate, InputSubsystem);
		}
	}
	BoundInputSubsystem.Reset();
}

void UReciActivatableWidget::HandleInputMethodChanged(const ECommonInputType NewInputType)
{
	const TSharedPtr<SWidget> Kept = LastKeptFocusWidget.Pin();
	LastKeptFocusWidget.Reset();
	if (!Kept)
	{
		return;
	}
	if (ULocalPlayer* LocalPlayer = GetOwningLocalPlayer())
	{
		FReply& SlateOperations = LocalPlayer->GetSlateOperations();
		if (SlateOperations.GetUserFocusRecepient() == Kept)
		{
			SlateOperations.CancelFocusRequest();
		}
	}
}
