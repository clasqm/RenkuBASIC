#include <Application.h>
#include <Bitmap.h>
#include <Font.h>
#include <Path.h>
#include <Picture.h>
#include <Region.h>
#include <View.h>
#include <string.h>
#include "NkbWindow.h"
#include "NkbView.h"

static YabDrawing *NewDrawing()
{
	YabDrawing *t = new YabDrawing();
	t->command = 0;
	t->x1 = t->y1 = t->x2 = t->y2 = 0;
	t->x3 = t->y3 = t->x4 = t->y4 = 0;
	t->r1 = t->r2 = t->r3 = t->r4 = 0;
	t->r = t->g = t->b = 0;
	t->alpha = 255;
	t->chardata = NULL;
	t->bitmap = NULL;
	t->p = B_SOLID_HIGH;
	t->font = *be_plain_font;
	return t;
}

YabView::YabView(BRect frame, const char *name, uint32 resizingMode, uint32 flags) 
	: BView(frame, name, resizingMode, flags)
{
/*
	SetViewColor(216,216,216,255);
	SetLowColor(216,216,216,255);
	SetHighColor(0,0,0,255);
	*/

	rgb_color b1 = ui_color(B_PANEL_BACKGROUND_COLOR);
	rgb_color b2 = {0,0,0,255};

	SetViewColor(b1);
	SetLowColor(b1);
	SetHighColor(b2);

	drawList = new BList(1);

 	YabDrawing *t = new YabDrawing();
        t->command = 6;
        t->r = 0; t->g = 0;
        t->b = 0; t->alpha = 255;
        drawList->AddItem(t);  

 	YabDrawing *t2 = new YabDrawing();
        t2->command = 7;
        t2->r = b1.red; t2->g = b1.green;
        t2->b = b1.blue; t2->alpha = 255;
        drawList->AddItem(t2);  

	mouseMovedInfo = 1;
	mouseStateInfo = -1;
	prevMouseStateInfo = 0;
	
	mouseX = 0;
	mouseY = 0;
	mouseLButton = 0;
	mouseMButton = 0;
	mouseRButton = 0;
	dropZone = false;
	shelf = NULL;
	dragger = NULL;
	pressedKeys.SetTo("");
	SetDrawingMode(B_OP_COPY);

	// BTab uses view Name() as displayed label storage, so SetLabel changes it
	// this interferes with yab method of referencing views by name
	// to be removed
	nameWAForTabView = name;
}

YabView::YabView(BMessage *archive)
	: BView(archive), drawList(new BList(1))
{
	rgb_color b1 = ui_color(B_PANEL_BACKGROUND_COLOR);
	rgb_color b2 = {0,0,0,255};
	SetViewColor(b1);
	SetLowColor(b1);
	SetHighColor(b2);

	mouseMovedInfo = 1;
	mouseStateInfo = -1;
	prevMouseStateInfo = 0;
	mouseX = 0;
	mouseY = 0;
	mouseLButton = 0;
	mouseMButton = 0;
	mouseRButton = 0;
	dropZone = false;
	shelf = NULL;
	dragger = NULL;
	pressedKeys.SetTo("");
	SetDrawingMode(B_OP_COPY);
	nameWAForTabView = Name();

	BMessage d;
	for (int32 i = 0; archive->FindMessage("yab:draw", i, &d) == B_OK; i++)
	{
		YabDrawing *t = NewDrawing();
		int32 command;
		if (d.FindInt32("command", &command) == B_OK)
			t->command = command;
		d.FindDouble("x1", &t->x1);
		d.FindDouble("y1", &t->y1);
		d.FindDouble("x2", &t->x2);
		d.FindDouble("y2", &t->y2);
		d.FindDouble("x3", &t->x3);
		d.FindDouble("y3", &t->y3);
		d.FindDouble("x4", &t->x4);
		d.FindDouble("y4", &t->y4);
		d.FindFloat("r1", &t->r1);
		d.FindFloat("r2", &t->r2);
		d.FindFloat("r3", &t->r3);
		d.FindFloat("r4", &t->r4);
		d.FindInt32("r", &t->r);
		d.FindInt32("g", &t->g);
		d.FindInt32("b", &t->b);
		d.FindInt32("alpha", &t->alpha);
		const char *text = NULL;
		if (d.FindString("chardata", &text) == B_OK && text != NULL)
		{
			size_t length = strlen(text);
			t->chardata = new char[length + 1];
			memcpy((char*)t->chardata, text, length + 1);
		}
		size_t patternSize = sizeof(pattern);
		const void *patternData = NULL;
		if (d.FindData("pattern", B_RAW_TYPE, &patternData, &patternSize) == B_OK
			&& patternData != NULL && patternSize == sizeof(pattern))
			memcpy(&t->p, patternData, sizeof(pattern));
		const char *family = NULL;
		const char *style = NULL;
		float size = 0;
		if (d.FindString("family", &family) == B_OK
			&& d.FindString("style", &style) == B_OK
			&& d.FindFloat("size", &size) == B_OK)
		{
			t->font.SetFamilyAndStyle(family, style);
			t->font.SetSize(size);
		}
		drawList->AddItem(t);
	}
}

YabView::~YabView()
{
	if(shelf)
	{
		delete shelf;
		shelf = NULL;
	}
	while(drawList->CountItems()>0)
	{
		YabDrawing *t = (YabDrawing*)drawList->LastItem();
		drawList->RemoveItem(t);	
		if(t->command == 0) delete [] t->chardata;
		delete t;
	}
	delete drawList;
}

status_t YabView::Archive(BMessage *archive, bool deep) const
{
	status_t status = BView::Archive(archive, deep);
	if (status != B_OK)
		return status;

	if (be_app != NULL)
		archive->AddString("add_on", be_app->Signature());
	archive->ReplaceString("class", "YabView");

	for (int32 i = 0; i < drawList->CountItems(); i++)
	{
		YabDrawing *e = (YabDrawing*)drawList->ItemAt(i);
		if (e->command == 10 || e->command == 11)
			continue;
		BMessage d;
		d.AddInt32("command", e->command);
		d.AddDouble("x1", e->x1);
		d.AddDouble("y1", e->y1);
		d.AddDouble("x2", e->x2);
		d.AddDouble("y2", e->y2);
		d.AddDouble("x3", e->x3);
		d.AddDouble("y3", e->y3);
		d.AddDouble("x4", e->x4);
		d.AddDouble("y4", e->y4);
		d.AddFloat("r1", e->r1);
		d.AddFloat("r2", e->r2);
		d.AddFloat("r3", e->r3);
		d.AddFloat("r4", e->r4);
		d.AddInt32("r", e->r);
		d.AddInt32("g", e->g);
		d.AddInt32("b", e->b);
		d.AddInt32("alpha", e->alpha);
		if (e->command == 0 && e->chardata != NULL)
			d.AddString("chardata", e->chardata);
		d.AddData("pattern", B_RAW_TYPE, &e->p, sizeof(pattern));
		font_family family;
		font_style style;
		if (e->font.GetFamilyAndStyle(&family, &style) == B_OK)
		{
			d.AddString("family", family);
			d.AddString("style", style);
		}
		d.AddFloat("size", e->font.Size());
		archive->AddMessage("yab:draw", &d);
	}
	return B_OK;
}

BArchivable *YabView::Instantiate(BMessage *archive)
{
	if (!validate_instantiation(archive, "YabView"))
		return NULL;
	return new YabView(archive);
}

void YabView::MessageReceived(BMessage *msg)
{
	entry_ref ref;
	switch (msg->what)
	{
		case B_SIMPLE_DATA:
			{	
				if(dropZone)
				{
					BString tmp("");
					int32 count;
					uint32 type;
					const char* name;
					int i =0;

					while(msg->FindRef("refs", i, &ref) == B_OK)
					{
						BEntry dropEntry(&ref);
						BPath tmpDirectory;
						dropEntry.GetPath(&tmpDirectory);
						tmp << Name();
						tmp << ":_Dropped";
						tmp << ":" << tmpDirectory.Path();
						tmp << "|";
						i++;
					}
					YabWindow *yabWin = (YabWindow*)Window();
					yabWin->dropMsg.SetTo(tmp);
				}
				else
					BView::MessageReceived(msg);
			}
			break;
		default:
			BView::MessageReceived(msg);
			break;
	}    	
}

void YabView::Draw(BRect updateRect)
{
	SetFont(be_plain_font);
	updateRect = Bounds();
	SetDrawingMode(B_OP_OVER);
	for(int i=0; i<drawList->CountItems(); i++)
	{
		
		YabDrawing *e = (YabDrawing*)drawList->ItemAt(i);
		
		switch(e->command)
		{
			case 0: DrawString(e->chardata, BPoint(e->x1, e->y1));
				break;
			case 1: StrokeLine(BPoint(e->x1,e->y1),BPoint(e->x2,e->y2), e->p);
				break;
			case 2:	StrokeEllipse(BPoint(e->x1,e->y1), e->x2, e->y2, e->p);
				break;
			case 3:	FillEllipse(BPoint(e->x1,e->y1), e->x2, e->y2, e->p);
				break;
			case 4:	StrokeRect(BRect(e->x1,e->y1,e->x2,e->y2), e->p);
				break;
			case 5: FillRect(BRect(e->x1,e->y1,e->x2,e->y2), e->p);
				break;
			case 6: {
					if(e->alpha == 255) 	
						SetDrawingMode(B_OP_OVER);
					else 
						SetDrawingMode(B_OP_ALPHA);
					SetHighColor(e->r,e->g,e->b,e->alpha);
				}
				break;
			case 7: {
					if(e->alpha == 255) 
						SetDrawingMode(B_OP_OVER);
					else 
						SetDrawingMode(B_OP_ALPHA);
					SetLowColor(e->r,e->g,e->b,e->alpha);
				}
				break;
			case 8: {
					BPoint p[4];
				        p[0].Set(e->x1,e->y1);
					p[1].Set(e->x2,e->y2);
					p[2].Set(e->x3,e->y3);
					p[3].Set(e->x4,e->y4);
					SetPenSize(1.01);
					StrokeBezier(p, e->p);
					SetPenSize(1.0);
				}
				break;
			case 9: {
					BPoint p[4];
				        p[0].Set(e->x1,e->y1);
					p[1].Set(e->x2,e->y2);
					p[2].Set(e->x3,e->y3);
					p[3].Set(e->x4,e->y4);
					SetPenSize(2.0);
					FillBezier(p, e->p);
					SetPenSize(1.0);
				}
				break;
			case 10: {
					drawing_mode mode = DrawingMode();
					if(IsPrinting())
						SetDrawingMode(B_OP_OVER);
					else
						SetDrawingMode(B_OP_ALPHA);
					DrawBitmap(e->bitmap, BPoint(e->x1, e->y1));
					SetDrawingMode(mode);
				}
				break;
			case 11: {
					drawing_mode mode = DrawingMode();
					if(IsPrinting())
						SetDrawingMode(B_OP_OVER);
					else
						SetDrawingMode(B_OP_ALPHA);
					DrawBitmap(e->bitmap, BRect(e->x1, e->y1, e->x2, e->y2));
					SetDrawingMode(mode);
				}
				break;
			case 12: {
					// SetFont(&e->font, B_FONT_FAMILY_AND_STYLE);
					// SetFont(&e->font, B_FONT_SIZE);
					SetFont(&e->font, B_FONT_ALL);
				}
				break;
			case 13: /* draw Triangle added lorglas 2020/09/14 */
			{
					BPoint p[3];
				    p[0].Set(e->x1,e->y1);
					p[1].Set(e->x2,e->y2);
					p[2].Set(e->x3,e->y3);					
					//SetPenSize(1.01);
					//StrokeLine(BPoint(e->x1,e->y1),BPoint(e->x2,e->y2), e->p);
					StrokeTriangle(BPoint(e->x1,e->y1),BPoint(e->x2,e->y2),BPoint(e->x3,e->y3), e->p);
					
					//SetPenSize(1.0);
					 
				}
				break;
			case 14: /* draw Triangle added lorglas 2020/09/14 */
			 {
					BPoint p[3];
				    p[0].Set(e->x1,e->y1);
					p[1].Set(e->x2,e->y2);
					p[2].Set(e->x3,e->y3);					
					//SetPenSize(2.0);
					//FillTriangle(p[0],p[1],p[3], e->p);
					FillTriangle(BPoint(e->x1,e->y1),BPoint(e->x2,e->y2),BPoint(e->x3,e->y3), e->p);
					//SetPenSize(1.0);
				}
				break;
				case 15:	/* draw Roundrect added lorglas 2020/09/14 */
				{
					StrokeRoundRect(BRect(e->x1,e->y1,e->x2,e->y2),e->r1,e->r2, e->p);
				}
				break;
				case 16: /* draw Roundrect added lorglas 2020/09/14 */
				{
					FillRoundRect(BRect(e->x1,e->y1,e->x2,e->y2),e->r1,e->r2, e->p);
				}
				break;
				case 17:	
				{
					StrokeArc(BPoint(e->x1,e->y1), e->r1, e->r2, e->r3, e->r4, e->p);
				}
				break;
				case 18:	
				{
					FillArc(BPoint(e->x1,e->y1), e->r1, e->r2, e->r3, e->r4, e->p);
				}
				break;
				case 19: /* draw Polygon added lorglas 2024/05/05 */
			{
					BPoint p[4];
				    p[0].Set(e->x1,e->y1);
					p[1].Set(e->x2,e->y2);
					p[2].Set(e->x3,e->y3);
					p[3].Set(e->x4,e->y4);					
					//SetPenSize(1.01);					
					StrokePolygon(p,4,true,e->p);
					
					//SetPenSize(1.0);
					 
				}
				break;
				case 20: /* draw Polygon added lorglas 2024/05/05 */
			 {
					BPoint p[4];
				    p[0].Set(e->x1,e->y1);
					p[1].Set(e->x2,e->y2);
					p[2].Set(e->x3,e->y3);
					p[3].Set(e->x4,e->y4);					
					//SetPenSize(2.0);
					
					FillPolygon(p,4,e->p);
					//SetPenSize(1.0);
				}
				break;
		}
	}
}

void YabView::MouseDown(BPoint point)
{
	BPoint ptCursor;
	uint32 uButtons = 0;
	GetMouse(&ptCursor, &uButtons, false); 

	mouseX = (int)ptCursor.x;
	mouseY = (int)ptCursor.y;
	if(uButtons & B_PRIMARY_MOUSE_BUTTON) mouseLButton = 1; else mouseLButton = 0;
	if(uButtons & B_SECONDARY_MOUSE_BUTTON) mouseRButton = 1; else mouseRButton = 0;
	if(uButtons & B_TERTIARY_MOUSE_BUTTON) mouseMButton = 1; else mouseMButton = 0;
	mouseStateInfo = 4;
	BView::MouseDown(point);
}

void YabView::MouseUp(BPoint point)
{
	BPoint ptCursor;
	uint32 uButtons = 0;
	GetMouse(&ptCursor, &uButtons, false); 

	mouseX = (int)ptCursor.x;
	mouseY = (int)ptCursor.y;
	if(uButtons & B_PRIMARY_MOUSE_BUTTON) mouseLButton = 1; else mouseLButton = 0;
	if(uButtons & B_SECONDARY_MOUSE_BUTTON) mouseRButton = 1; else mouseRButton = 0;
	if(uButtons & B_TERTIARY_MOUSE_BUTTON) mouseMButton = 1; else mouseMButton = 0;
	mouseStateInfo = 5;
	BView::MouseUp(point);
}

void YabView::MouseMoved(BPoint point, uint32 transit, const BMessage *message)
{
	BPoint ptCursor;
	uint32 uButtons = 0;
	GetMouse(&ptCursor, &uButtons, true); 

	mouseX = (int)ptCursor.x;
	mouseY = (int)ptCursor.y;
	if(uButtons & B_PRIMARY_MOUSE_BUTTON) mouseLButton = 1; else mouseLButton = 0;
	if(uButtons & B_SECONDARY_MOUSE_BUTTON) mouseRButton = 1; else mouseRButton = 0;
	if(uButtons & B_TERTIARY_MOUSE_BUTTON) mouseMButton = 1; else mouseMButton = 0;

	switch(transit)
	{
		case B_INSIDE_VIEW:
			if(prevMouseStateInfo==1)
				mouseStateInfo = 0;
			else
				{
					mouseStateInfo = 1;
					prevMouseStateInfo = 1;
				}
			mouseMovedInfo = 0;
			break;		
		case B_ENTERED_VIEW:
			mouseStateInfo = 1;
			mouseMovedInfo = 0;
			break;
		case B_OUTSIDE_VIEW:
			mouseStateInfo = 2;
			mouseMovedInfo = 1;
			break;
		case B_EXITED_VIEW:
			mouseStateInfo = 3;
			mouseMovedInfo = 1;
			prevMouseStateInfo = 0;
			break;
	}
	
	BView::MouseMoved(point, transit, message);
}

void YabView::KeyDown(const char *bytes, int32 numBytes) 
{
	BMessage *msg = Window()->CurrentMessage(); 
	if(msg)
	{
		pressedKeys.SetTo("");
		int32 key, modifiers;
		msg->FindInt32("key", &key);
		msg->FindInt32("modifiers", &modifiers);
		if(modifiers&B_CONTROL_KEY) pressedKeys << "ctrl-";
		if(modifiers&B_COMMAND_KEY) pressedKeys << "command-";
		if(modifiers&B_OPTION_KEY) pressedKeys << "option-";
		if(modifiers&B_SHIFT_KEY) pressedKeys << "shift-";
		switch(bytes[0])
		{
			case B_BACKSPACE: pressedKeys << "backspace"; break;
			case B_ENTER: pressedKeys << "enter"; break;
			case B_TAB: pressedKeys << "tab"; break;
			case B_ESCAPE: pressedKeys << "esc"; break;
			case B_LEFT_ARROW: pressedKeys << "left"; break;
			case B_RIGHT_ARROW: pressedKeys << "right"; break;
			case B_UP_ARROW: pressedKeys << "up"; break;
			case B_DOWN_ARROW: pressedKeys << "down"; break;
			case B_INSERT: pressedKeys << "insert"; break;
			case B_DELETE: pressedKeys << "del"; break;
			case B_HOME: pressedKeys << "home"; break;
			case B_END: pressedKeys << "end"; break;
			case B_PAGE_UP: pressedKeys << "pageup"; break;
			case B_PAGE_DOWN: pressedKeys << "pagedown"; break;
			case B_FUNCTION_KEY:
				{
					switch(key)
					{
						case B_F1_KEY: pressedKeys << "f1"; break;
						case B_F2_KEY: pressedKeys << "f2"; break;
						case B_F3_KEY: pressedKeys << "f3"; break;
						case B_F4_KEY: pressedKeys << "f4"; break;
						case B_F5_KEY: pressedKeys << "f5"; break;
						case B_F6_KEY: pressedKeys << "f6"; break;
						case B_F7_KEY: pressedKeys << "f7"; break;
						case B_F8_KEY: pressedKeys << "f8"; break;
						case B_F9_KEY: pressedKeys << "f9"; break;
						case B_F10_KEY: pressedKeys << "f10"; break;
						case B_F11_KEY: pressedKeys << "f11"; break;
						case B_F12_KEY: pressedKeys << "f12"; break;
						case B_PRINT_KEY: pressedKeys << "print"; break;
						case B_SCROLL_KEY: pressedKeys << "scroll"; break;
						case B_PAUSE_KEY: pressedKeys << "pause"; break;
						default:
							pressedKeys.SetTo(bytes);
							break;
					}
				}
				break;
			default:
				pressedKeys.SetTo(bytes);
				break;
		}
	}
	else
		pressedKeys.SetTo(bytes);

	if(bytes[0]!=B_TAB) BView::KeyDown(bytes,numBytes);
}

void YabView::KeyUp(const char *bytes, int32 numBytes) 
{
	pressedKeys.SetTo("");
	BView::KeyUp(bytes,numBytes);
}

