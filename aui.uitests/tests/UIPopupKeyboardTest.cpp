/*
 * AUI Framework - Declarative UI toolkit for modern C++20
 * Copyright (C) 2020-2025 Alex2772 and Contributors
 *
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <AUI/UITest.h>
#include <AUI/Platform/AOverlappingSurface.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ATextField.h>

using namespace declarative;

// A popup never takes the OS keyboard focus from its parent, so the platform delivers keys to the parent window.
class UIPopupKeyboard: public testing::UITest {
protected:
    _<AWindow> mWindow;
    _<ATextField> mParentField = _new<ATextField>();
    _<ATextField> mPopupField = _new<ATextField>();
    _<AOverlappingSurface> mPopup;

    void SetUp() override {
        UITest::SetUp();
        mWindow = _new<AWindow>("popup keyboard", 400_dp, 300_dp);
        mWindow->setContents(Vertical { mParentField });
        mWindow->show();
        mParentField->focus();

        mPopup = mWindow->createOverlappingSurface({ 0, 100 }, { 200, 50 });
        mPopup->setLayout(std::make_unique<AVerticalLayout>());
        mPopup->addView(mPopupField);
        uitest::frame();
    }

    // focus() is applied on the next main loop iteration
    void focusPopupField() {
        mPopupField->focus();
        uitest::frame();
        ASSERT_TRUE(mPopupField->hasFocus());
    }

    void TearDown() override {
        mPopup = nullptr;
        mWindow = nullptr;
        UITest::TearDown();
    }
};

TEST_F(UIPopupKeyboard, TypingReachesTheFocusedViewOfAPopup) {
    focusPopupField();

    mWindow->onCharEntered('a');
    mWindow->onCharEntered('b');
    mWindow->onKeyDown(AInput::BACKSPACE);
    mWindow->onKeyUp(AInput::BACKSPACE);

    EXPECT_EQ(mPopupField->text(), "a");
    EXPECT_EQ(mParentField->text(), "");
}

TEST_F(UIPopupKeyboard, KeyRepeatReachesThePopup) {
    focusPopupField();
    mWindow->onCharEntered('a');
    mWindow->onCharEntered('b');

    mWindow->onKeyRepeat(AInput::BACKSPACE);

    EXPECT_EQ(mPopupField->text(), "a");
}

TEST_F(UIPopupKeyboard, APopupWithNothingFocusedLeavesTheKeysToTheParent) {
    mWindow->onCharEntered('a');

    EXPECT_EQ(mParentField->text(), "a");
    EXPECT_EQ(mPopupField->text(), "");
}

TEST_F(UIPopupKeyboard, KeysReturnToTheParentOnceThePopupCloses) {
    focusPopupField();
    mPopup->close();
    uitest::frame();

    mWindow->onCharEntered('a');

    EXPECT_EQ(mParentField->text(), "a");
}
