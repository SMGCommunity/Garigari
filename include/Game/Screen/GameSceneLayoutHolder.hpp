#pragma once

#include "Game/NameObj/NameObj.hpp"

class NoteCounter;

class GameSceneLayoutHolder : public NameObj {
public:
    /* 0x18 */ s64 _18;
    /* 0x20 */ s64 _20;
    /* 0x28 */ s64 _28;
    /* 0x30 */ NoteCounter* mNoteCounter;
};

namespace MR {
    GameSceneLayoutHolder* getGameSceneLayoutHolder();
};
