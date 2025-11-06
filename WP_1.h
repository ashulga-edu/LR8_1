#ifndef WP_1H
#define WP_1H

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.jpeg.hpp>
#include <Vcl.Graphics.hpp>

class TForm1 : public TForm
{
__published:
    TImage *Image1;
    TImage *Image2;
    TImage *Image3;
    TButton *Button1;
    TLabel *LblPhoto;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label5;
    TPanel *PnlRoot;
    TPanel *CardPhoto;
    TPanel *CardInfo;

    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormResize(TObject *Sender);
    void __fastcall Button1Click(TObject *Sender);
    void __fastcall Image1Click(TObject *Sender);
    void __fastcall LblPhotoClick(TObject *Sender);
    void __fastcall Label1Click(TObject *Sender);

private:
    int photoIdx;
    TShape *ShadowPhoto;
    TShape *ShadowInfo;
    TShape *BorderPhoto;
    TShape *BorderInfo;
    void EnsureShapes();
    void UpdateShadows();

public:
    __fastcall TForm1(TComponent* Owner);
};

extern PACKAGE TForm1 *Form1;

#endif

