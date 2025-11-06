#include <vcl.h>
#pragma hdrstop
#include "WP_1.h"
#include <Vcl.Themes.hpp>
#include <Vcl.Styles.hpp>

#pragma package(smart_init)
#pragma resource "*.dfm"

TForm1 *Form1;

__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner)
{
    try
    {
        System::DynamicArray<UnicodeString> names = TStyleManager::StyleNames;
        for (int i = 0; i < names.Length; ++i)
        {
            UnicodeString s = names[i];
            UnicodeString ls = s.LowerCase();
            if (ls.Pos(L"dark") > 0)
            {
                if (TStyleManager::TrySetStyle(s)) break;
            }
        }

        if (Image1) Image1->Visible = true;
        if (Image2) Image2->Visible = false;
        if (Image3) Image3->Visible = false;
        if (Button1) Button1->Caption = L"Змінити фото";
        if (LblPhoto) LblPhoto->Caption = L"Портретна фотографія";
        photoIdx = 1;
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
    try
    {
        if (PnlRoot)
        {
            PnlRoot->Align = alClient;
            PnlRoot->ParentBackground = false;
            PnlRoot->Color = (TColor)0x001E1E1E;
            PnlRoot->Padding->Left = 24;
            PnlRoot->Padding->Top = 24;
            PnlRoot->Padding->Right = 24;
            PnlRoot->Padding->Bottom = 24;
        }

        if (CardPhoto)
        {
            CardPhoto->Align = alLeft;
            CardPhoto->Width = 360;
            CardPhoto->BevelOuter = bvNone;
            CardPhoto->ParentBackground = false;
            CardPhoto->Color = (TColor)0x002A2A2A;
            CardPhoto->Padding->Left = 16;
            CardPhoto->Padding->Top = 16;
            CardPhoto->Padding->Right = 16;
            CardPhoto->Padding->Bottom = 16;
            CardPhoto->DoubleBuffered = true;
        }

        if (CardInfo)
        {
            CardInfo->Align = alClient;
            CardInfo->BevelOuter = bvNone;
            CardInfo->ParentBackground = false;
            CardInfo->Color = (TColor)0x002A2A2A;
            CardInfo->Padding->Left = 16;
            CardInfo->Padding->Top = 16;
            CardInfo->Padding->Right = 16;
            CardInfo->Padding->Bottom = 16;
            CardInfo->DoubleBuffered = true;
        }

        if (Image1) { Image1->Parent = CardPhoto; Image1->Align = alTop; Image1->Height = 220; Image1->Center = true; Image1->Proportional = true; Image1->Stretch = true; }
        if (Image2) { Image2->Parent = CardPhoto; Image2->Align = alTop; Image2->Height = 220; Image2->Center = true; Image2->Proportional = true; Image2->Stretch = true; }
        if (Image3) { Image3->Parent = CardPhoto; Image3->Align = alTop; Image3->Height = 220; Image3->Center = true; Image3->Proportional = true; Image3->Stretch = true; }

        if (LblPhoto) { LblPhoto->Parent = CardPhoto; LblPhoto->Align = alTop; LblPhoto->AutoSize = false; LblPhoto->Height = 28; LblPhoto->Font->Name = L"Segoe UI"; LblPhoto->Font->Size = 11; LblPhoto->Font->Color = (TColor)0x00E0E0E0; }
        if (Button1) { Button1->Parent = CardPhoto; Button1->Align = alBottom; Button1->Height = 40; Button1->Margins->Top = 12; Button1->Font->Name = L"Segoe UI"; Button1->Font->Size = 10; }

        if (Label1) { Label1->Parent = CardInfo; Label1->Font->Name = L"Segoe UI"; Label1->Font->Size = 11; Label1->Font->Color = (TColor)0x00D0D0D0; Label1->Font->Style = TFontStyles() << fsBold; }
        if (Label2) { Label2->Parent = CardInfo; Label2->Font->Name = L"Segoe UI"; Label2->Font->Size = 11; Label2->Font->Color = (TColor)0x00D0D0D0; }
        if (Label3) { Label3->Parent = CardInfo; Label3->Font->Name = L"Segoe UI"; Label3->Font->Size = 11; Label3->Font->Color = (TColor)0x00D0D0D0; }
        if (Label4) { Label4->Parent = CardInfo; Label4->Font->Name = L"Segoe UI"; Label4->Font->Size = 11; Label4->Font->Color = (TColor)0x00D0D0D0; }
        if (Label5) { Label5->Parent = CardInfo; Label5->Font->Name = L"Segoe UI"; Label5->Font->Size = 11; Label5->Font->Color = (TColor)0x00D0D0D0; }

        EnsureShapes();
        this->OnResize = FormResize;
        UpdateShadows();
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}

void TForm1::EnsureShapes()
{
    try
    {
        if (!ShadowPhoto)
        {
            ShadowPhoto = new TShape(this);
            ShadowPhoto->Parent = PnlRoot;
            ShadowPhoto->Shape = stRoundRect;
            ShadowPhoto->Pen->Style = psClear;
            ShadowPhoto->Brush->Color = (TColor)0x000A0A0A;
        }
        if (!BorderPhoto)
        {
            BorderPhoto = new TShape(this);
            BorderPhoto->Parent = PnlRoot;
            BorderPhoto->Shape = stRoundRect;
            BorderPhoto->Pen->Color = (TColor)0x00383838;
            BorderPhoto->Pen->Width = 1;
            BorderPhoto->Brush->Color = (TColor)0x002A2A2A;
        }
        if (!ShadowInfo)
        {
            ShadowInfo = new TShape(this);
            ShadowInfo->Parent = PnlRoot;
            ShadowInfo->Shape = stRoundRect;
            ShadowInfo->Pen->Style = psClear;
            ShadowInfo->Brush->Color = (TColor)0x000A0AA;
        }
        if (!BorderInfo)
        {
            BorderInfo = new TShape(this);
            BorderInfo->Parent = PnlRoot;
            BorderInfo->Shape = stRoundRect;
            BorderInfo->Pen->Color = (TColor)0x00383838;
            BorderInfo->Pen->Width = 1;
            BorderInfo->Brush->Color = (TColor)0x002A2A2A;
        }
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}

void TForm1::UpdateShadows()
{
    try
    {
        const int dx = 6;
        const int dy = 6;

        if (CardPhoto && ShadowPhoto && BorderPhoto)
        {
            ShadowPhoto->SetBounds(CardPhoto->Left + dx, CardPhoto->Top + dy, CardPhoto->Width, CardPhoto->Height);
            BorderPhoto->SetBounds(CardPhoto->Left - 1, CardPhoto->Top - 1, CardPhoto->Width + 2, CardPhoto->Height + 2);
            ShadowPhoto->SendToBack();
            BorderPhoto->SendToBack();
        }

        if (CardInfo && ShadowInfo && BorderInfo)
        {
            ShadowInfo->SetBounds(CardInfo->Left + dx, CardInfo->Top + dy, CardInfo->Width, CardInfo->Height);
            BorderInfo->SetBounds(CardInfo->Left - 1, CardInfo->Top - 1, CardInfo->Width + 2, CardInfo->Height + 2);
            ShadowInfo->SendToBack();
            BorderInfo->SendToBack();
        }
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}

void __fastcall TForm1::FormResize(TObject *Sender)
{
    try { UpdateShadows(); }
    catch (Exception &e) { ShowMessage(e.Message); }
}

void __fastcall TForm1::Button1Click(TObject *Sender)
{
    try
    {
        if (photoIdx == 1)
        {
            if (!Image2 || !Image2->Picture || !Image2->Picture->Graphic || Image2->Picture->Graphic->Empty)
                throw Exception(L"Художнє фото не завантажене.");
            Image1->Visible = false; Image2->Visible = true; if (Image3) Image3->Visible = false;
			if (LblPhoto) LblPhoto->Caption = L"Художня фотографія №1";
            photoIdx = 2;
        }
        else if (photoIdx == 2)
        {
            if (!Image3 || !Image3->Picture || !Image3->Picture->Graphic || Image3->Picture->Graphic->Empty)
                throw Exception(L"Художнє фото не завантажене.");
            Image1->Visible = false; Image2->Visible = false; Image3->Visible = true;
            if (LblPhoto) LblPhoto->Caption = L"Художня фотографія №2";
            photoIdx = 0;
        }
        else
        {
            if (!Image1 || !Image1->Picture || !Image1->Picture->Graphic || Image1->Picture->Graphic->Empty)
                throw Exception(L"Портретне фото не завантажене.");
            Image1->Visible = true; if (Image2) Image2->Visible = false; if (Image3) Image3->Visible = false;
            if (LblPhoto) LblPhoto->Caption = L"Портретна фотографія";
            photoIdx = 1;
        }
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}

void __fastcall TForm1::Image1Click(TObject *Sender)
{
    try { }
    catch (Exception &e) { ShowMessage(e.Message); }
}

void __fastcall TForm1::LblPhotoClick(TObject *Sender)
{
    try { }
    catch (Exception &e) { ShowMessage(e.Message); }
}

void __fastcall TForm1::Label1Click(TObject *Sender)
{
    try { }
    catch (Exception &e) { ShowMessage(e.Message); }
}

