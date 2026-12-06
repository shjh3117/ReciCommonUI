// Copyright (c) 2026 shjh3117. Licensed under the MIT License; see LICENSE.

#if WITH_DEV_AUTOMATION_TESTS

#include "Tests/ReciTestHarness.h"
#include "Tests/ReciTestWidgets.h"

#include "Blueprint/WidgetTree.h"
#include "CommonButtonBase.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/NamedSlot.h"
#include "Components/Overlay.h"
#include "Components/SizeBox.h"
#include "Engine/LocalPlayer.h"
#include "Focus/ReciFocusUtils.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/AutomationTest.h"
#include "Misc/ScopeExit.h"
#include "UObject/Package.h"
#include "UObject/StrongObjectPtr.h"
#include "Widgets/ReciActivatableWidget.h"
#include "Widgets/ReciList.h"
#include "Widgets/ReciListLayoutBox.h"

namespace
{
	UButton* AddButton(UReciTestScreen& Screen, UPanelWidget& Panel, const FName Name)
	{
		UButton* Button = Screen.WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
		Panel.AddChild(Button);
		return Button;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FReciActivatableWidgetFocusTest, "ReciCommonUI.Focus.ActivatableWidget",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FReciActivatableWidgetFocusTest::RunTest(const FString& Parameters)
{
	using UE::ReciCommonUI::Private::FindFocusedWidget;
	using UE::ReciCommonUI::Private::HoldsKeepableFocus;
	FReciTestHarness Harness(*this);
	if (!Harness.IsValid())
	{
		return false;
	}
	// A screen holding buttons A and B, button C in a collapsed size box, a button inside a child user widget's named
	// slot, a composite EditableTextBox, a Reci List with two entries, and a nested activatable widget holding button N;
	// plus another screen holding button O.
	UReciTestScreen* Screen = Harness.CreateScreen(TEXT("Screen"));
	UButton* A = AddButton(*Screen, *Screen->GetContent(), TEXT("A"));
	UButton* B = AddButton(*Screen, *Screen->GetContent(), TEXT("B"));
	USizeBox* Collapsed = Screen->WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("Collapsed"));
	Collapsed->SetVisibility(ESlateVisibility::Collapsed);
	Screen->GetContent()->AddChild(Collapsed);
	UButton* C = AddButton(*Screen, *Collapsed, TEXT("C"));

	UCommonUserWidget* SlotHost = Screen->WidgetTree->ConstructWidget<UCommonUserWidget>(UCommonUserWidget::StaticClass(), TEXT("SlotHost"));
	UNamedSlot* NamedSlot = SlotHost->WidgetTree->ConstructWidget<UNamedSlot>(UNamedSlot::StaticClass(), TEXT("Slot"));
	SlotHost->WidgetTree->RootWidget = NamedSlot;
	Screen->GetContent()->AddChild(SlotHost);
	UButton* SlottedButton = Screen->WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("Slotted"));
	NamedSlot->AddChild(SlottedButton);

	UEditableTextBox* TextBox = Screen->WidgetTree->ConstructWidget<UEditableTextBox>(UEditableTextBox::StaticClass(), TEXT("TextBox"));
	Screen->GetContent()->AddChild(TextBox);

	UReciVerticalBox* ListBox = Screen->WidgetTree->ConstructWidget<UReciVerticalBox>(UReciVerticalBox::StaticClass(), TEXT("ListBox"));
	UReciList* List = Screen->WidgetTree->ConstructWidget<UReciList>(UReciList::StaticClass(), TEXT("List"));
	List->ItemWidgetClass = UReciTestListEntry::StaticClass();
	ListBox->SetContent(List);
	Screen->GetContent()->AddChild(ListBox);
	TArray<UObject*> Items;
	Items.Add(NewObject<UReciTestStateItem>(Screen));
	Items.Add(NewObject<UReciTestStateItem>(Screen));
	List->SetListItems(Items);

	UReciTestScreen* Nested = Harness.CreateScreen(TEXT("Nested"), Screen);
	UButton* N = AddButton(*Nested, *Nested->GetContent(), TEXT("N"));
	UReciTestScreen* Other = Harness.CreateScreen(TEXT("Other"));
	UButton* O = AddButton(*Other, *Other->GetContent(), TEXT("O"));

	Screen->SetDesiredFocusWidget(A);
	Nested->SetDesiredFocusWidget(N);
	Harness.ActivateScreen(*Screen);
	Harness.ActivateScreen(*Nested);
	Harness.ActivateScreen(*Other);
	Harness.Paint();

	// Focus worth keeping is on a visible, enabled widget of the screen itself.
	TestFalse(TEXT("No focus is not kept"), HoldsKeepableFocus(*Screen, nullptr));
	TestFalse(TEXT("Focus on the screen's own widget is not kept"), HoldsKeepableFocus(*Screen, Screen->GetCachedWidget()));
	TestTrue(TEXT("Focus on a visible, enabled button of the screen is kept"), HoldsKeepableFocus(*Screen, A->GetCachedWidget()));
	A->SetIsEnabled(false);
	TestFalse(TEXT("Focus on a disabled button is not kept"), HoldsKeepableFocus(*Screen, A->GetCachedWidget()));
	A->SetIsEnabled(true);
	TestTrue(TEXT("The button in the collapsed size box is built"), C->GetCachedWidget().IsValid());
	TestFalse(TEXT("Focus inside a collapsed widget is not kept"), HoldsKeepableFocus(*Screen, C->GetCachedWidget()));
	TestFalse(TEXT("Focus inside a nested activatable widget is not the screen's to keep"), HoldsKeepableFocus(*Screen, N->GetCachedWidget()));
	TestTrue(TEXT("It is the nested widget's"), HoldsKeepableFocus(*Nested, N->GetCachedWidget()));
	TestFalse(TEXT("Focus on another screen is not kept"), HoldsKeepableFocus(*Screen, O->GetCachedWidget()));

	// Desired Focus Widget works without any Get Desired Focus Target override: when focus is outside Screen, CommonUI
	// gets Desired Focus Widget; while a keepable control inside Screen holds focus, CommonUI gets that focused widget.
	TestTrue(TEXT("Focus reaches O on another screen"), Harness.Focus(*O));
	TestTrue(TEXT("While another screen holds focus, Desired Focus Widget is returned"), Screen->GetDesiredFocusTarget() == A);

	TestTrue(TEXT("Focus reaches B inside Screen"), Harness.Focus(*B));
	TestTrue(TEXT("While B holds focus, Screen returns B instead of Desired Focus Widget"), Screen->GetDesiredFocusTarget() == B);

	// Disabling B while it holds focus makes Screen fall back to Desired Focus Widget.
	B->SetIsEnabled(false);
	TestTrue(TEXT("While B is disabled, Desired Focus Widget is returned"), Screen->GetDesiredFocusTarget() == A);
	B->SetIsEnabled(true);

	// Nested activatable widget owns its own focus; outer screen falls back to its Desired Focus Widget.
	TestTrue(TEXT("Focus reaches N inside Nested"), Harness.Focus(*N));
	TestTrue(TEXT("While N holds focus, outer Screen returns its Desired Focus Widget"), Screen->GetDesiredFocusTarget() == A);
	TestTrue(TEXT("While N holds focus, Nested returns N"), Nested->GetDesiredFocusTarget() == N);

	// A UButton from Screen's tree placed inside a child UUserWidget's NamedSlot is still found.
	TestTrue(TEXT("Focus reaches button inside NamedSlot"), Harness.Focus(*SlottedButton));
	TestTrue(TEXT("Screen returns the slotted button"), Screen->GetDesiredFocusTarget() == SlottedButton);

	// A composite UWidget whose focused Slate widget is a private child (SEditableText inside UEditableTextBox) has no
	// UWidget of its own: returning nullptr leaves the inner Slate widget focused without bouncing it.
	TestTrue(TEXT("Focus reaches EditableTextBox"), Harness.Focus(*TextBox));
	const TSharedPtr<SWidget> InnerTextFocus = Harness.GetFocusedWidget();
	TestTrue(TEXT("EditableTextBox forwards focus to its inner Slate widget"),
		InnerTextFocus.IsValid() && InnerTextFocus != TextBox->GetCachedWidget());
	TestTrue(TEXT("Inner Slate focus is still keepable"), HoldsKeepableFocus(*Screen, InnerTextFocus));
	TestNull(TEXT("Private Slate child resolves to no UWidget"), FindFocusedWidget(*Screen, InnerTextFocus));
	TestNull(TEXT("Screen returns nullptr to leave composite Slate focus undisturbed"), Screen->GetDesiredFocusTarget());

	// Reci List works directly as Desired Focus Widget: focusing it enters item 0, and once item 1 has focus, Screen
	// returns item 1's exact focused widget (the CommonButtonInternalBase backing SCommonButton) with no bounce.
	Screen->SetDesiredFocusWidget(List);
	TestTrue(TEXT("Focus moves away to O"), Harness.Focus(*O));
	TestTrue(TEXT("Screen returns the Reci List as Desired Focus Widget"), Screen->GetDesiredFocusTarget() == List);
	TestTrue(TEXT("Focusing the Reci List forwards focus into item 0"), Harness.Focus(*List));
	UCommonButtonBase* Item0Button = List->GetHostedEntryButton(0);
	UCommonButtonBase* Item1Button = List->GetHostedEntryButton(1);
	if (!TestNotNull(TEXT("Item 0 button exists"), Item0Button) || !TestNotNull(TEXT("Item 1 button exists"), Item1Button))
	{
		return false;
	}
	TestTrue(TEXT("Item 0 holds focus after focusing the list"), Item0Button->HasAnyUserFocus() || Item0Button->HasFocusedDescendants());
	TestTrue(TEXT("Focus moves to item 1"), Harness.Focus(*Item1Button));
	const TSharedPtr<SWidget> Item1SlateFocus = Harness.GetFocusedWidget();
	UWidget* KeptItem1 = Screen->GetDesiredFocusTarget();
	TestTrue(TEXT("Screen keeps item 1's button instead of jumping back to the list"), KeptItem1 == Item1Button);
	TestTrue(TEXT("Re-focusing the kept button keeps focus on item 1's Slate widget"),
		KeptItem1 && Harness.Focus(*KeptItem1) && Harness.GetFocusedWidget() == Item1SlateFocus);

	// Stale delayed focus cancellation: UWidget::SetUserFocus queues DelayedSlateOperations.SetUserFocus when
	// SetUserFocus returns false for an already-focused widget; HandleInputMethodChanged cancels that redundant request
	// without touching an unrelated focus request.
	TestTrue(TEXT("Focus reaches B"), Harness.Focus(*B));
	UWidget* KeptB = Screen->GetDesiredFocusTarget();
	TestTrue(TEXT("Screen returns B"), KeptB == B);
	FReply& SlateOps = Harness.GetLocalPlayer()->GetSlateOperations();
	SlateOps.SetUserFocus(B->GetCachedWidget().ToSharedRef());
	UFunction* HandleMethodChanged = Screen->FindFunction(TEXT("HandleInputMethodChanged"));
	if (!TestNotNull(TEXT("HandleInputMethodChanged exists"), HandleMethodChanged))
	{
		return false;
	}
	ECommonInputType InputType = ECommonInputType::MouseAndKeyboard;
	Screen->ProcessEvent(HandleMethodChanged, &InputType);
	TestFalse(TEXT("Stale delayed focus request for kept widget is cancelled"),
		SlateOps.GetUserFocusRecepient().IsValid());

	// An unrelated delayed focus request is left alone.
	KeptB = Screen->GetDesiredFocusTarget();
	TestTrue(TEXT("Screen returns B again"), KeptB == B);
	SlateOps.SetUserFocus(A->GetCachedWidget().ToSharedRef());
	Screen->ProcessEvent(HandleMethodChanged, &InputType);
	TestTrue(TEXT("Delayed focus request for a different widget is preserved"),
		SlateOps.GetUserFocusRecepient() == A->GetCachedWidget());
	SlateOps.CancelFocusRequest();

	// Unowned widget without a player falls back to its Desired Focus Widget.
	const TStrongObjectPtr<UReciActivatableWidget> Unowned(NewObject<UReciActivatableWidget>(GetTransientPackage()));
	TestNull(TEXT("Unowned widget with no Desired Focus Widget returns null"), Unowned->GetDesiredFocusTarget());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FReciDeviceChangePressTest, "ReciCommonUI.Input.DeviceChangePress",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FReciDeviceChangePressTest::RunTest(const FString& Parameters)
{
	using FAccess = FReciInputFocusCoordinatorTestAccess;
	FReciTestHarness Harness(*this);
	if (!Harness.IsValid())
	{
		return false;
	}
	FReciTestCallLog& Log = Harness.GetLog();
	// A screen with two Reci lists that take Accept: Primary, where CommonUI's desired focus target puts focus, and
	// Other, where the player's focus is. The mover sits in the PreGame bucket, after Reci's snapshot and before Reci.
	UReciTestScreen* Screen = Harness.CreateScreen(TEXT("Screen"));
	UReciTestFocusTarget* Primary = Harness.CreateTarget(TEXT("Primary"), Screen);
	Primary->bHandlesAccept = true;
	UReciTestFocusTarget* Other = Harness.CreateTarget(TEXT("Other"), Screen);
	Other->bHandlesAccept = true;
	Harness.ActivateScreen(*Screen);
	Harness.Paint();
	const TSharedRef<FReciTestFocusMover> Mover = MakeShared<FReciTestFocusMover>();
	Mover->Key = EKeys::Enter;
	Mover->MoveTo = Primary;
	FInputPreprocessorRegistrationKey MoverRegistration;
	MoverRegistration.Type = EInputPreProcessorType::PreGame;
	FSlateApplication::Get().RegisterInputPreProcessor(Mover, MoverRegistration);
	ON_SCOPE_EXIT
	{
		FSlateApplication::Get().UnregisterInputPreProcessor(Mover);
	};
	TestTrue(TEXT("Focus reaches the other list"), Harness.Focus(*Other));

	// The key-down moves focus before Reci sees it: the press, its repeat and its release reach no control.
	Mover->bArmed = true;
	TestTrue(TEXT("The press during which focus moved is consumed"), Harness.SlateKeyDown(EKeys::Enter));
	TestTrue(TEXT("Reci noted the focus before the move"), Mover->bSawSnapshot);
	TestTrue(TEXT("Focus moved to the desired target"), Harness.GetFocusedWidget() == Primary->GetCachedWidget());
	TestTrue(TEXT("Its repeat is blocked"), Harness.SlateKeyDown(EKeys::Enter, true));
	TestTrue(TEXT("Its release is swallowed"), Harness.SlateKeyUp(EKeys::Enter));
	TestEqual(TEXT("No list confirms on a press that moved focus"), Log.ToString(), FString());

	// Without the focus move, the same key goes to the focused list.
	Mover->bArmed = false;
	TestTrue(TEXT("Without a focus move, the focused list takes Accept"), Harness.SlateKeyDown(EKeys::Enter));
	TestTrue(TEXT("Its release is swallowed with it"), Harness.SlateKeyUp(EKeys::Enter));
	TestEqual(TEXT("Without a focus move, the focused list confirms"), Log.ToString(), FString(TEXT("Primary Accept, Primary ReturnFocus")));
	Log.Reset();

	// With nothing registered, Reci notes nothing and records nothing.
	Primary->Unregister();
	Other->Unregister();
	TestTrue(TEXT("Focus returns to the other list"), Harness.Focus(*Other));
	Mover->bArmed = true;
	Harness.SlateKeyDown(EKeys::Enter);
	TestFalse(TEXT("With nothing registered, no focus snapshot is taken"), Mover->bSawSnapshot);
	TestEqual(TEXT("With nothing registered, no press is recorded"), FAccess::GetPressCount(FReciTestHarness::UserIndex), 0);
	TestFalse(TEXT("With nothing registered, the release is not swallowed"), FAccess::KeyUp(
		FKeyEvent(EKeys::Enter, FModifierKeysState(), FReciTestHarness::UserIndex, false, 0, 0)));
	TestEqual(TEXT("With nothing registered, no list is called"), Log.ToString(), FString());
	return true;
}

#endif
