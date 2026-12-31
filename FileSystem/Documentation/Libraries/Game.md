# Game: what games need

`Source/Common/Game`, on top of [Forms](../Forms/README.md): a control that draws all the time, keys that are held down, sprites, math, work on
all CPUs, and high scores. Name `Forms Imaging Game` in the [project](../Guide/Building.md#the-project-of-an-application). [Game3D](Game3D.md) adds objects in three dimensions.

```cpp
#include "Common/STDLib.H"
#include "Common/Game/Game.h"

class BallView : public GameView {
public:
	BallView(void) : vBall(320.0f, 200.0f)
	{
		this->SetResolution(640, 400);
	}

protected:
	virtual void OnUpdate(float fSeconds)
	{
		const float fWay = 300.0f * fSeconds;		//Pixels for each second, however many frames there are.
		this->vBall.fX += fWay * (this->IsKeyDown(KEY_ARROWRIGHT) - this->IsKeyDown(KEY_ARROWLEFT));
		this->vBall.fY += fWay * (this->IsKeyDown(KEY_ARROWDOWN) - this->IsKeyDown(KEY_ARROWUP));
	}

	virtual void OnRender(Painter *pPainter)
	{
		pPainter->FillRect(0, 0, this->ViewWidth(), this->ViewHeight(), RGB(20, 30, 60));
		pPainter->FillCircle(GameMath::Round(this->vBall.fX), GameMath::Round(this->vBall.fY), 12, RGB(255, 200, 40));
	}

private:
	Vector2 vBall;
};

class BallForm : public Form {
public:
	BallForm(void)
	{
		this->SetText("Ball");
		this->SetClientSize(640, 400);
		this->View.SetBounds(0, 0, 640, 400);
		this->View.SetAnchor(ANCHOR_LEFT | ANCHOR_TOP | ANCHOR_RIGHT | ANCHOR_BOTTOM);
		this->Add(&this->View);
		this->View.Focus();
		this->View.Start();
	}

private:
	BallView View;
};

extern "C" int ApplicationMain(void)
{
	BallForm Main;
	return Application::Run(&Main);
}
```

The games display the rest: [the games that come with TightOS](../Guide/Applications.md#games). Each has its rules in a class without any
drawing, which makes them easy to test.

## GameView

A [Control](../Controls/Control.md) that is drawn again 60 times a second.

| Member | What it does |
|---|---|
| `void OnUpdate(float fSeconds)` | Virtual: moves everything. `fSeconds` is the time since the last frame, at most `GAMEVIEW_MAX_STEP` (0.1) |
| `void OnRender(Painter *pPainter)` | Virtual: draws all of it |
| `uint *Pixels()`<br>`int ViewWidth()`<br>`int ViewHeight()` | For `OnRender()`: the picture itself, `ViewWidth()` * `ViewHeight()` pixels of 0x00RRGGBB |
| `void Start()`<br>`void Stop()`<br>`bool IsRunning()` | Stopped at first. The last frame stays after `Stop()` |
| `void RenderNow()` | Draws one frame, for a game that only changes after a move |
| `void SetResolution(int iWidth, int iHeight)` | A picture with this size, stretched to the control with black bars. 0, 0 is the size of the control |
| `void SetFrameRate(int iFrames)` | For each second, 0 is as many as possible |
| `int FramesPerSecond()` | In the last second |
| `bool IsKeyDown(uint uKey)` | A `KEY_*` is held down. For what one press does, use `OnKeyDown()` like in every control |
| `void DrawMessage(Painter *pPainter, const char *sTitle, const char *sText)` | Large text in the middle and a line below it, on a dark band: for a pause or the end of a game |
| `bool HasKeyboard()` | `false` while another form is active: time for a pause |
| `bool CaptureMouse()`<br>`void ReleaseMouse()`<br>`bool IsMouseCaptured()` | Hides the pointer, to look around with the mouse. Clicks still come to this control. Let Esc release it |
| `int MouseMoveX()`<br>`int MouseMoveY()` | How far the captured mouse moved since the last frame |
| `int ToViewX(int iX)`<br>`int ToViewY(int iY)` | A place of a mouse event as one in the picture |

Under Hyper-V there are about 64 frames a second at most, because its timer only comes that often.

## GameMath, Vector2 and Random

Angles are in radians: `PI` is half a turn, `TWO_PI` a whole one.

| Member | What it does |
|---|---|
| `float Sin(float fAngle)`<br>`float Cos(float fAngle)`<br>`float Tan(float fAngle)`<br>`float Atan2(float fY, float fX)`<br>`float Sqrt(float fValue)` | About a hundred cycles each. `Atan2()` is the angle of the direction (`fX`, `fY`), from -PI to PI |
| `int Round(float fValue)`<br>`int Floor(float fValue)` | The nearest whole number, or the one below: `Floor(-0.5f)` is -1, a cast makes it 0 |
| `float Abs(float fValue)`<br>`int Abs(int iValue)`<br>`float Min(float fA, float fB)`<br>`int Min(int iA, int iB)`<br>`float Max(float fA, float fB)`<br>`int Max(int iA, int iB)`<br>`float Clamp(float fValue, float fMin, float fMax)`<br>`int Clamp(int iValue, int iMin, int iMax)` | `Clamp()` keeps a value between two others |
| `float Lerp(float fFrom, float fTo, float fPart)` | Between two values, 0 to 1 |
| `float WrapAngle(float fAngle)` | The same direction, from -PI to PI |
| `uint Shade(uint uColor, uint uLight)` | Darker: 256 is the color as it is, 0 black |
| `uint MixColors(uint uFrom, uint uTo, uint uPart)` | Between two colors, 0 to 256 |

They are in the namespace `GameMath`.

| Member of `Vector2`, a place or a direction | What it does |
|---|---|
| `Vector2()`<br>`Vector2(float fX, float fY)` | One |
| `float fX`<br>`float fY` | To the right, and down |
| `+`, `-`, `*` | Adds or subtracts another one, or multiplies with a `float` |
| `float Length() const` | How long it is |
| `Vector2 Normalized() const` | The same direction with a length of 1. (0, 0) stays what it is |
| `float Dot(const Vector2 &vOther) const` | With two of length 1: 1 for the same direction, 0 for a right angle, -1 for the opposite |
| `Vector2 Rotated(float fAngle) const` | Turned by an angle |
| `float Angle() const`<br>`static Vector2 FromAngle(float fAngle)` | The angle of the direction, and the direction of an angle, with a length of 1 |

| Member of `Random` | What it does |
|---|---|
| `Random()` | Other numbers every time |
| `Random(uint uSeed)`<br>`void SetSeed(uint uSeed)` | Always the same numbers |
| `uint Next()` | Any 32 bits |
| `int Range(int iMin, int iMax)` | From `iMin` to `iMax`, including both |
| `float Float()` | From 0 up to 1, never 1 itself |
| `bool Chance(int iPercent)` | `true` in so many of 100 cases |
| `void Shuffle(int *pItems, int iCount)` | Mixes an array |

### Optimization and SSE

*Release* is optimized, and *Debug* and the libraries are not. For a file that works on many pixels, put `#pragma GCC optimize ("O2")` at its top, before
the includes: it is fast there too. Small functions in a header have `GAME_INLINE` instead of `inline`, so that they are not called in the other files either.

SSE calculates four values at once. `Source\Apps\Racer\Source\Raster.cpp` demonstrates how to use it:

- Put `#define _MM_MALLOC_H_INCLUDED` before `#include <emmintrin.h>`.
- Every processor that runs TightOS has SSE2. `float` and `double` use it too, without any setting.

## SpriteSheet

Many pictures of one size in one file, numbered from left to right and top to bottom.

| Member | What it does |
|---|---|
| `bool Load(const char *sPath, int iFrameWidth, int iFrameHeight)` | A PNG or BMP. `false`: `ErrorText()` says why |
| `bool LoadMemory(const void *pData, uint uSize, int iFrameWidth, int iFrameHeight)` | The bytes of such a file, like those of a resource |
| `bool Create(int iFrameWidth, int iFrameHeight, int iColumns, int iRows = 1)` | Transparent, to draw on with `Picture()` |
| `void Draw(Painter *pPainter, int iFrame, int iX, int iY, uint uOpacity = 255) const` | One of them |
| `void Draw(Painter *pPainter, int iFrame, const Rect &rTarget, uint uOpacity = 255) const` | Stretched |
| `int Count() const`<br>`int FrameWidth() const`<br>`int FrameHeight() const`<br>`Rect FrameRect(int iFrame) const` | What it has |
| `bool IsEmpty() const`<br>`const char *ErrorText() const` | Nothing was loaded, and why |
| `Image *Picture()`<br>`const Image *Picture() const` | The [Image](Imaging.md) with all frames |

## Texture

A picture that repeats, for walls and [3D objects](Game3D.md). Its sides are powers of two, up to `TEXTURE_MAX_SIZE` (1024). Other pictures are
made smaller.

| Member | What it does |
|---|---|
| `bool Load(const char *sPath)`<br>`bool Create(const Image *pImage)` | From a file or an [Image](Imaging.md) |
| `bool Create(const Image *pImage, const Rect &rPart)` | Only a part, for a file with many textures |
| `bool Create(int iWidth, int iHeight, uint uColor = 0)` | To draw on with `Pixels()` |
| `uint GetPixel(int iX, int iY) const` | Any place, also outside |
| `int Width() const`<br>`int Height() const`<br>`uint WidthBits() const`<br>`uint HeightBits() const` | `Width()` is `1 << WidthBits()` |
| `uint *Pixels()`<br>`const uint *Pixels() const`<br>`bool IsEmpty() const` | The pixels, line by line, and whether there are any |

## WorkerPool

| Member | What it does |
|---|---|
| `void Run(WORKPROC pProc, void *pContext, int iCount)` | Calls a function for every number from 0 to `iCount - 1`, on all CPUs at once. Returns when all are done |
| `void SetThreads(int iThreads)`<br>`int Threads()` | How many CPUs it uses, from the next `Run()` on. 0 for all, the default. The most is `WORKERS_MAX` (15) and the caller |

The function is a `WORKPROC`, `void Work(void *pContext, int iPart)`. Each number may only change what belongs to it, like one band of a picture, and can not use the forms.

`Run()` wakes all its threads with one system call, since every system call waits in line for the first CPU.

Waking the other CPUs takes time too, about a tenth of a millisecond. For work that is much shorter than a millisecond, use fewer of them.
In [Racer](../Guide/Applications.md#racer), a picture takes 16 ms with one CPU, 8 with two and 5 with four.

## SnakeArt

Draws a snake that moves smoothly from cell to cell, for Snake and Rattler Race. The games have the rules, this is only how it looks.

| Member | What it does |
|---|---|
| `SnakeArt(uint uColor, uint uDark)` | The colors, from the head to the end |
| `void Draw(Painter *pPainter, const SNAKECELL *pCells, int iLength, const SNAKECELL *pOldTail, const SNAKECELL *pGoing, float fPart, float fTime, uint uLook)` | `pCells` starts with the head. `fPart` is how much of the last step it has moved. `SNAKELOOK_ALIVE`, `SNAKELOOK_DEAD` or `SNAKELOOK_BLINK` |
| `static void DrawApple(Painter *pPainter, const SNAKECELL *pCell, uint uColor)` | An apple |
| `static float Middle(int iCell)` | The middle of a cell in the picture. A cell has `SNAKE_CELL_SIZE` (20) pixels |
| Member of `SNAKECELL` | Meaning |
|---|---|
| `int iX`<br>`int iY` | The column and the row, from 0 |

## Scores and settings

[AppSettings](../API/Settings.md) keeps them. It is part of the API, so every application can use it, not only games. The pictures and sounds of a game
are [resources](../Guide/Resources.md), compiled into it: `Hero.LoadMemory(Resources::Hero.Data(), Resources::Hero.Size(), 32, 32)`.
