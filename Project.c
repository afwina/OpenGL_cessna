// CSCI 3161 - Project
// Athirah Afwina
// B00798497

#include <stdlib.h>
#include <stdio.h>
#include <freeglut.h>
#include <math.h>
#include <time.h> 

#define PI 3.14159265
#define DEG_TO_RAD PI/180.0
#define MAX_FACE_POINTS 18	// max points of the polygons on the cessna
#define CESSNA_OBJECTS 33	// how many object make up the cessna + 1
#define PROP_OBJECTS 3		// how many object make up the propellor + 1
#define GRID_SIZE 100		// the basic grid size
#define MT_SIZE 64			// the size of the mountain
#define FIREWORK_NUM 6		// number of fireworks that can exist at the same time
#define FIREWORK_COLORS 7	// total number of firework colors
#define CAM_MODES 4			// number of camera modes
#define MAX_SHOTS 50		// max shots the cessna can shoot at the same time
#define STARS_MAX 500

// current camera position
GLfloat camPos[] = {0, 2, 0 };
GLfloat lookAt[] = {0, 2, 1 };
GLint camMode = 0;	// current camera mode
GLfloat turn = 0;	// var to keep track of the direction the plane is pointing

// window dimensions
GLint winW = 800;
GLint winH = 600;

// position of the mouse cursor
GLfloat mouseX = 0;
GLfloat mouseY = 0;

GLboolean wireframeOn = TRUE; // toggles wireframe mode

//  position the light source at the origin 
GLfloat lightPosition[] = { 0, 10, 0, 1.0 };		// poisition of the main light source

// some basic materials that are often used
GLfloat zeroMaterial[] = { 0.0, 0.0, 0.0, 1.0 };	
GLfloat whiteSpecular[] = { 1.0, 1.0, 1.0, 1.0 };	
GLfloat noShininess = 0.0;
GLfloat white[] = { 1,1,1,1 };

GLfloat vertices[6763][3];				// the vertices of the cessna
GLint faces[3640][MAX_FACE_POINTS];		// the faces of the cessna
GLfloat normals[6763][3];				// normals of the cessna
GLint objects[CESSNA_OBJECTS];			// helps seperate the faces of cessna into objects
GLint propF[132][MAX_FACE_POINTS];		// faces of the propellor
GLint propO[PROP_OBJECTS];				// helps seperate the faces of the propellor into objects
GLfloat propRotate = 0;					// var to spin propellor
// colors of the cessna
GLfloat colors[][3] = { {1, 0.99, 0.18}, {0, 0.4, 0.85}, {0.58, 0.2, 0.67}, {0.14, 0.13, 0.29},	// yellow, blue, purple, black, white, red, green
						{0.93, 0.94, 0.95}, {0.91, 0.3, 0.24}, {0.06, 0.6, 0.33} };
GLint cessnaColors[] = {0,0,0,0, 3,3, 2, 1, 0,0,0,0,0,0, 1,1,1,1,1,1,1,1,1,1,1,1, 0,0,0,0,0,0,0}; // indicates the color of the objects of the cessna
GLint propColors[] = {4,5}; // indicates the color of the objects of the propellor
GLfloat cessnaSpeed = 0.1;		// how fast to move the cessna forward
GLfloat cessnaShininess = 20.0;	// how shiny the cessna should appear

GLfloat fogColor[][4] = { { 0.95,0.49,0.52,1 }, { 0.2,0.2,0.2,0.1 } };	// color of fog on the sea, at day and night
GLboolean fogOn = TRUE;	// toggles fog on and off

GLint skyTexID, seaTexID, mountTexID;	// IDs to switch between the different textures
// width and height of the sky, sea and mountain textures
GLint skyImgWidth, skyImgHeight;
GLint seaImgWidth, seaImgHeight;
GLint mtImgWidth, mtImgHeight;
// image data of the textures
GLubyte skyImg[896][385][3];
GLubyte seaImg[1600][1200][3];
GLubyte mtImg[1280][1104][3];

GLboolean seaSkyOn = FALSE;	// toggles sea/sky on and off
GLfloat seaSkyEmissive[] = { 1,1,1 }; // how emmisve the sea and sky are

// the y-value, normals and colors for each vertex of each mountain
float mt1Height[MT_SIZE + 1][MT_SIZE + 1];
float mt1VertNormals[MT_SIZE + 1][MT_SIZE + 1][3];
GLfloat mt1Colors[MT_SIZE + 1][MT_SIZE + 1][3];

float mt2Height[MT_SIZE + 1][MT_SIZE + 1];
float mt2VertNormals[MT_SIZE + 1][MT_SIZE + 1][3];
GLfloat mt2Colors[MT_SIZE + 1][MT_SIZE + 1][3];

float mt3Height[MT_SIZE + 1][MT_SIZE + 1];
float mt3VertNormals[MT_SIZE + 1][MT_SIZE + 1][3];
GLfloat mt3Colors[MT_SIZE + 1][MT_SIZE + 1][3];

float mtPlacement[3][6] = { {20,-2,-60,0.25,0.2,0.25}, {0,-2,0, 0.25,0.1,0.2}, {50,-2,70, 0.2,0.15,0.3} }; // position displacement and scale factors for each mountain
float height = 15;	// height of the highest point of the mountain
int randMax = 700;	// var to add random height to each mountain point
GLfloat mtPallette[][3] = { {0.63,0.69,0.73}, {1,1,1}, {0.16, 0.40, 0.13 }, {0.6, 0.8, 0.27}, {0.79, 0.66, 0.15} }; // gray, white, dark green, light green, yellow
float mtColorCutoff = 0.6; // the height before turning the mountain from green to white

GLboolean mountOn = FALSE;		// toggles the mountains on and off
GLboolean mountTexOn = FALSE;	// toggles the mountain texture on and off

GLboolean paused = FALSE;	// pauses and unpauses the animation
GLfloat pauseCamPos[3];		// position of the camera during pause
GLfloat pauseCamLook[3];	// point the camera is looking at during pause
GLfloat pauseCamRotate = 0;	// rotation of pause cam		
GLfloat pZoom = 1;			// how far the pause cam is zoomed in and out
GLfloat clickX, clickY;		// pos where the mouse was clicked

GLfloat fireworkColors[][3] = { {0.76,0.15,0},{0.98,0.61,0.29},{1,0.92,0.37},{0.56,0.79,0.5},{0,0.45,0.85},{0.48,0.17,0.7},{0.97,0.34,0.5} }; // various firework colors
GLboolean fireworksOn = FALSE;	// toggles the fireworks on and off
struct firework { // struct to represent a firework
	float center[3];
	float color[2][3];
	float time;		// counter till firework disappears
	float speed;	// how fast the firework blooms and disappears
	float radius;	
};
struct firework fireworks[FIREWORK_NUM]; // holds all the fireworks

struct shot { // represents each shot
	float start[3]; 
	float end[3];
	float time;		// counter till shot disappears
};
struct shot shots[MAX_SHOTS];	// holds info of all shots
GLboolean shooting = FALSE;	// whether or not the plane is shooting
GLint stagger = 0;	// counter to stop shots from being made instantaneously one after the other

GLfloat arrowOn = FALSE; // toggles whether the arrow is on or of
GLfloat arrowPulse = 0;	 // var to make the arrow grow and shrink

GLfloat starsOn = FALSE;
GLfloat stars[STARS_MAX][3];

// Function: getCessna
// Description: Gets the info to draw the cessna.
void getCessna()
{
	int vCount = 0;	// count of the vertices read from the file	
	int fCount = 0; // count of the faces read from the file
	int oCount = 0;	// count of the objects read from the file
	int nCount = 0; // count of the normals read from the file

	// open the cessna.txt file to read 
	FILE* cessna;
	fopen_s(&cessna, "cessna.txt", "r");

	char input[200]; // hold contents of a line
	while (fgets(input, 200, cessna) != NULL) { // for every line in the file...
		char* token, * nextToken = NULL;
		token = strtok_s(input, " ", &nextToken); // get first letter of the line
		if (token[0] == 'v') {	// if first letter is 'v', read the next three values as floats and store it as vertex info
			vertices[vCount][0] = atof(strtok_s(NULL, " ", &nextToken));
			vertices[vCount][1] = atof(strtok_s(NULL, " ", &nextToken));
			vertices[vCount][2] = atof(strtok_s(NULL, " ", &nextToken));
			vCount++;
		}
		else if (token[0] == 'f') { // if first letter is 'f', read the next three line as ints and store it as face info
			char* ver = strtok_s(NULL, " ", &nextToken);
			int count = 0;
			while (ver != NULL) {
				faces[fCount][count] = atoi(ver);
				ver = strtok_s(NULL, " ", &nextToken);
				count++;
			}
			fCount++;
		}
		else if (token[0] == 'n') { // if first letter is 'n', read the next three values as floats and store it as normal info
			normals[nCount][0] = atof(strtok_s(NULL, " ", &nextToken));
			normals[nCount][1] = atof(strtok_s(NULL, " ", &nextToken));
			normals[nCount][2] = atof(strtok_s(NULL, " ", &nextToken));
			nCount++;
		}
		else if (token[0] == 'g') { // if first letter is 'g', we are starting a new object, store the current face we are on so we know where it begins
			objects[oCount] = fCount;
			oCount++;
		}
	}
	objects[CESSNA_OBJECTS - 1] = fCount; // store count of the last face of the last object

	fclose(cessna); // close the cessna file
}

// Function: getPropellor
// Description: Gets the info to draw the propellor.
void getPropellor() {
	int fCount = 0;	// count of the faces read from the file
	int oCount = 0; // count of the object read from the file

	FILE* propeller;
	fopen_s(&propeller, "propeller.txt", "r");

	char input[200]; // hold contents of a line
	while (fgets(input, 200, propeller) != NULL) { // for every line in the file...
		char* token, * nextToken = NULL;
		token = strtok_s(input, " ", &nextToken); // gets first letter in a line
		if (token[0] == 'f') { // if first letter is 'f', read the next three values as ints and store it as face info
			char* ver = strtok_s(NULL, " ", &nextToken);
			int count = 0;
			while (ver != NULL) {
				propF[fCount][count] = atoi(ver);
				ver = strtok_s(NULL, " ", &nextToken);
				count++;

			}
			fCount++;
		}
		else if (token[0] == 'g') { // if first letter is 'g', we are starting a new object, store the current face we are on so we know where it begins
			propO[oCount] = fCount;
			oCount++;
		}
	}
	propO[PROP_OBJECTS - 1] = fCount; // store count of the last face of the last object

	fclose(propeller); // close the propellor file
}

// Function: drawPropellor
// Description: Draws a propellor.
void drawPropellor() {

	glPushMatrix();
		glTranslatef(-0.555, -0.15, 0.353); // move the propellor to the origin
		glRotatef(propRotate, 1, 0, 0);		// spin propellor
		glTranslatef(0.555, 0.15, -0.353);	// move it back to the proper position

		// set specular
		glMaterialfv(GL_FRONT, GL_SPECULAR, whiteSpecular);
		glMaterialf(GL_FRONT, GL_SHININESS, cessnaShininess);

		// draw the objects of the propellor
		for (int obj = 1; obj < PROP_OBJECTS; obj++) {
			int f = propO[obj];
			// set the draw color
			glMaterialfv(GL_FRONT, GL_AMBIENT, colors[propColors[obj - 1]]);
			glMaterialfv(GL_FRONT, GL_DIFFUSE, colors[propColors[obj - 1]]);
			//draw the faces of the object
			for (int i = 0; i < f; i++) {
				glBegin(GL_POLYGON);
				for (int j = 0; j < MAX_FACE_POINTS; j++) {
					if (propF[i][j] != 0) {
						glNormal3fv(normals[propF[i][j] - 1]);	// set normal
						glVertex3fv(vertices[propF[i][j] - 1]);
					}
					else {
						break;
					}
				}
				glEnd();
			}
		}
	glPopMatrix();
}

// Function: drawCessna
// Description: Draws the plane.
void drawCessna()
{
	glPushMatrix();

		glTranslatef(lookAt[0] - (lookAt[0] - (float)camPos[0]) * 0.15, lookAt[1] - 0.23, lookAt[2] - (lookAt[2] - (float)camPos[2]) * 0.15); // move plane in front of camera
		glRotatef(-turn + 180.0, 0, 1, 0); // turn plane to face forward
		glRotatef(-30 * mouseX, 1, 0, 0);	// tilt plane left or right

		glScalef(0.25, 0.25, 0.25);	// scale plane properly

		// set specular
		glMaterialfv(GL_FRONT, GL_SPECULAR, whiteSpecular);
		glMaterialf(GL_FRONT, GL_SHININESS, cessnaShininess);

		// draw the objects of the cessna
		for (int obj = 1; obj < CESSNA_OBJECTS; obj++) {
			int f = objects[obj];
			// set object color
			glMaterialfv(GL_FRONT, GL_AMBIENT, colors[cessnaColors[obj - 1]]);
			glMaterialfv(GL_FRONT, GL_DIFFUSE, colors[cessnaColors[obj - 1]]);
			// draw faces of the object
			for (int i = objects[obj - 1]; i < f; i++) {
				glBegin(GL_POLYGON);
				for (int j = 0; j < MAX_FACE_POINTS; j++) {
					if (faces[i][j] != 0) {
						glNormal3fv(normals[faces[i][j] - 1]);	// set normal
						glVertex3fv(vertices[faces[i][j] - 1]);
					}
					else {
						break;
					}
				}
				glEnd();
			}
		}

		// if shooting, draw firing effect in front of the plane
		if (shooting) {
			glPushMatrix();
				glLineWidth(1.5);
				glBegin(GL_LINES);
				for (int i = 0; i < 20; i++) {  // draw 20 lines
					float angle = rand() % 360; // get random angle to draw line
					float size = (rand() % 200) / 1000.0; // get random length for the line

					// set color to white
					glMaterialfv(GL_FRONT, GL_AMBIENT, white);
					glMaterialfv(GL_FRONT, GL_DIFFUSE, white);
					glMaterialfv(GL_FRONT, GL_EMISSION, white);
					glVertex3f(-0.9, -0.15, 0); // set starting end at the center

					// set end color to yellow
					glMaterialfv(GL_FRONT, GL_AMBIENT, colors[0]);
					glMaterialfv(GL_FRONT, GL_DIFFUSE, colors[0]);
					glMaterialfv(GL_FRONT, GL_EMISSION, colors[0]);
					glVertex3f(-1, -0.15 + sin(angle * DEG_TO_RAD) * size, cos(angle * DEG_TO_RAD) * size); // draw end of line
				}
				glEnd();
			glPopMatrix();

			// reset emission material and line width
			glMaterialfv(GL_FRONT, GL_EMISSION, zeroMaterial);
			glLineWidth(1);
		}

		// draw the first propellor
		drawPropellor();
		// draw the second propellor on the opposite side
		glTranslatef(0, 0, -0.7);
		drawPropellor();

	glPopMatrix();

}

// Function: drawSetupScene
// Description: Draws the basic grid and origin marker. 
void drawBasicScene() {
	glPushMatrix();
		// draws the sphere in white
		glMaterialfv(GL_FRONT, GL_AMBIENT, white);
		glMaterialfv(GL_FRONT, GL_SPECULAR, zeroMaterial);
		glMaterialf(GL_FRONT, GL_SHININESS, noShininess);
		glMaterialfv(GL_FRONT, GL_DIFFUSE, white);
		glMaterialfv(GL_FRONT, GL_EMISSION, white);
		int resolution = 20;
		glutSolidSphere(0.05, resolution, resolution);

		// draws the x/y/z lines
		glMaterialfv(GL_FRONT, GL_EMISSION, zeroMaterial);
		glLineWidth(5);
		glBegin(GL_LINES);
			glNormal3f(0, 1, 0);
			glMaterialfv(GL_FRONT, GL_DIFFUSE, colors[5]);
			glVertex3f(0, 0, 0);
			glVertex3f(1, 0, 0);
			glMaterialfv(GL_FRONT, GL_DIFFUSE, colors[6]);
			glVertex3f(0, 0, 0);
			glVertex3f(0, 1, 0);
			glMaterialfv(GL_FRONT, GL_DIFFUSE, colors[1]);
			glVertex3f(0, 0, 0);
			glVertex3f(0, 0, 1);
		glEnd();

		// draws the grid
		glLineWidth(1);
		glTranslatef(-(float)GRID_SIZE / 2.0, -0.05, -(float)GRID_SIZE / 2.0); // center the grid
		glMaterialfv(GL_FRONT, GL_DIFFUSE, colors[4]); // set color to gray
		glBegin(GL_QUADS);
			glNormal3f(0, 1, 0);
			// draw each square as a quad
			for (int x = 0; x < GRID_SIZE; x++)
				for (int z = 0; z < GRID_SIZE; z++) {
					glVertex3f(x, 0, z);
					glVertex3f(x + 1, 0, z);
					glVertex3f(x + 1, 0, z + 1);
					glVertex3f(x, 0, z + 1);
				}
		glEnd();
	glPopMatrix();
}

// Function: createTexture
// Description: Reads and stores the textures.
void createTexture()
{
	FILE* fileID;
	int  maxValue;
	char headerLine[100];
	int red, green, blue;

	// get the sky texture
	fopen_s(&fileID, "sky08.ppm", "r"); // open the sky file
	fscanf_s(fileID, "%s", headerLine, 100); // read the first line
	fscanf_s(fileID, "%d %d %d", &skyImgWidth, &skyImgHeight, &maxValue); // read the next line that has the img width, height and max value

	for (int i = 0; i < skyImgWidth; i++)
	{
		for (int j = 0; j < skyImgHeight; j++) {
			// read in the rgb for each pixel
			fscanf_s(fileID, "%d %d %d", &red, &green, &blue);

			// store the red, green and blue data into the data array
			skyImg[i][j][0] = red;
			skyImg[i][j][1] = green;
			skyImg[i][j][2] = blue;
		}
	}

	fclose(fileID); // close the image file

	// get the sea texture
	fopen_s(&fileID, "sea02.ppm", "r"); // open the sea file
	fscanf_s(fileID, "%s", headerLine, 100); // read the first line
	fscanf_s(fileID, "%d %d %d", &seaImgWidth, &seaImgHeight, &maxValue); // read the next line that has the img width, height and max value

	for (int i = 0; i < seaImgWidth; i++)
	{
		for (int j = 0; j < seaImgHeight; j++) {
			// read in the rgb for each pixel
			fscanf_s(fileID, "%d %d %d", &red, &green, &blue);

			// store the red, green and blue data into the data array
			seaImg[i][j][0] = red;
			seaImg[i][j][1] = green;
			seaImg[i][j][2] = blue;
		}
	}

	fclose(fileID); // close the image file

	// get the mountain texture
	fopen_s(&fileID, "mount03.ppm", "r"); // open the mountain file
	fscanf_s(fileID, "%s", headerLine, 100); // read the first line
	fscanf_s(fileID, "%d %d %d", &mtImgWidth, &mtImgHeight, &maxValue); // read the next line that has the img width, height and max value

	for (int i = 0; i < mtImgWidth; i++)
	{
		for (int j = 0; j < mtImgHeight; j++) {
			// read in the rgb for each pixel
			fscanf_s(fileID, "%d %d %d", &red, &green, &blue);

			// store the red, green and blue data into the data array
			mtImg[i][j][0] = red;
			mtImg[i][j][1] = green;
			mtImg[i][j][2] = blue;
		}
	}

	fclose(fileID); // close the image file

	// bind the sea texture
	glGenTextures(1, &seaTexID);
	glBindTexture(GL_TEXTURE_2D, seaTexID);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, seaImgWidth, seaImgHeight, GL_RGB, GL_UNSIGNED_BYTE, seaImg);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	// bind the sky texture
	glGenTextures(1, &skyTexID);
	glBindTexture(GL_TEXTURE_2D, skyTexID);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, skyImgWidth, skyImgHeight, GL_RGB, GL_UNSIGNED_BYTE, skyImg);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	// bind the mountain texture
	glGenTextures(1, &mountTexID);
	glBindTexture(GL_TEXTURE_2D, mountTexID);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, mtImgWidth, mtImgHeight, GL_RGB, GL_UNSIGNED_BYTE, mtImg);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

}

// Function: drawSeaSky
// Description: Draw the sea/sky scene.
void drawSeaSky() {
	GLUquadric* quad = gluNewQuadric();  // create a quadric
	gluQuadricNormals(quad, GLU_SMOOTH); // set it so normals are computed for the quadric

	// set color to white
	glMaterialfv(GL_FRONT, GL_DIFFUSE, white);
	glMaterialfv(GL_FRONT, GL_AMBIENT, white);

	// draw fog if enabled
	if (fogOn)
		glEnable(GL_FOG);
	// set color of fog depending on if the fireworks are on
	if (!fireworksOn)
		glFogfv(GL_FOG_COLOR, fogColor[0]);
	else
		glFogfv(GL_FOG_COLOR, fogColor[1]);
	// set fog mode and density
	glFogf(GL_FOG_MODE, GL_EXP);
	glFogf(GL_FOG_DENSITY, 0.02);

	// enable and set to sea texture
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, seaTexID);
	gluQuadricTexture(quad, GLU_TRUE); // set it so textures are drawn on quadric
	glMaterialfv(GL_FRONT, GL_EMISSION, seaSkyEmissive); // make sea and sky emmissive
	
	// draw sea disk
	glPushMatrix();
		glRotatef(270, 1, 0, 0);
		gluDisk(quad, 0, 70, 70, 10);
	glPopMatrix();

	glDisable(GL_FOG); // turn off fog

	if (!starsOn) { // if stars aren't on, draw the regular sky
		glBindTexture(GL_TEXTURE_2D, skyTexID); // set to sky texture
		// draw sky as cylinder
		glPushMatrix();
			glTranslatef(0, 59, 0);
			glRotatef(90, 1, 0, 0);
			gluCylinder(quad, 69, 69, 60, 30, 20);
		glPopMatrix();
	}

	gluDeleteQuadric(quad); // delete the quadric
	glDisable(GL_TEXTURE_2D); // disable texturing
	glMaterialfv(GL_FRONT, GL_EMISSION, zeroMaterial); // turn off emissive material
}

// Function: getRandHeight
// Description: Returns a random height to vary the mountain vertices, depending on the level.
float getRandHeight(int level) {
	float levelFactor = pow(2, -(level - 1)); // the higher the level, the lesser the random amount
	float randHeight = ((float)(rand() % (randMax * 2)) - randMax) / 100.0; // get a random height
	return randHeight * levelFactor; // scale it by the level factor, return the random height
}

// Function: getMtColor
// Description: Compute color for a point on a mountain based on height.
void getMtColor(int x, int y, float mtHeight[MT_SIZE + 1][MT_SIZE + 1], float mtColors[MT_SIZE + 1][MT_SIZE + 1][3]) {
	float percentH = mtHeight[x][y] / (float)height; // get height of the point as percentage of total height

	if (percentH > mtColorCutoff) { // if higher than the cutoff, color should be white/gray
		// make color go from gray to white
		percentH = (percentH - mtColorCutoff) / (1 - mtColorCutoff);
		mtColors[x][y][0] = mtPallette[0][0] * (1 - percentH) + mtPallette[1][0] * percentH;
		mtColors[x][y][1] = mtPallette[0][1] * (1 - percentH) + mtPallette[1][1] * percentH;
		mtColors[x][y][2] = mtPallette[0][2] * (1 - percentH) + mtPallette[1][2] * percentH;
	}
	else { // else, mountain should go from dark green to green
		percentH = percentH / mtColorCutoff;
		mtColors[x][y][0] = mtPallette[2][0] * (1 - percentH) + mtPallette[3][0] * percentH;
		mtColors[x][y][1] = mtPallette[2][1] * (1 - percentH) + mtPallette[3][1] * percentH;
		mtColors[x][y][2] = mtPallette[2][2] * (1 - percentH) + mtPallette[3][2] * percentH;

		// add a chance to  add a random yellow coloration
		if (rand() % 100 < 50) {
			float randPercent = ((float)(rand() % 25)) / 100.0;
			mtColors[x][y][0] = mtColors[x][y][0] * (1 - randPercent) + mtPallette[4][0] * randPercent;
			mtColors[x][y][1] = mtColors[x][y][1] * (1 - randPercent) + mtPallette[4][1] * randPercent;
			mtColors[x][y][2] = mtColors[x][y][2] * (1 - randPercent) + mtPallette[4][2] * randPercent;
		}
	}

}

// Function: mtMid
// Description: Recursive method to compute heights for the middle points of the mountain grid. 
// Parameters: sX = start x coordinate, sY = start y coordinate, eX = end x coordinate, eY = end y coordinate
void mtMid(int sX, int sY, int eX, int eY, int level, float mtHeight[MT_SIZE + 1][MT_SIZE + 1]) {
	// get mid point of the square passed in
	int midX = floor((sX + eX) / 2.0); 
	int midY = floor((sY + eY) / 2.0);

	// get height for all the points
	mtHeight[midX][midY] = (mtHeight[sX][sY] + mtHeight[eX][eY] + mtHeight[sX][eY] + mtHeight[eX][sY]) / 4.0 + getRandHeight(level); 
	mtHeight[midX][sY] = (mtHeight[sX][sY] + mtHeight[eX][sY]) / 2.0 + getRandHeight(level);
	mtHeight[midX][eY] = (mtHeight[sX][eY] + mtHeight[eX][eY]) / 2.0 + getRandHeight(level);
	mtHeight[sX][midY] = (mtHeight[sX][sY] + mtHeight[sX][eY]) / 2.0 + getRandHeight(level);
	mtHeight[eX][midY] = (mtHeight[eX][sY] + mtHeight[eX][eY]) / 2.0 + getRandHeight(level);

	if (midX + 1 != eX && midX - 1 != sX && midY + 1 != eY && midY - 1 != sY) { // if we can still go a level deeper...
		// call mtMid on the next 4 smaller quadrants
		mtMid(sX, sY, midX, midY, level + 1, mtHeight);
		mtMid(midX, sY, eX, midY, level + 1, mtHeight);
		mtMid(sX, midY, midX, eY, level + 1, mtHeight);
		mtMid(midX, midY, eX, eY, level + 1, mtHeight);
	}
	// fill in values when grid size can't be properly halved
	else if (midX + 1 != eX && midY + 1 != eY) {
		mtMid(midX, midY, eX, eY, level, mtHeight);
	}
	else if (midY + 1 != eY) {
		mtMid(sX, midY, eX, eY, level, mtHeight);
	}
	else if (midX + 1 != eX) {
		mtMid(midX, sY, eX, eY, level, mtHeight);
	}

}

// Function: createMtNormals
// Description: Compute normals for the points of the mountain.
void createMtNormals(float mtHeight[MT_SIZE + 1][MT_SIZE + 1], float mtVertNormals[MT_SIZE + 1][MT_SIZE + 1][3]) {
	// compute normals for the square faces
	float mtNormals[MT_SIZE][MT_SIZE][3];
	float u[3];
	float v[3];
	for (int i = 0; i < MT_SIZE; i++) {
		for (int j = 0; j < MT_SIZE; j++) {
			u[0] = 0;
			u[1] = mtHeight[i][j + 1] - mtHeight[i][j];
			u[2] = 1;
			v[0] = 1;
			v[1] = mtHeight[i + 1][j] - mtHeight[i][j];
			v[2] = 0;
			mtNormals[i][j][0] = u[1] * v[2] - u[2] * v[1];
			mtNormals[i][j][1] = u[2] * v[0] - u[0] * v[2];
			mtNormals[i][j][2] = u[0] * v[1] - u[1] * v[0];
		}
	}

	// compute normals for the vertices
	for (int i = 0; i <= MT_SIZE; i++) {
		for (int j = 0; j <= MT_SIZE; j++) {
			float magnitude = 0;
			// add up normals of all the squares adjacent to the vertex
			if (i > 0) {
				if (j > 0) {
					mtVertNormals[i][j][0] += mtNormals[i - 1][j - 1][0];
					mtVertNormals[i][j][1] += mtNormals[i - 1][j - 1][1];
					mtVertNormals[i][j][2] += mtNormals[i - 1][j - 1][2];
					magnitude += sqrtf(powf(mtNormals[i - 1][j - 1][0], 2) + powf(mtNormals[i - 1][j - 1][1], 2) + powf(mtNormals[i - 1][j - 1][2], 2));
				}
				if (j < MT_SIZE) {
					mtVertNormals[i][j][0] += mtNormals[i - 1][j][0];
					mtVertNormals[i][j][1] += mtNormals[i - 1][j][1];
					mtVertNormals[i][j][2] += mtNormals[i - 1][j][2];
					magnitude += sqrtf(powf(mtNormals[i - 1][j][0], 2) + powf(mtNormals[i - 1][j][1], 2) + powf(mtNormals[i - 1][j][2], 2));
				}
			}
			if (i < MT_SIZE) {
				if (j > 0) {
					mtVertNormals[i][j][0] += mtNormals[i][j - 1][0];
					mtVertNormals[i][j][1] += mtNormals[i][j - 1][1];
					mtVertNormals[i][j][2] += mtNormals[i][j - 1][2];
					magnitude += sqrtf(powf(mtNormals[i][j - 1][0], 2) + powf(mtNormals[i][j - 1][1], 2) + powf(mtNormals[i][j - 1][2], 2));
				}
				if (j < MT_SIZE) {
					mtVertNormals[i][j][0] += mtNormals[i][j][0];
					mtVertNormals[i][j][1] += mtNormals[i][j][1];
					mtVertNormals[i][j][2] += mtNormals[i][j][2];
					magnitude += sqrtf(powf(mtNormals[i][j][0], 2) + powf(mtNormals[i][j][1], 2) + powf(mtNormals[i][j][2], 2));
				}
			}
			// divide by magnitude to get unit vector
			mtVertNormals[i][j][0] = mtVertNormals[i][j][0] / magnitude;
			mtVertNormals[i][j][1] = mtVertNormals[i][j][1] / magnitude;
			mtVertNormals[i][j][2] = mtVertNormals[i][j][2] / magnitude;
		}
	}
}

// Function: createMountain
// Description: Create values to make mountain.
void createMountain(float mtHeight[MT_SIZE + 1][MT_SIZE + 1]) {
	// initialize mountain height array to 0
	for (int i = 0; i <= MT_SIZE; i++) {
		for (int j = 0; j <= MT_SIZE; j++) {
			mtHeight[i][j] = 0;
		}
	}

	// get the halfway point of the grid
	int half = floor(MT_SIZE / 2);

	mtHeight[half][half] = height; // set the middle point to the initial height

	// compute heights for the four quadrants of the grid.
	mtMid(0, 0, half, half, 2, mtHeight);
	mtMid(half, 0, MT_SIZE, half, 2, mtHeight);
	mtMid(0, half, half, MT_SIZE, 2, mtHeight);
	mtMid(half, half, MT_SIZE, MT_SIZE, 2, mtHeight);
}

// Function: createMountains
// Description: Creates info for three mountains.
void createMountains() {
	// create the first mountain height, colors and normals for every vertex
	createMountain(mt1Height);
	for (int i = 0; i <= MT_SIZE; i++) {
		for (int j = 0; j <= MT_SIZE; j++) {
			getMtColor(i, j, mt1Height, mt1Colors);
		}
	}
	createMtNormals(mt1Height, mt1VertNormals);

	// create the second mountain height, colors and normals for every vertex
	createMountain(mt2Height);
	for (int i = 0; i <= MT_SIZE; i++) {
		for (int j = 0; j <= MT_SIZE; j++) {
			getMtColor(i, j, mt2Height, mt2Colors);
		}
	}
	createMtNormals(mt2Height, mt2VertNormals);

	// create the third mountain height, colors and normals for every vertex
	createMountain(mt3Height);
	for (int i = 0; i <= MT_SIZE; i++) {
		for (int j = 0; j <= MT_SIZE; j++) {
			getMtColor(i, j, mt3Height, mt3Colors);
		}
	}
	createMtNormals(mt3Height, mt3VertNormals);
}

// Function: drawMountain
// Description: Draws a mountain.
void drawMountain(float mtHeight[MT_SIZE + 1][MT_SIZE + 1], float mtVertNormals[MT_SIZE + 1][MT_SIZE + 1][3], float mtColors[MT_SIZE + 1][MT_SIZE + 1][3], float mtPlacement[6]) {
	glPushMatrix();
		glLineWidth(1);
		// scale and move mountain to correct position
		glScalef(mtPlacement[3], mtPlacement[4], mtPlacement[5]);
		glTranslatef(mtPlacement[0], mtPlacement[1], mtPlacement[2]);

		if (!mountTexOn) { // if not mountain texture not on...
			// set no specular and shininess
			glMaterialfv(GL_FRONT, GL_SPECULAR, zeroMaterial);
			glMaterialf(GL_FRONT, GL_SHININESS, noShininess);

			glBegin(GL_QUADS);
			// draw the mountain quads
			for (int i = 0; i < MT_SIZE; i++) {
				for (int j = 0; j < MT_SIZE; j++)
				{
					// set normals and colors for each vertex
					glNormal3fv(mtVertNormals[i][j]);				
					glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mtColors[i][j]);
					glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mtColors[i][j]);
					glVertex3f(i, mtHeight[i][j], j);

					glNormal3fv(mtVertNormals[i + 1][j]);
					glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mtColors[i + 1][j]);
					glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mtColors[i + 1][j]);
					glVertex3f(i + 1, mtHeight[i + 1][j], j);

					glNormal3fv(mtVertNormals[i + 1][j + 1]);
					glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mtColors[i + 1][j + 1]);
					glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mtColors[i + 1][j + 1]);
					glVertex3f(i + 1, mtHeight[i + 1][j + 1], j + 1);

					glNormal3fv(mtVertNormals[i][j + 1]);
					glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mtColors[i][j + 1]);
					glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mtColors[i][j + 1]);
					glVertex3f(i, mtHeight[i][j + 1], j + 1);
				}
			}
			glEnd();
		}
		else { // else, draw with texture
			// enable and set texture to mountain image
			glEnable(GL_TEXTURE_2D);
			glBindTexture(GL_TEXTURE_2D, mountTexID);
			glBegin(GL_QUADS);
				glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, white);
				for (int i = 0; i < MT_SIZE; i++) {
					for (int j = 0; j < MT_SIZE; j++) {
						// draw each vertex, setting normal and tex coordinate for each
						glNormal3fv(mtVertNormals[i][j]);
						glTexCoord2f((float)i / (MT_SIZE - 1), (float)j / (MT_SIZE - 1));
						glVertex3f(i, mtHeight[i][j], j);

						glNormal3fv(mtVertNormals[i + 1][j]);
						glTexCoord2f((float)(i + 1) / (MT_SIZE - 1), (float)j / (MT_SIZE - 1));
						glVertex3f(i + 1, mtHeight[i + 1][j], j);

						glNormal3fv(mtVertNormals[i + 1][j + 1]);
						glTexCoord2f((float)(i + 1) / (MT_SIZE - 1), (float)(j + 1) / (MT_SIZE - 1));
						glVertex3f(i + 1, mtHeight[i + 1][j + 1], j + 1);

						glNormal3fv(mtVertNormals[i][j + 1]);
						glTexCoord2f((float)i / (MT_SIZE - 1), (float)(j + 1) / (MT_SIZE - 1));
						glVertex3f(i, mtHeight[i][j + 1], j + 1);
					}
				}	
			glEnd();
			glDisable(GL_TEXTURE_2D); // disable texturing
		}
	glPopMatrix();
}

// Function: drawsMountains
// Description: Draws three mountains.
void drawMountains() {
	// draws mountain, passing in arrays for heigh, normals, colors and placement
	drawMountain(mt1Height, mt1VertNormals, mt1Colors, mtPlacement[0]);
	drawMountain(mt2Height, mt2VertNormals, mt2Colors, mtPlacement[1]);
	drawMountain(mt3Height, mt3VertNormals, mt3Colors, mtPlacement[2]);
}

// Function: drawArrow
// Description: Draws a green arrow pointing to the origin.
void drawArrow() {
	glPushMatrix();
		// get angle arrow needs to rotate to point to origin 
		float x = lookAt[0], y = lookAt[2];
		float angle = atan(x / y);
		angle /= DEG_TO_RAD;

		// get size arrow should be scaled by
		float sizeVar = sin(arrowPulse * PI);
		float size = 0.03 * sizeVar + 0.02 * (1.0 - sizeVar);

		glTranslatef(x, lookAt[1] - 0.21, y); // move arrow to be above plane
		glScalef(size, size, size); // scale arrow

		// rotate arrow
		if (y > 0)
			glRotatef(angle, 0, 1, 0);
		else
			glRotatef(180 + angle, 0, 1, 0);

		glTranslatef(0, 0, -2.5); // move arrow to be centered at 0,0

		GLfloat green[3] = { 0,1,0 };		// color for the flat sides of the arrow
		GLfloat darkGreen[3] = { 0,0.4,0 }; // color for the sides of the arrow

		glBegin(GL_QUADS);
			// set color and draw the sides of the arrow
			glMaterialfv(GL_FRONT, GL_DIFFUSE, darkGreen);
			glMaterialfv(GL_FRONT, GL_EMISSION, darkGreen);
			glVertex3f(1, 0, 5);
			glVertex3f(1, 0, 2);
			glVertex3f(1, 0.4, 2);
			glVertex3f(1, 0.4, 5);

			glVertex3f(-1, 0, 5);
			glVertex3f(-1, 0, 2);
			glVertex3f(-1, 0.4, 2);
			glVertex3f(-1, 0.4, 5);

			glVertex3f(-2, 0, 2);
			glVertex3f(0, 0, 0);
			glVertex3f(0, 0.4, 0);
			glVertex3f(-2, 0.4, 2);

			glVertex3f(2, 0, 2);
			glVertex3f(0, 0, 0);
			glVertex3f(0, 0.4, 0);
			glVertex3f(2, 0.4, 2);

			glVertex3f(-2, 0, 2);
			glVertex3f(-1, 0, 2);
			glVertex3f(-1, 0.4, 2);
			glVertex3f(-2, 0.4, 2);

			glVertex3f(2, 0, 2);
			glVertex3f(1, 0, 2);
			glVertex3f(1, 0.4, 2);
			glVertex3f(2, 0.4, 2);

			glVertex3f(-1, 0, 5);
			glVertex3f(1, 0, 5);
			glVertex3f(1, 0.4, 5);
			glVertex3f(-1, 0.4, 5);

			// set color and draw the arrow shape
			glMaterialfv(GL_FRONT, GL_DIFFUSE, green);
			glMaterialfv(GL_FRONT, GL_EMISSION, green);
			glVertex3f(1, 0, 5);
			glVertex3f(-1, 0, 5);
			glVertex3f(-1, 0, 2);
			glVertex3f(1, 0, 2);

			glVertex3f(1, 0.4, 5);
			glVertex3f(-1, 0.4, 5);
			glVertex3f(-1, 0.4, 2);
			glVertex3f(1, 0.4, 2);
		glEnd();
		glBegin(GL_TRIANGLES);
			glVertex3f(0, 0.4, 0);
			glVertex3f(-2, 0.4, 2);
			glVertex3f(2, 0.4, 2);

			glVertex3f(0, 0, 0);
			glVertex3f(-2, 0, 2);
			glVertex3f(2, 0, 2);
		glEnd();

	glPopMatrix();
}

// Function: createFirework
// Description: Creates info for a firework.
void createFirework(struct firework* firework) {
	firework->time = 0; // reset time to 0
	// set a random point near the origin for the center
	firework->center[0] = (rand() % 20) - 10;
	firework->center[1] = ((rand() % 3) + 2);
	firework->center[2] = (rand() % 20) - 10;

	int randColor = rand() % FIREWORK_COLORS; // choose a number to get a random color
	// set the first color
	firework->color[0][0] = fireworkColors[randColor][0];
	firework->color[0][1] = fireworkColors[randColor][1];
	firework->color[0][2] = fireworkColors[randColor][2];
	// set the second color as the color adjacent to the first
	firework->color[1][0] = fireworkColors[(randColor + 1) % FIREWORK_COLORS][0];
	firework->color[1][1] = fireworkColors[(randColor + 1) % FIREWORK_COLORS][1];
	firework->color[1][2] = fireworkColors[(randColor + 1) % FIREWORK_COLORS][2];

	firework->speed = ((rand() % 50) + 50.0) / 10000.0;  // get random value for speed the firework should grow and disappear
	firework->radius = ((rand() % 150) + 100.0) / 100.0; // get random radius for the size of firework
}

// Function: drawFirework
// Description: Draw a firework.
void drawFirework(struct firework firework, int light) {
	glPushMatrix();
		
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // set transparency func
		// set specular and shininess to none
		glMaterialfv(GL_FRONT, GL_SPECULAR, zeroMaterial);
		glMaterialf(GL_FRONT, GL_SHININESS, noShininess);

		GLfloat fadeVal = sin(firework.time * PI); // how faded out the firework light should be
		// get colors for the light of the firework
		GLfloat fireworkAmbient[] = { 0.0, 0.0, 0.0, 0.0 };
		GLfloat fireworkDiffuse[] = { firework.color[0][0] * 0.1 * fadeVal, firework.color[0][1] * 0.1 * fadeVal, firework.color[0][2] * 0.1 * fadeVal, 0.0 };
		GLfloat fireworkSpecular[] = { firework.color[0][0] * 0.5 * fadeVal, firework.color[0][1] * 0.5 * fadeVal, firework.color[0][2] * 0.5 * fadeVal, 0.0 };

		// set firework light
		glLightfv(light, GL_AMBIENT, fireworkAmbient);
		glLightfv(light, GL_SPECULAR, fireworkSpecular);
		glLightfv(light, GL_DIFFUSE, fireworkDiffuse);
		glEnable(light);

		// move firework to right point
		GLfloat pos[] = { 0,0,0 };
		glTranslatef(firework.center[0], firework.center[1], firework.center[2]);
		glLightfv(light, GL_POSITION, pos);

		float radius = firework.radius; // get radius
		GLboolean altColor = TRUE; // var to color the firework two colors

		// draw firework as a number of lines stretching out to points of a sphere
		for (int i = 0; i <= 360; i += 24) {
			for (int j = 0; j <= 360; j += 24) {

				glBegin(GL_LINES);
					// draw center end of line
					float sColor[4];
					sColor[0] = firework.color[altColor][0];
					sColor[1] = firework.color[altColor][1];
					sColor[2] = firework.color[altColor][2];
					sColor[3] = 0;
					glMaterialfv(GL_FRONT, GL_DIFFUSE, sColor);
					glMaterialfv(GL_FRONT, GL_AMBIENT, sColor);
					glMaterialfv(GL_FRONT, GL_EMISSION, sColor);
					glVertex3f(0, 0, 0);

					// draw outer end of line
					float eColor[4];
					eColor[0] = firework.color[altColor][0];
					eColor[1] = firework.color[altColor][1];
					eColor[2] = firework.color[altColor][2];
					eColor[3] = fadeVal;
					glMaterialfv(GL_FRONT, GL_DIFFUSE, eColor);
					glMaterialfv(GL_FRONT, GL_AMBIENT, eColor);
					glMaterialfv(GL_FRONT, GL_EMISSION, eColor);
					glVertex3f((radius * cos(i * DEG_TO_RAD)) * cos(j * DEG_TO_RAD) * firework.time, 
							   (radius * cos(i * DEG_TO_RAD)) * sin(j * DEG_TO_RAD) * firework.time, radius * sin(i * DEG_TO_RAD) * firework.time);
					
					altColor = !altColor; // toggle altColor so next line is another color
				glEnd();
			}
		}

		// if not paused...
		if (!paused) {
			// randomly draw a number of dots to give fireworks a sparkle effect
			glPointSize(2);
			glBegin(GL_POINTS);
				for (int i = 0; i <= 360; i += 12) {
					for (int j = 0; j <= 360; j += 12) {
						glMaterialfv(GL_FRONT, GL_DIFFUSE, white);
						glMaterialfv(GL_FRONT, GL_AMBIENT, white);
						glMaterialfv(GL_FRONT, GL_EMISSION, white);
						if (rand() % (int)(2000 - 1000 * fadeVal) == 0)
							glVertex3f((radius * cos(i * DEG_TO_RAD)) * cos(j * DEG_TO_RAD) * ((rand() % 100) / 100.0) * firework.time,
								(radius * cos(i * DEG_TO_RAD)) * sin(j * DEG_TO_RAD) * ((rand() % 100) / 100.0) * firework.time,
								radius * sin(i * DEG_TO_RAD) * ((rand() % 100) / 100.0) * firework.time);
					}
				}
			glEnd();
		}
	glPopMatrix();

	// reset point size and set emission material to zero
	glPointSize(1);
	glMaterialfv(GL_FRONT, GL_EMISSION, zeroMaterial);
}

// Function: drawFireworks
// Description: Draw all fireworks.
void drawFireworks() {
	glEnable(GL_BLEND); // enable transparency
	for (int i = 0; i < FIREWORK_NUM; i++) {
		drawFirework(fireworks[i], GL_LIGHT1 + i); // draw each firework, pass in the light number it will use
	}
	glDisable(GL_BLEND); // disable transparency

}

// Function: setDayNight
// Description: Sets values for lights and sea/sky emmissive.
void setDayNight() {
	//
	GLfloat ambientLight[] = { 0.0, 0.0, 0.0, 0.0 };
	GLfloat specularLight[] = { 1.0, 1.0, 1.0, 0.0 };
	GLfloat diffuseLight[4];
	if (!fireworksOn) { // if fireworks are not on, it is day
		// set diffuse main light to white
		diffuseLight[0] = 1;
		diffuseLight[1] = 1;
		diffuseLight[2] = 1;
		diffuseLight[3] = 0;

		// set sea/sky to be full emissive
		seaSkyEmissive[0] = 1;
		seaSkyEmissive[1] = 1;
		seaSkyEmissive[2] = 1;

		// disable the firework lights
		glDisable(GL_LIGHT1);
		glDisable(GL_LIGHT2);
		glDisable(GL_LIGHT3);
		glDisable(GL_LIGHT4);
		glDisable(GL_LIGHT5);
		glDisable(GL_LIGHT6);
		glDisable(GL_LIGHT7);
	}
	else { // else, the fireworks are on and it is night
		// set diffuse main light to be darker
		diffuseLight[0] = 0.1;
		diffuseLight[1] = 0.1;
		diffuseLight[2] = 0.1;
		diffuseLight[3] = 0;

		// set specular main light to be darker
		specularLight[0] = 0.1;
		specularLight[1] = 0.1;
		specularLight[2] = 0.1;

		// set sea/sky emissive to be darker
		seaSkyEmissive[0] = 0.1;
		seaSkyEmissive[1] = 0.1;
		seaSkyEmissive[2] = 0.1;
	}

	// set the main light
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
	glLightfv(GL_LIGHT0, GL_SPECULAR, diffuseLight);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, specularLight);
	glEnable(GL_LIGHT0);
}

// Function: createShot
// Description: Create info for a new shot.
void createShot(struct shot* shot) {
	// get start point for the shot, in front of the plane
	shot->start[0] = lookAt[0];
	shot->start[1] = lookAt[1] - 0.27;
	shot->start[2] = lookAt[2];

	// get end point for the shot, straight ahead from the plane
	shot->end[0] = shot->start[0] + cos(turn * DEG_TO_RAD)*20;
	shot->end[1] = shot->start[1];
	shot->end[2] = shot->start[2] + sin(turn * DEG_TO_RAD)*20;
	
	shot->time = 0; // reset time to 0
}

// Function: drawShot
// Description: Draws a shot.
void drawShot(struct shot shot) {
	glLineWidth(3*(1-shot.time)); // make line thinner the longer this shot has existed
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // set transparency func

	glPushMatrix();
		// get point for the start and end of the line
		float end[3] = {shot.end[0] * shot.time + shot.start[0] *(1-shot.time) ,
						shot.end[1] , 
						shot.end[2]*shot.time + shot.start[2] * (1 - shot.time) };
		float start[3] = {	shot.end[0] * (0.01+shot.time) + shot.start[0] * (1 - (shot.time +0.01)) , 
							shot.start[1] , 
							shot.end[2] * (0.01+shot.time) + shot.start[2] * (1 - (shot.time+0.01)) };
		float color[4] = {0.98,0.97,0.4, 1-shot.time}; // color of the shot, fades out the longer the shot has existed
		// draw line
		glBegin(GL_LINES);
			glMaterialfv(GL_FRONT, GL_DIFFUSE, color);
			glMaterialfv(GL_FRONT, GL_EMISSION, color); // make shot emissive so it can be seen
			glVertex3fv(start);
			glVertex3fv(end);
		glEnd();		
	glPopMatrix();

	// reset line width and emission material
	glMaterialfv(GL_FRONT, GL_EMISSION, zeroMaterial);
	glLineWidth(1);
}

// Function: drawShots
// Description: Draws all the shots.
void drawShots() {
	glEnable(GL_BLEND);
	for (int i = 0; i < MAX_SHOTS; i++) {
		if (shots[i].time != -1) { // if time is -1, shot is not active, do not draw it
			drawShot(shots[i]);
		}
	}
	glDisable(GL_BLEND);
}

// Function: createStars
// Description: Create coordinates for every star.
void createStars() {
	// create coordinates for every star
	for (int i = 0; i < STARS_MAX; i++) {
		float randAngleA = (rand() % 3600) / 10.0;
		float randAngleB = (rand() % 3600) / 10.0;
		stars[i][0] = cos(randAngleA * DEG_TO_RAD)* cos(randAngleB * DEG_TO_RAD);
		stars[i][1] = fabsf(cos(randAngleA * DEG_TO_RAD)* sin(randAngleB * DEG_TO_RAD));
		stars[i][2] = sin(randAngleA * DEG_TO_RAD);
	}
}

// Function: drawStars
// Description: Draws all the stars.
void drawStars() {
	GLUquadric* quad = gluNewQuadric();  // create a quadric
	gluQuadricNormals(quad, GLU_SMOOTH); // set it so normals are computed for the quadric

	// set color to black for the night sky
	GLfloat black[] = { 0,0,0 };
	glMaterialfv(GL_FRONT, GL_DIFFUSE, black);
	glMaterialfv(GL_FRONT, GL_AMBIENT, black);
	
	// draw night sky as a sphere
	GLint radius;
	if (seaSkyOn)
		radius = 69;
	else
		radius = 50;
	gluSphere(quad, radius, radius/2, radius/2);

	// draw stars along sphere
	glPointSize(1.3);
	GLfloat defaultBright[] = { 0.6,0.6,0.6 };
	glBegin(GL_POINTS);
		for (int i = 0; i < STARS_MAX; i++) {
			// have a chance for the star change brightness, so it looks like they're twinkling
			if (rand() % 3 == 0 && !paused) {
				GLfloat brightness = (rand() % 80) / 100.0;
				GLfloat color[] = { brightness, brightness, brightness };
				glMaterialfv(GL_FRONT, GL_DIFFUSE, color);
				glMaterialfv(GL_FRONT, GL_AMBIENT, color);
				glMaterialfv(GL_FRONT, GL_EMISSION, color);
			}
			else {
				glMaterialfv(GL_FRONT, GL_DIFFUSE, defaultBright);
				glMaterialfv(GL_FRONT, GL_AMBIENT, defaultBright);
				glMaterialfv(GL_FRONT, GL_EMISSION, defaultBright);
			}

			glVertex3f(stars[i][0]*(radius-0.5), stars[i][1] * (radius-0.5), stars[i][2] * (radius-0.5)); // draw star
		}
	glEnd();

	// reset point size, emissive, and delete quadric
	glPointSize(1);
	glMaterialfv(GL_FRONT, GL_EMISSION, zeroMaterial);
	gluDeleteQuadric(quad);
}

// Function: myDisplay
// Description: Display callback, clears frame buffer and depth buffer, draws plane scene.
void myDisplay(void)
{
	// draw as wireframe or filled based on toggle
	if (wireframeOn)
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	else
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glShadeModel(GL_SMOOTH); // use smooth shading
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// clear the screen and depth buffer
	glLoadIdentity(); // load the identity matrix

	if (!paused) { // if not paused, set camera to one of the cam modes
		if (camMode == 0)		// if cam mode 0, default mode, view from behind, slightly above, plane
			gluLookAt(camPos[0], camPos[1], camPos[2], lookAt[0], lookAt[1], lookAt[2], 0, 1, 0);
		else if (camMode == 1)	// if cam mode 1, view from origin, looking at place
			gluLookAt(0, camPos[1], 0, camPos[0], camPos[1], camPos[2], 0, 1, 0);
		else if (camMode == 2)	// if cam mode 2, view from straight above plane
			gluLookAt(camPos[0], camPos[1]+3.0, camPos[2], lookAt[0], lookAt[1], lookAt[2], 0,1,0);
		else if (camMode == 3)	// if cam mode 3, view of origin from slightly further back
			gluLookAt(30, 2, 0, 0, 0, 0, 0, 1, 0);
	}
	else 
		gluLookAt(pauseCamPos[0], pauseCamPos[1], pauseCamPos[2], pauseCamLook[0], pauseCamLook[1], pauseCamLook[2], 0, 1, 0); // else, use pause cam

	// position main light
	glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

	// reset materials and line width
	glMaterialfv(GL_FRONT, GL_AMBIENT, zeroMaterial);
	glMaterialfv(GL_FRONT, GL_SPECULAR, zeroMaterial);
	glMaterialf(GL_FRONT, GL_SHININESS, noShininess);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, white);
	glMaterialfv(GL_FRONT, GL_EMISSION, zeroMaterial);
	glLineWidth(1);

	drawCessna(); // draw the plane 

	// draw arrow if it is on
	if (arrowOn)
		drawArrow();

	if (!seaSkyOn) // draw the basic grid if sea/sky is not on
		drawBasicScene();
	else { // draw sea/sky if it is on, draw mountains if they are on
		drawSeaSky();
		if (mountOn)
			drawMountains();
	}

	// draw stars if they are on
	if (starsOn)
		drawStars();

	// draw fireworks if they are on
	if (fireworksOn)
		drawFireworks();

	drawShots(); // draw shots

	glutSwapBuffers(); // swap drawing buffers
}

// Function: initializeGL
// Description: Initializes rendering context. 
void initializeGL(void)
{
	// set the global ambient light level
	GLfloat globalAmbientLight[] = { 0.3, 0.3, 0.3, 1.0 };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbientLight);

	// define the light color and intensity
	GLfloat ambientLight[] = { 0.0, 0.0, 0.0, 0.0 };
	GLfloat diffuseLight[] = { 1.0, 1.0, 1.0, 0.0 };
	GLfloat specularLight[] = { 1.0, 1.0, 1.0, 0.0 };

	// define the color and intensity for the main light
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
	glLightfv(GL_LIGHT0, GL_SPECULAR, diffuseLight);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, specularLight);

	glEnable(GL_LIGHTING); 	// enable lighting 
	glEnable(GL_LIGHT0); 	// enable light 0

	glEnable(GL_DEPTH_TEST); 	// turn on depth testing
	glEnable(GL_NORMALIZE);		// make sure the normals are unit vectors
}

// Function: myResize
// Description: Handles window resize.
void myResize(int newWidth, int newHeight)
{
	winW = newWidth; 	// update to new width
	winH = newHeight; 	// update to new height

	glViewport(0, 0, winW, winH); 	// update the viewport to still be all of the window
	glMatrixMode(GL_PROJECTION); 	// change into projection mode
	glLoadIdentity(); 	// load the identity matrix
	gluPerspective(45, (float)winW / (float)winH, 0.1, 300); 	// gluPerspective(fovy, aspect, near, far)
	glMatrixMode(GL_MODELVIEW); // change back into model view mode
}

// Function: myKeys
// Description: Handles keyboard key presses.
void myKeys(unsigned char key, int x, int y)
{
	if ((key == 'W') || (key == 'w'))		// toggle wireframe mode
		wireframeOn = !wireframeOn;
	else if ((key == 'Q') || (key == 'q'))	// close window
		glutDestroyWindow(1);
	else if ((key == 'F') || (key == 'f'))	// toggle fullscreen
		glutFullScreenToggle();
	else if ((key == 'S') || (key == 's'))	// toggle sea/sky scene
		seaSkyOn = !seaSkyOn;
	else if ((key == 'm' || key == 'M') && seaSkyOn) // toggle mountain if on sea/sky scene
		mountOn = !mountOn;
	else if ((key == 't' || key == 'T') && seaSkyOn && mountOn) // toggle mountain texture if mountain is on
		mountTexOn = !mountTexOn;
	else if ((key == 'b') || (key == 'B'))	// toggle fog
		fogOn = !fogOn;
	else if ((key == 'p') || (key == 'P')) { // pause scene
		paused = !paused;
		camMode = 0;		// reset camera mode to default
		shooting = FALSE;	// shot shooting
		// set pause came to current cam position
		pauseCamPos[0] = camPos[0];
		pauseCamPos[1] = camPos[1];
		pauseCamPos[2] = camPos[2];
		pauseCamLook[0] = lookAt[0];
		pauseCamLook[1] = lookAt[1];
		pauseCamLook[2] = lookAt[2];
		pauseCamRotate = 0;	// reset pause cam rotate
		pZoom = 1; // reset pause zoom
	}
	else if ((key == 'n') || (key == 'N')) { // toggle fireworks/night scene
		fireworksOn = !fireworksOn;
		for (int i = 0; i < FIREWORK_NUM; i++) { // create new fireworks
			createFirework(&fireworks[i]);
		}
		setDayNight(); // set lighting
		if (!fireworksOn)
			starsOn = FALSE;
	}
	else if ((key == 'c' || key == 'C') && !paused) { // change cam mode if not paused
		camMode = (camMode + 1) % CAM_MODES;
	}
	else if ((key == 'o') || (key == 'O')) { // toggle arrow
		arrowOn = !arrowOn;
	}
	else if ((key == 'r' || key == 'R') && fireworksOn) { // toggle stars
		starsOn = !starsOn;
	}
	glutPostRedisplay();
}

// Function: myIdle
// Description: Handles idle animation.
void myIdle() {
	if (!paused) { // if not paused
		propRotate += 10; // rotate the propellor
		if (propRotate > 360) propRotate -= 360;

		turn += ((GLfloat)mouseX / (GLfloat)winW) * 1000;  // change direction of plane based on mouse position
		if (turn > 360) turn -= 360.0;
		if (turn < -360) turn += 360.0;

		// change cam position based on turn, multiplied by cessna speed to move forwards
		camPos[0] += cos(turn * DEG_TO_RAD) * cessnaSpeed;
		camPos[2] += sin(turn * DEG_TO_RAD) * cessnaSpeed;
		// make lookAt a point slightly in front of camera
		lookAt[0] = camPos[0] + cos(turn * DEG_TO_RAD);
		lookAt[2] = camPos[2] + sin(turn * DEG_TO_RAD);

		if (fireworksOn) { // update fireworks
			for (int i = 0; i < FIREWORK_NUM; i++) {
				fireworks[i].time += fireworks[i].speed; // update time of each firework
				if (fireworks[i].time > 1) // if firework time is over 1, firework is done, make a new onw
					createFirework(&fireworks[i]);
			}
		}

		for (int i = 0; i < MAX_SHOTS; i++) { // update shots
			if (shots[i].time != -1) { // if time is -1, shot is inactive. If it is active, update time
				shots[i].time += 0.03;
			}
			if (shots[i].time > 1) { // if time is over 1, shot is over, make inactive
				shots[i].time = -1;
			}
		}

		if (shooting) { // if shooting, create new shots
			if (stagger % 4 == 0) { // create new shots only at intervals
				stagger = 1;
				for (int i = 0; i < MAX_SHOTS; i++) { // find an index to make a new shot
					if (shots[i].time == -1) {
						createShot(&shots[i]);
						break;
					}
				}
			}
			else { 
				stagger++;
			}
		}

		// if arrow on, update arrowPulse so it grows and shrinks
		if (arrowOn) {
			arrowPulse += 0.03;
			if (arrowPulse > 1) arrowPulse = 0;
		}
	}
	else { // if paused, set pause cam
		pauseCamPos[0] = (pauseCamLook[0] + cos((180 + turn + pauseCamRotate) * DEG_TO_RAD)*pZoom);
		pauseCamPos[2] = (pauseCamLook[2] + sin((180 + turn + pauseCamRotate) * DEG_TO_RAD)*pZoom);
	}
		
	glutPostRedisplay();
}

// Function: myPassiveMouse
// Description: Handles mouse movement when button not clicked.
void myPassiveMouse(int x, int y) {
	if (!paused) { // if not paused, update mouseX and Y coordinate
		mouseX = 2 * ((GLfloat)x / (GLfloat)winW) - 1;	// map x to drawing coordinates
		mouseY = (GLfloat)winH - (GLfloat)y;			// invert mouse Y position
		mouseY = 2 * (mouseY / (GLfloat)winH) - 1;		// map y to drawing coordinates
	}

	glutPostRedisplay();
}

// Function: myMotionFunc
// Description: Handles mouse movement when button is clicked.
void myMotionFunc(int x, int y) {
	if (paused) { // if not paused... 
		GLfloat mouseX = 2 * ((GLfloat)x / (GLfloat)winW) - 1;	// map x to drawing coordinates
		GLfloat mouseY = (GLfloat)winH - (GLfloat)y;			// invert mouse Y position
		mouseY = 2 * (mouseY / (GLfloat)winH) - 1;				// map y to drawing coordinates

		pauseCamRotate += ((GLfloat)(clickX-mouseX) / (GLfloat)winW)* 100000 ; // update pause cam rotate based on where the mouse is and where the last click was
		if (pauseCamRotate > 360) pauseCamRotate -= 360.0;
		if (pauseCamRotate < -360) pauseCamRotate += 360.0;

		clickX = mouseX; // make this click the most recent click
	}
	else { // if not paused, treat like idle mouse movement
		mouseX = 2 * ((GLfloat)x / (GLfloat)winW) - 1;	// map x to drawing coordinates
		mouseY = (GLfloat)winH - (GLfloat)y;			// invert mouse Y position
		mouseY = 2 * (mouseY / (GLfloat)winH) - 1;		// map y to drawing coordinates
	}
}

// Function: myMouseFunc
// Description: Handles mouse click.
void myMouseFunc(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && paused) { // update last click if paused
		clickX = 2 * ((GLfloat)x / (GLfloat)winW) - 1;	// map x to drawing coordinates
		clickY = (GLfloat)winH - (GLfloat)y;			// invert mouse Y position
		clickY = 2 * (clickY / (GLfloat)winH) - 1;		// map y to drawing coordinates
	}
	else if (button == GLUT_LEFT_BUTTON && !paused){ // if not paused, toggle shooting
		if (state == GLUT_DOWN)
			shooting = TRUE;
		else
			shooting = FALSE;
	}
}

// Function: myMouseWheel
// Description: Handles mouse wheel scroll.
void myMouseWheel(int wheel, int dir, int x, int y) {
	if(paused) // if paused, update zoom
		if (dir > 0 && pZoom > 1) { // if scroll forward and we're not too close already, update zoom to move closer
			pZoom -= 0.1;
		}
		else if (dir < 0){ // if scrolling the other way, zoom out
			pZoom += 0.1;
		}
}

// Function: mySpecialKeys
// Description: Handle keyboard button presses of special keys.
void mySpecialKeys(int key, int x, int y)
{
	if (key == GLUT_KEY_UP) { // if up pressed, move camera or pause camera up
		if (!paused) {
			camPos[1] += 0.02;
			lookAt[1] += 0.02;
		}
		else {
			pauseCamPos[1] += 0.05;
		}
	}
	else if (key == GLUT_KEY_DOWN) { // if down pressed, move camera or pause camera down
		if (!paused) {
			camPos[1] -= 0.02;
			lookAt[1] -= 0.02;
		}
		else {
			pauseCamPos[1] -= 0.05;
		}
	}

	// if page up and we are not moving too fast already, increase cessna forward speed
	else if (key == GLUT_KEY_PAGE_UP && cessnaSpeed < 0.2) { 
		cessnaSpeed += 0.01;
	}
	// if page down and we are not moving too slow already, decrease cessna forward speed
	else if (key == GLUT_KEY_PAGE_DOWN && cessnaSpeed > 0.05) {
		cessnaSpeed -= 0.01;
	}
}

// Function: printControlInfo
// Description: Print control info to console.
void printControlInfo()
{
	// print scene controls
	printf("Scene Controls\n--------------");
	printf("\nf: toggle fullscreen\tb: toggle fog\nm: toggle mountains\tt: toggle mountain texture");
	printf("\ns: toggle sea & sky\tw: toggle wireframe\nq: quit");
	printf("\t\t\tp: pause\nc: switch camera mode\tn: toggle fireworks\nr: toggle stars\t\to: toggle arrow to origin\nClick + Hold: Shoot\n\n");

	// print camera controls
	printf("Camera Controls\n---------------");
	printf("\nPage Up    :\tfaster\nPage Down  :\tslower\nUp    Arrow:\tmove up");
	printf("\nDown  Arrow:\tmove down\nMouse Right:\tmove right\nMouse Left :\tmove left\n\n");

	// print pause cam controls
	printf("Paused Camera Controls\n----------------------");
	printf("\nUp    Arrow:\tmove camera up\nDown  Arrow:\tmove camera down");
	printf("\nScroll   Up:\tzoom in\nScroll Down:\tzoom out");
	printf("\nClick + Drag:\trotate camera left and right");
}

// Function: main
// Description: Sets up the OpenGL rendering context, windowing system, and starts display loop.
void main(int argc, char** argv)
{
	srand(time(0));			// initialize random
	glutInit(&argc, argv);	// initialize the toolkit
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH); // set display mode
	glutInitWindowSize(winW, winH);			// set window size
	glutInitWindowPosition(100, 20);		// set window position on screen
	glutCreateWindow("Flight Simulator");	// open the screen window

	glutDisplayFunc(myDisplay); // register redraw function
	glutKeyboardFunc(myKeys);   // register keyboard function
	glutReshapeFunc(myResize);	// register resize function
	glutIdleFunc(myIdle);		// register idle function
	glutPassiveMotionFunc(myPassiveMouse);	// register passive motion function
	glutMotionFunc(myMotionFunc);			// register motion function
	glutSpecialFunc(mySpecialKeys);			// register special key function
	glutMouseFunc(myMouseFunc);				// register mouse function
	glutMouseWheelFunc(myMouseWheel);		// regsiter mouuse wheel function

	printControlInfo(); // print out control info

	getCessna();		// get cessna shape info
	getPropellor();		// get propellor shape info
	createMountains();	// create info to draw mountains
	createTexture();	// create textures for the sea, sky and mountains
	createStars();

	for (int i = 0; i < FIREWORK_NUM; i++) {	// create firework info
		createFirework(&fireworks[i]);
	}

	for (int i = 0; i < MAX_SHOTS; i++) {		// initialize all shots to be inactive
		shots[i].time = -1;
	}

	initializeGL(); // initialize the rendering context
	glutMainLoop(); // go into a perpetual loop
}
