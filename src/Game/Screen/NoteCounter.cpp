#include "Game/Screen/NoteCounter.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Screen/GameSceneLayoutHolder.hpp"
#include "Game/Util/ActionSoundUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static const s32 sStepMove = 10;
    static const s32 sStepShowWait = 180;
};  // namespace

namespace NrvNoteCounter {
    NEW_NERVE(NoteCounterNrvShow, NoteCounter, Show);
    NEW_NERVE(NoteCounterNrvShowWait, NoteCounter, ShowWait);
    NEW_NERVE(NoteCounterNrvShowToHide, NoteCounter, ShowToHide);
    NEW_NERVE(NoteCounterNrvHideToShow, NoteCounter, HideToShow);
    NEW_NERVE(NoteCounterNrvHide, NoteCounter, Hide);
};  // namespace NrvNoteCounter

NoteCounter::NoteCounter(const char* pName)
    : LayoutActor(pName, true), mNoteNum(), mNoteAddNum(), mNoteMissNum(), mMelodyNo(-1), mRailLength(), mHost() {
}

void NoteCounter::init(const JMapInfoIter& rIter) {
    initNerve(GET_NERVE(NoteCounter, NoteCounterNrvHide));
    appear();
}

void NoteCounter::declareNoteNumMaxAndMelody(LiveActor* pHost, s32 noteNum, s32 melodyNum, f32 railLength) {
    mHost = pHost;
    mNoteNum = noteNum;
    mNoteAddNum = 0;
    mNoteMissNum = 0;
    mMelodyNo = melodyNum;
    mRailLength = railLength;

    if (isNerve(GET_NERVE(NoteCounter, NoteCounterNrvHide)) || isNerve(GET_NERVE(NoteCounter, NoteCounterNrvShowToHide))) {
        setNerve(GET_NERVE(NoteCounter, NoteCounterNrvHideToShow));
    } else if (isNerve(GET_NERVE(NoteCounter, NoteCounterNrvShowWait))) {
        setNerve(GET_NERVE(NoteCounter, NoteCounterNrvShow));
    }
}

void NoteCounter::add() {
    if (mMelodyNo == -2) {
        s32 note = mNoteAddNum;

        while (note >= 96) {
            note -= 4;
        }

        s32 pitchGroup = note / 4;
        MR::startActionSound(mHost, "SyFlowerGetCombo", pitchGroup + (note - pitchGroup * 4));
    } else if (mMelodyNo == -1) {
        s32 note = mNoteAddNum + 5;

        while (note > 36) {
            note -= 12;
        }

        MR::startActionSound(mHost, "SyFlowerGetCombo", note);
    } else if (mMelodyNo >= 0) {
        MR::startRemixSound(mMelodyNo, mNoteAddNum, mRailLength);
    }
    mNoteAddNum++;

    if (mNoteAddNum >= mNoteNum) {
        HitSensor* pReceiver = MR::getMessageSensor();
        mHost->receiveMessage(ACTMES_SUCCESS, MR::getMessageSensor(), pReceiver);
    }

    tryEndDisp();
}

void NoteCounter::exeShow() {
}

void NoteCounter::exeShowWait() {
    if (MR::isStep(this, ::sStepShowWait)) {
        setNerve(GET_NERVE(NoteCounter, NoteCounterNrvShowToHide));
    }
}

void NoteCounter::exeShowToHide() {
    f32 easeOutValue = MR::getEaseOutValue(getNerveStep() / 10.0f, 0.0f, -100.0f, 1.0f);
    setTrans(TVec2f(getTrans().x, easeOutValue));

    if (MR::isStep(this, ::sStepMove)) {
        setNerve(GET_NERVE(NoteCounter, NoteCounterNrvHide));
    }
}

void NoteCounter::exeHideToShow() {
    if (MR::isFirstStep(this)) {
        MR::showLayout(this);
    }

    f32 easeOutValue = MR::getEaseOutValue(getNerveStep() / 10.0f, -100.0f, 0.0f, 1.0f);
    setTrans(TVec2f(getTrans().x, easeOutValue));

    if (MR::isStep(this, ::sStepMove)) {
        setNerve(GET_NERVE(NoteCounter, NoteCounterNrvShow));
    }
}

void NoteCounter::exeHide() {
    if (MR::isFirstStep(this)) {
        MR::hideLayout(this);
    }
}

void NoteCounter::tryEndDisp() {
    if (mNoteAddNum + mNoteMissNum >= mNoteNum) {
        setNerve(GET_NERVE(NoteCounter, NoteCounterNrvShowWait));
    }
}

void MR::declareNoteMaxMaxAndMelodyToCounter(LiveActor* pHost, s32 noteNum, s32 melodyNum, f32 railLength) {
    MR::getGameSceneLayoutHolder()->mNoteCounter->declareNoteNumMaxAndMelody(pHost, noteNum, melodyNum, railLength);
}

void MR::addNoteToCounter() {
    MR::getGameSceneLayoutHolder()->mNoteCounter->add();
}

void MR::failureNoteCollection() {
    NoteCounter* noteCounter = MR::getGameSceneLayoutHolder()->mNoteCounter;
    noteCounter->mNoteMissNum++;
    noteCounter->tryEndDisp();
}
