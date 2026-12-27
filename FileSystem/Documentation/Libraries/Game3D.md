# Game3D: objects made of triangles

`Source/Common/Game3D`: meshes with textures, light and a camera. The CPUs do all the work, in bands of the picture. Name
`Forms Imaging Game Game3D` in the [project](../Guide/Building.md#the-project-of-an-application). This is nearly the application `cube`, and `demo3d` is a larger example.

```cpp
#include "Common/STDLib.H"
#include "Common/Game3D/Game3D.h"

class CubeView : public GameView {
public:
	CubeView(void)
	{
		this->fAngle = 0.0f;
		this->Cube.CreateBox(2.0f, 2.0f, 2.0f);
		this->Scene.SetBackground(RGB(30, 60, 120), RGB(160, 190, 220));
	}

protected:
	virtual void OnUpdate(float fSeconds) { this->fAngle += fSeconds; }

	virtual void OnRender(Painter *pPainter)
	{
		this->Scene.Begin(this->Pixels(), this->ViewWidth(), this->ViewHeight());
		this->Scene.LookAt(Vector3(0.0f, 2.0f, -5.0f), Vector3(0.0f, 0.0f, 0.0f));
		this->Scene.Draw(&this->Cube, Matrix3D::RotateY(this->fAngle), RGB(230, 120, 40));
		this->Scene.End();
	}

private:
	Renderer3D Scene;
	Mesh Cube;
	float fAngle;
};

class CubeForm : public Form {
public:
	CubeForm(void)
	{
		this->SetText("Cube");
		this->SetClientSize(480, 360);
		this->View.SetBounds(0, 0, 480, 360);
		this->Add(&this->View);
		this->View.Start();
	}

private:
	CubeView View;
};

extern "C" int ApplicationMain(void)
{
	CubeForm Main;
	return Application::Run(&Main);
}
```

X is to the right, Y up and Z forward. A game with a flat floor and straight walls is faster with one ray for each column of the picture,
like `MazeRenderer` in `Source/Apps/Maze`.

## Renderer3D

| Member | What it does |
|---|---|
| `void Begin(uint *pPixels, int iWidth, int iHeight)` | Starts a picture, usually that of a [GameView](Game.md#gameview) |
| `void SetCamera(const Vector3 &vPosition, float fYaw, float fPitch)` | Where it is, turned to the right and up. 0, 0 looks along Z |
| `void LookAt(const Vector3 &vPosition, const Vector3 &vTarget)` | The same, towards a place |
| `void SetFieldOfView(float fAngle)` | From the left to the right edge |
| `void SetBackground(uint uTop, uint uBottom)` | Two colors, mixed in between |
| `void SetLight(const Vector3 &vFrom, float fAmbient)` | The direction that the light comes from, and the light everywhere, 0 to 1 |
| `void Draw(const Mesh *pMesh, const Matrix3D &mWorld, const Texture *pTexture)`<br>`void Draw(const Mesh *pMesh, const Matrix3D &mWorld, uint uColor)` | An object. The order does not matter |
| `void End()` | Draws all of it. Meshes and textures may not change before that |
| `int TriangleCount()` | Those in the picture |
| `WorkerPool *Workers()` | Its [WorkerPool](Game.md#workerpool), to choose the number of CPUs |

## Mesh

| Member | What it does |
|---|---|
| `void CreateBox(float fWidth, float fHeight, float fDepth)`<br>`void CreateSphere(float fRadius, int iSides = 24)`<br>`void CreateRing(float fRadius, float fThickness, int iSides = 32, int iThicknessSides = 16)`<br>`void CreatePlane(float fSize, int iCells)` | These replace what was there. The plane is flat and faces up, with the texture on each of its `iCells` * `iCells` squares. The ring lies flat |
| `void Clear()` | For another shape: empty it first |
| `int AddVertex(const Vector3 &vPosition, const Vector3 &vNormal, float fU, float fV)` | Adds a corner, and returns its index. The normal says which side is the outside, and only that is drawn. `fU` and `fV` are the place in the texture, 0 to 1 |
| `void AddTriangle(int iA, int iB, int iC)`<br>`void AddQuad(int iA, int iB, int iC, int iD)` | Between corners. Those of a triangle in any order, those of the other one around its edge |
| `int VertexCount() const`<br>`const VERTEX3D *Vertices() const` | The corners |
| `int TriangleCount() const`<br>`const int *Triangles() const` | The triangles: three indexes of corners for each |

| Member of `VERTEX3D` | Meaning |
|---|---|
| `Vector3 vPosition`<br>`Vector3 vNormal` | Where it is, and the direction of the outside |
| `float fU`<br>`float fV` | The place in the texture |

### Models from files

```cpp
if(!this->Model.Load("C:\\Apps\\MyGame\\Ship.obj"))
{
	MessageBox::Show(this, this->Model.ErrorText(), "MyGame", MB_OK, ICON_ERROR);
}
this->Model.Fit(2.0f);
```

| Function | What it does |
|---|---|
| `bool Load(const char *sPath)` | Reads an OBJ file of up to 32 MB (`OBJ_MAX_FILE`). `false` if that failed, and the mesh is empty then |
| `bool LoadMemory(const char *sText, uint uSize)` | The same for a file that is in memory. There does not have to be a zero at the end |
| `const char *ErrorText() const` | Why it failed, `""` if it worked |
| `void Fit(float fSize)` | Moves the middle to (0, 0, 0) and makes the longest side `fSize` long. Models come in all sizes and places |

- The file has the shape and the places in the texture. Load the picture itself with a [Texture](Game.md#texture).
- A mesh has one texture: materials (`.mtl` files) are skipped, and so are groups, lines and curves. There is no animation.
- A file without normals gets them: edges of less than 60 degrees look round, the others sharp.
- Faces with more than three corners become triangles. Faces with a dent in them can come out wrong: let the 3D application make triangles.
- In the file Z goes towards the viewer, and here away. Loading turns that around, so the model is not a mirror image.

The application `modelview` displays any OBJ file. Inside the library, `const char *ObjReader::Read(const char *sText, uint uSize, Mesh *pMesh)` reads them, and returns an empty text or what is wrong.

## Vector3 and Matrix3D

| Member of `Vector3`, a place or a direction | What it does |
|---|---|
| `Vector3()`<br>`Vector3(float fX, float fY, float fZ)` | One |
| `float fX`<br>`float fY`<br>`float fZ` | To the right, up, and away from the viewer |
| `+`, `-`, `*` | Adds or subtracts another one, or multiplies with a `float` |
| `float Length() const` | How long it is |
| `Vector3 Normalized() const` | The same direction with a length of 1. (0, 0, 0) stays what it is |
| `float Dot(const Vector3 &vOther) const` | With two of length 1: 1 for the same direction, 0 for a right angle, -1 for the opposite |
| `Vector3 Cross(const Vector3 &vOther) const` | At a right angle to both |

`Matrix3D` says how an object is turned and moved, put
together from right to left:

```cpp
Matrix3D mWorld = Matrix3D::Translate(0.0f, 1.0f, 5.0f) * Matrix3D::RotateY(fAngle);	//First turned, then moved.
```

| Member of `Matrix3D` | What it does |
|---|---|
| `static Matrix3D Translate(float fX, float fY, float fZ)`<br>`static Matrix3D Translate(const Vector3 &vBy)` | Moves |
| `static Matrix3D Scale(float fScale)` | Makes larger or smaller |
| `static Matrix3D RotateX(float fAngle)` | Turns the top away from the viewer |
| `static Matrix3D RotateY(float fAngle)` | Turns to the right, seen from above |
| `static Matrix3D RotateZ(float fAngle)` | Turns to the left, seen from a camera that has not been turned |
| `*` | Both, the right one first |
| `Vector3 Point(const Vector3 &vPoint) const` | Where a point goes |
| `Vector3 Direction(const Vector3 &vDirection) const` | A direction, turned and scaled but not moved |
| `float fCells[3][4]` | The rows of X, Y and Z. The last column is added |
