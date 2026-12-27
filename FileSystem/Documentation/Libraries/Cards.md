# Cards

What card games for one player have in common: the rules, the table and the form. Solitaire, FreeCell, Cruel, Spider, TriPeaks and Tut's Tomb are
made with it. A game says where its piles are and which moves are right. Dragging, clicking, undo, the numbers of the games and the statistics come with the library.

Name `Forms Imaging Game Cards` in the [project](../Guide/Building.md#the-project-of-an-application), and include `Cards/Cards.h`.

| Class | What it is |
|---|---|
| `CardGame` | The rules, without any drawing |
| `CardTable` | The control with the cards |
| `CardForm` | The form with the menus, the score and the statistics |

`Source\Apps\Cruel` is the shortest example.

## CardGame

The cards are in piles, numbered from 0. A card is a number from 0 to 51: `CARD_SUIT()`, `CARD_RANK()` and `CARD_RED()` take it apart. Derive from it and write these:

| Virtual | What it does |
|---|---|
| `void SetUp(uint uSeed)` | Puts the cards on the empty piles. `Shuffle(uSeed, pDeck)` mixes a deck, `Put(iPile, iCard)` puts a card on a pile, `Hide(iPile, iCards)` turns the ones at the bottom over |
| `bool CanTake(int iPile, int iIndex) const` | May this card be taken, with those on top of it? |
| `bool CanMove(int iFrom, int iIndex, int iTo) const` | May they go there? |
| `bool IsWon() const`<br>`bool IsLost() const` | `IsLost()` is not needed |
| `void DoMove(int iFrom, int iIndex, int iTo)` | Makes the move. By itself, it moves the cards |
| `bool CanClick(int iPile) const`<br>`void DoClick(int iPile)` | For a pile that does something, like the stock |
| `bool MoveUp(int iPile)` | For a double click: the card on top, to where it belongs |
| `bool FindStep(int *pFrom, int *pTo) const` | A move that the game makes itself |

What a game calls in these:

| Member, `protected` | What it does |
|---|---|
| `static void Shuffle(uint uSeed, int *pDeck, int iCards = CARD_COUNT)` | Fills `pDeck` with the cards, 0 to 51 for each deck, and mixes them. `CARD_COUNT` is 52 |
| `void Put(int iPile, int iCard)` | Puts a card on top of a pile |
| `void MoveCards(int iFrom, int iIndex, int iTo)` | Moves a card and those on top of it, in the same order |
| `void TurnCards(int iFrom, int iCards, int iTo)` | Moves cards one by one, so the first one is at the bottom |
| `void Clear(int iPile)` | Takes all cards off a pile, before they are dealt again |
| `void Hide(int iPile, int iCards)`<br>`int Hidden(int iPile) const` | How many cards at the bottom of a pile are face down |
| `bool ShowTop(int iPile)` | Turns the card on top over if it is face down |
| `bool AnyMove() const` | Is there any move? Also looks at `CanClick()`. For `IsLost()` |
| `int iScore` | The score |
| `int iExtra[CARDGAME_EXTRA]` | `CARDGAME_EXTRA` (2) numbers for the game, 0 at the start |

And what everybody can call:

| Member | What it does |
|---|---|
| `CardGame(int iPiles)` | How many piles the game has |
| `void Deal(uint uSeed)` | A new game. The same seed gives the same cards |
| `bool Move(int iFrom, int iIndex, int iTo)`<br>`bool Click(int iPile)` | `false` if the rules do not allow it |
| `bool Step()` | One move that the game makes itself, see `FindStep()`. `Undo()` takes it back with the move before it |
| `bool CanUndo() const`<br>`bool Undo()` | Takes back the last move |
| `int Score() const`<br>`int Moves() const` | The score, which a game can calculate in another way, and the number of moves |
| `int Piles() const`<br>`int Count(int iPile) const` | How many piles there are, and how many cards a pile has |
| `int Card(int iPile, int iIndex) const`<br>`int Top(int iPile) const` | A card, with index 0 at the bottom, and the one on top, -1 if the pile is empty |
| `bool IsFaceUp(int iPile, int iIndex) const` | It can be seen |

A card is a suit, 0 to 3 for spades, hearts, diamonds and clubs, and a rank from 0, the ace, to `RANK_KING` (12).

`Undo()` takes back everything in the table, up to `CARDGAME_MAX_UNDO` (1000) moves: the cards, `iScore`, and `iExtra` for what else a game has to remember.
There can be `CARDGAME_MAX_PILES` (32) piles with `CARDGAME_MAX_CARDS` (104) cards each.

A test needs no form: `Deal()`, `Move()`, `Click()` and `Undo()` do all that the mouse does.

## CardTable

| Member | What it does |
|---|---|
| `void SetGame(CardGame *pRules, int iWidth, int iHeight)` | First of all: the rules, and the size of the table. The rules may not be ready yet, `Deal()` uses them first |
| `void SetPlace(int iPile, int iX, int iY, int iEmptyFrame)` | Where a pile is, and what is seen when it is empty, like `FRAME_EMPTY` |
| `void SetColumn(int iPile, int iBottom)` | The cards go down, and get closer when they would go below `iBottom` |
| `void SetFan(int iPile)` | The last three cards are next to each other |
| `void SetGoal(int iPile)` | Its cards jump off the table after a win |
| `bool LoadCards()`<br>`const char *ErrorText() const` | The pictures. `false`: `ErrorText()` says why |
| `static bool LoadPictures(SpriteSheet *pOut)` | The same pictures for a game that draws its cards itself, like Blackjack: a [SpriteSheet](Game.md#spritesheet) with the frames below |
| `void Deal(uint uSeed)`<br>`void Undo()`<br>`void ClickPile(int iPile)` | Like those of `CardGame`, and draws it. With these the table knows that something changed |
| `void MoveAllUp()` | All cards that fit go to the foundations |
| `int Seconds()` | Since the first move, until the game was won |
| `Changed` | Event: a card was moved |
| `Won` | Event: the game was won |

It is a [GameView](Game.md#gameview), so a [form](../Guide/Forms.md#your-own-controls) can have it as a control of its own, with `Type: CardTable` and `Include: Common/Cards/CardTable.h`.

| Constant | Value | Meaning |
|---|---|---|
| `TABLE_GAP` | 14 | Pixels between the piles |
| `TABLE_STEP` | 94 | From one pile to the next |
| `TABLE_WIDTH(iColumns)` | | The width of a table with so many piles next to each other |
| `COLOR_TABLE` | | The green |
| `FRAME_NONE` | -1 | An empty pile can not be seen, and nothing goes on it |
| `FRAME_BACK` | 52 | The back of a card |
| `FRAME_EMPTY` | 53 | An empty place |
| `FRAME_FOUNDATION` | 54 | One for each suit, 54 to 57 |
| `FRAME_AGAIN` | 58 | For an empty pile that can be clicked, like to turn the stock over |

A card has `CARD_WIDTH` (80) * `CARD_HEIGHT` (112) pixels. The pictures are in `Source\Common\Cards\Cards.png`, and compiled into the library, so all games have the same. The 52 cards come
first, from the ace to the king of spades, hearts, diamonds and clubs, then the back and the empty places.

## CardForm

Takes a `CARDFORM` with the name, the title, the help, the size of the table and the options of the game, like one or three cards at a time. `Run()` is the whole application. The number after the name of the
application is the number of the game.

| Member | What it does |
|---|---|
| `CardForm(const CARDFORM *pInfo, CardGame *pRules)` | The rules may not be ready yet: `Run()` uses them first |
| `int Run()` | The whole application. Returns the exit code |
| `void OnOption(int iValue)` | To override: the user has chosen an option. Before the cards are dealt |
| `void StatusText(char *sOut, uint uSize)` | To override: the line at the bottom, while a game is played |
| `CardTable Table` | The table, for the places of the piles |
| `ContextMenu *HelpMenu` | For what the game adds to the menu *Help* |

These two, and the rest that is on the form, are in `CardForm.form`, from which the build makes `CardFormDesign`. The constructor adds what is different for each game, like its options in the menu *Game*.

| Member of `CARDFORM` | Meaning |
|---|---|
| `const char *sName` | Of the application, for its [settings](../API/Settings.md) |
| `const char *sTitle`<br>`const char *sHelp` | The title of the form, and how to play |
| `int iWidth`<br>`int iHeight` | The size of the table |
| `const char *sOption` | The name of the option in `Settings.yaml`, `NULL` if there are none |
| `const CARDOPTION *pOptions`<br>`int iOptions` | The options, at most `CARDFORM_MAX_OPTIONS` (4). The first one is the default |
| `const char *sClick`<br>`int iClickPile` | For the menu: what a click on this pile does. `NULL` for none |
| `bool bMoveUp` | It has foundations: the menu gets *All to the foundations* |

| Member of `CARDOPTION` | Meaning |
|---|---|
| `const char *sMenu` | The text in the menu |
| `int iValue` | For `OnOption()` |
| `const char *sPrefix` | Of its statistics in `Settings.yaml`, empty if all have the same |

The number of a game is at most `CARDFORM_MAX_NUMBER` (999999).
