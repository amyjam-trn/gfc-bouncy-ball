#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void) :
	ball(400, 550, 25, CColor::Red(), 0)
	// to initialise more sprites here use a comma-separated list
{
	// TODO: add initialisation here
}

CMyGame::~CMyGame(void)
{
	// TODO: add destruction code here
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	Uint32 t = GetTime();
	// TODO: add the game update code here
	ball.Update(t);
	if (ball.GetX() > GetWidth() - 26) // bounce off window bounds
	{
		ball.SetX(GetWidth()-25); //prevents issues at higher speeds - ball will bounce off of nothing if it registers as being outside the bounds multiple updates in a row
		ball.SetXVelocity(-ball.GetXVelocity() * wall_elast);
	}
	if (ball.GetX() < 26)
	{
		ball.SetX(25); //prevents high-speed issues
		ball.SetXVelocity(-ball.GetXVelocity() * wall_elast);
	}
	if (ball.GetY() > GetHeight() - 26) //bounce off ceiling
	{
		ball.SetY(GetHeight() - 25);//prevents high-speed issues
		ball.SetDirection(180 - ball.GetDirection());
	}
	if (ball.GetY() < 26)//bounce off floor
	{
		ball.SetY(25);//prevents high-speed issues
		ball.SetYVelocity(-ball.GetYVelocity()*floor_elast);
	}

	ball.Accelerate(0,-gravity); //acceleration due to gravity
	ball.Accelerate(-0.00113*ball.GetVelocity());//deceleraction due to air resistance

	for (CSprite* icircle : circles)
	{
		deltaPos = ball.GetPosition() - icircle->GetPosition();
		hitdist = (ball.GetHeight() + icircle->GetHeight()) / 2; // radius of ball + radius of circle
		if (Length(deltaPos)<hitdist) // if ball and circle are closer than sum of radii
		{
			setdir = ((deltaPos)/ Length(deltaPos)); //normalised vector in direction (circle -> ball)
			ball.SetPosition(icircle->GetPosition()+(setdir*hitdist));//prevents high-speed issues, places ball so that their circumferences are exactly touching, in the direction of their initial separation
			cosAng = Dot(ball.GetNormalisedVelocity(), deltaPos) / Length(deltaPos); // cosine of the angle between velocity and deltaPos
			ball.Accelerate(-2*(ball.GetSpeed()*cosAng*circle_elast)*setdir);//accelerate by 2*projected velocity in direction of normal force
			
			if (icircle->GetHeight() > 20)//shrink the circle which was hit, or delete if radius would become <0
			{
				CSpriteOval* newcircle = new CSpriteOval(icircle->GetX(), icircle->GetY(), (icircle->GetHeight()-20)/2, CColor::Blue(), GetTime());
				circles.push_back(newcircle);
			}
			icircle->Delete();
		}
	}
	circles.delete_if(deleted);
}

void CMyGame::OnDraw(CGraphics* g)
{
	// TODO: add drawing code here
	ball.Draw(g);
	for (CSprite* icircle : circles)
	{
		icircle->Draw(g);
	}
	// this will print the game time
	*g << bottom << left << "Time elapsed: " << timetext(GetTime());
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	StartGame();	// exits the menu mode and starts the game mode
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	circles.delete_all();
	for (int i = 1; i < 10; i++) //create 5 circles of random radius in random locations
	{
		CSpriteOval* circle = new CSpriteOval(rand()%GetWidth(), rand()%GetHeight(), rand()%45+15, CColor::Blue(), 0);
		circles.push_back(circle);
	}
	ball.SetPosition(rand() % 800, 550);
	ball.SetSpeed(0);
}

// called when a new level started - first call for nLevel = 1
void CMyGame::OnStartLevel(Sint16 nLevel)
{
}

// called when the game is over
void CMyGame::OnGameOver()
{
}

// one time termination code
void CMyGame::OnTerminate()
{
}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
		StopGame();
	if (sym == SDLK_SPACE)
		PauseGame();
	if (sym == SDLK_F2)
		NewGame();
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
	ball.Accelerate(CVector(x - ball.GetX(), y - ball.GetY()));
}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonUp(Uint16 x,Uint16 y)
{
}
