#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <memory>
#include <string>
#include <vector>
#include <functional>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <type_traits>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical.h"
#include "MemoryTicTacToe.h"
#include "Inverse.h"
#include "Diamond.h"
#include "SUS_Game.h"
#include "Four_in_Row.h"
#include "Infinity.h"
#include "4-Letter_Game.h"
#include "5X5TicTac.h"
#include "4 x 4 Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"

namespace {
enum ControlId { GameChoice=10, NameOne=11, NameTwo=12, TypeOne=13, TypeTwo=14,
    StartButton=15, ActionChoice=16, StatusLabel=17, BoardFirst=1000 };
struct GameInfo { const char* title; int kind; bool smart; };
const GameInfo games[] = {
    {"Classic X-O (3x3)",0,true}, {"Numerical Tic Tac Toe",1,false},
    {"Memory Tic Tac Toe",2,false}, {"Inverse Tic Tac Toe",3,true},
    {"Diamond Tic Tac Toe",4,true}, {"SUS Game",5,false},
    {"Four in Row",6,false}, {"Word Tic Tac Toe",7,false},
    {"5 x 5 Tic Tac Toe",8,false}, {"Infinity Tic Tac Toe",9,false},
    {"4 x 4 Tic Tac Toe",10,false}, {"Pyramid Tic Tac Toe",11,false}
};
HWND g_window{}, g_gameChoice{}, g_name1{}, g_name2{}, g_type1{}, g_type2{};
HWND g_start{}, g_action{}, g_status{};
HFONT g_font{}, g_cellFont{};
std::vector<HWND> g_cells;
int g_rows=0, g_cols=0, g_kind=-1;
std::pair<int,int> g_selected{-1,-1};
bool g_endShown=false;

struct Session {
    virtual ~Session()=default;
    virtual const bgf::Board<char>* charBoard() const { return nullptr; }
    virtual const bgf::Board<int>* intBoard() const { return nullptr; }
    virtual bgf::GameStatus status() const=0;
    virtual std::string statusMessage() const=0;
    virtual std::string turnMessage() const=0;
    virtual char currentChar() const=0;
    virtual int currentInt() const=0;
    virtual int moveCount() const=0;
    virtual bool humanTurn() const=0;
    virtual bool click(int r,int c,char action,std::pair<int,int> origin)=0;
    virtual void stepAI()=0;
};
std::unique_ptr<Session> g_session;
void render();
void doAI();

template<class T,class B> struct TypedSession final : Session {
    std::shared_ptr<B> board;
    std::array<std::shared_ptr<bgf::Player<T>>,2> players;
    std::unique_ptr<bgf::GameEngine<T>> engine;
    std::function<bgf::Move<T>(int,int,char,std::pair<int,int>,T)> makeMove;
    TypedSession(std::shared_ptr<B> b,std::array<std::shared_ptr<bgf::Player<T>>,2> p,
        std::function<bgf::Move<T>(int,int,char,std::pair<int,int>,T)> f)
        :board(std::move(b)),players(std::move(p)),
         engine(std::make_unique<bgf::GameEngine<T>>(board,players,nullptr)),makeMove(std::move(f)){}
    const bgf::Board<char>* charBoard()const override {
        if constexpr(std::is_same_v<T,char>) return board.get(); else return nullptr;
    }
    const bgf::Board<int>* intBoard()const override {
        if constexpr(std::is_same_v<T,int>) return board.get(); else return nullptr;
    }
    bgf::GameStatus status()const override{return engine->get_status();}
    std::string statusMessage()const override{return engine->get_status_message();}
    std::string turnMessage()const override{
        std::string symbol;
        if constexpr(std::is_same_v<T,char>) symbol.assign(1,engine->get_current_player().get_symbol());
        else symbol=std::to_string(engine->get_current_player().get_symbol());
        return "Turn: "+engine->get_current_player().get_name()+" ("+symbol+")";
    }
    char currentChar()const override {if constexpr(std::is_same_v<T,char>)return engine->get_current_player().get_symbol();else return 0;}
    int currentInt()const override {if constexpr(std::is_same_v<T,int>)return engine->get_current_player().get_symbol();else return 0;}
    bool humanTurn()const override{return engine->get_current_player().get_type()==bgf::PlayerType::HUMAN;}
    int moveCount()const override{return engine->get_board().get_n_moves();}
    bool click(int r,int c,char a,std::pair<int,int> o) override {
        if constexpr(std::is_same_v<T,char>) return engine->submit_move(makeMove(r,c,a,o,engine->get_current_player().get_symbol()));
        else return engine->submit_move(makeMove(r,c,a,o,engine->get_current_player().get_symbol()));
    }
    void stepAI()override{engine->step_ai();}
};

std::string readText(HWND h,const char* fallback){char b[256]{};GetWindowTextA(h,b,sizeof(b));return b[0]?b:fallback;}
int comboIndex(HWND h){return (int)SendMessageA(h,CB_GETCURSEL,0,0);}
void comboAdd(HWND h,const char* value){SendMessageA(h,CB_ADDSTRING,0,(LPARAM)value);}
int selectedGame(){int i=comboIndex(g_gameChoice);return i<0?0:i;}
void fillTypes(){
    int k=selectedGame(); g_kind=games[k].kind;
    for(HWND h:{g_type1,g_type2}){
        SendMessageA(h,CB_RESETCONTENT,0,0);comboAdd(h,"Human");comboAdd(h,"Random computer");
        if(games[k].smart)comboAdd(h,"Smart AI");SendMessageA(h,CB_SETCURSEL,0,0);
    }
    ShowWindow(g_action,(g_kind==1||g_kind==5||g_kind==7)?SW_SHOW:SW_HIDE);
    SendMessageA(g_action,CB_RESETCONTENT,0,0);
    if(g_kind==1){for(char c='1';c<='9';++c){char s[]={c,0};comboAdd(g_action,s);}SendMessageA(g_action,CB_SETCURSEL,0,0);}
    if(g_kind==5){comboAdd(g_action,"S");comboAdd(g_action,"U");SendMessageA(g_action,CB_SETCURSEL,0,0);}
    if(g_kind==7){for(char c='A';c<='Z';++c){char s[]={c,0};comboAdd(g_action,s);}SendMessageA(g_action,CB_SETCURSEL,0,0);}
}
char actionValue(){char b[16]{};int i=comboIndex(g_action);if(i>=0)SendMessageA(g_action,CB_GETLBTEXT,i,(LPARAM)b);return b[0]?b[0]:'S';}
std::shared_ptr<bgf::Player<char>> charPlayer(int kind,int type,const std::string& name,char symbol){
    if(type==1)return std::make_shared<bgf::RandomPlayer<char>>(name,symbol);
    if(type==2){if(kind==0)return std::make_shared<XOMinimaxPlayer>(name,symbol);
        if(kind==3)return std::make_shared<InverseMinimaxPlayer>(name,symbol);
        if(kind==4)return std::make_shared<DiamondMinimaxPlayer>(name,symbol);}
    return std::make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);
}
template<class B> void useChar(std::shared_ptr<B> board,int kind,int t1,int t2,
  std::function<bgf::Move<char>(int,int,char,std::pair<int,int>,char)> factory){
    auto p1=charPlayer(kind,t1,readText(g_name1,"Player X"),kind==5?'1':'X');
    auto p2=charPlayer(kind,t2,readText(g_name2,"Player O"),kind==5?'2':'O');
    g_session=std::make_unique<TypedSession<char,B>>(board,std::array<std::shared_ptr<bgf::Player<char>>,2>{p1,p2},std::move(factory));
}
void startGame(){
    g_kind=games[selectedGame()].kind;g_selected={-1,-1};g_endShown=false;
    int t1=std::max(0,comboIndex(g_type1)),t2=std::max(0,comboIndex(g_type2));
    switch(g_kind){
    case 0: useChar(std::make_shared<XOBoard>(),0,t1,t2,[](int r,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(r,c,s);});break;
    case 1:{auto b=std::make_shared<NumericalBoard>();auto p1=std::make_shared<bgf::Player<int>>(readText(g_name1,"Player 1"),1,t1==1?bgf::PlayerType::RANDOM:bgf::PlayerType::HUMAN);auto p2=std::make_shared<bgf::Player<int>>(readText(g_name2,"Player 2"),2,t2==1?bgf::PlayerType::RANDOM:bgf::PlayerType::HUMAN);
        if(t1==1)p1=std::make_shared<bgf::RandomPlayer<int>>(readText(g_name1,"Player 1"),1);if(t2==1)p2=std::make_shared<bgf::RandomPlayer<int>>(readText(g_name2,"Player 2"),2);
        g_session=std::make_unique<TypedSession<int,NumericalBoard>>(b,std::array<std::shared_ptr<bgf::Player<int>>,2>{p1,p2},[](int r,int c,char a,std::pair<int,int>,int){return bgf::Move<int>(r,c,a-'0');});break;}
    case 2:useChar(std::make_shared<TicBoard>(),2,t1,t2,[](int r,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(r,c,s);});break;
    case 3:useChar(std::make_shared<InverseBoard>(),3,t1,t2,[](int r,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(r,c,s);});break;
    case 4:useChar(std::make_shared<DiamondBoard>(),4,t1,t2,[](int r,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(r,c,s);});break;
    case 5:useChar(std::make_shared<SUSBoard>(),5,t1,t2,[](int r,int c,char a,std::pair<int,int>,char s){return bgf::Move<char>(r,c,a=='S'||a=='U'?a:s);});break;
    case 6:useChar(std::make_shared<FourBoard>(),6,t1,t2,[](int,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(0,c,s);});break;
    case 7:useChar(std::make_shared<WordTic>(),7,t1,t2,[](int r,int c,char a,std::pair<int,int>,char){return bgf::Move<char>(r,c,(char)std::toupper((unsigned char)a));});break;
    case 8:useChar(std::make_shared<Tic5X5>(),8,t1,t2,[](int r,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(r,c,s);});break;
    case 9:useChar(std::make_shared<InfinityTicTacToeBoard>(),9,t1,t2,[](int r,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(r,c,s);});break;
    case 10:useChar(std::make_shared<TicTacToe4x4Board>(),10,t1,t2,[](int r,int c,char,std::pair<int,int> o,char s){return bgf::Move<char>(r,c,s,o.first,o.second);});break;
    case 11:useChar(std::make_shared<Pyramid_Tic_Tac_Toe_Board>(),11,t1,t2,[](int r,int c,char,std::pair<int,int>,char s){return bgf::Move<char>(r,c,s);});break;
    }
    g_rows=g_session->charBoard()?g_session->charBoard()->get_rows():g_session->intBoard()->get_rows();
    g_cols=g_session->charBoard()?g_session->charBoard()->get_columns():g_session->intBoard()->get_columns();
    for(HWND h:g_cells)DestroyWindow(h);g_cells.clear();
    int cell=std::clamp(480/std::max(g_rows,g_cols),48,86), left=24, top=222;
    for(int r=0;r<g_rows;++r)for(int c=0;c<g_cols;++c){int id=BoardFirst+r*g_cols+c;
        HWND h=CreateWindowA("BUTTON"," ",WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,left+c*(cell+5),top+r*(cell+5),cell,cell,g_window,(HMENU)(INT_PTR)id,GetModuleHandleA(nullptr),nullptr);
        SendMessageA(h,WM_SETFONT,(WPARAM)g_cellFont,TRUE);g_cells.push_back(h);}
    ShowWindow(g_status,SW_SHOW);render();doAI();render();
}
void render(){if(!g_session)return;
    auto update=[&](const auto& matrix){for(int r=0;r<g_rows;++r)for(int c=0;c<g_cols;++c){using Cell=std::decay_t<decltype(matrix[r][c])>;std::string s;if constexpr(std::is_same_v<Cell,char>){s.assign(1,matrix[r][c]);}else{s=matrix[r][c]==0?" ":std::to_string(matrix[r][c]);}SetWindowTextA(g_cells[r*g_cols+c],s.c_str());EnableWindow(g_cells[r*g_cols+c],g_session->status()==bgf::GameStatus::IN_PROGRESS);}};
    if(auto b=g_session->charBoard())update(b->get_display_matrix());else if(auto b=g_session->intBoard())update(b->get_display_matrix());
    if(g_session->status()==bgf::GameStatus::IN_PROGRESS){std::string text=g_session->turnMessage();
        if(g_kind==1)text+=" — select an unused number of matching parity";if(g_kind==5)text+=" — choose S or U";if(g_kind==7)text+=" — choose a letter";
        if(g_kind==10)text+=" — select a piece, then an adjacent empty square";SetWindowTextA(g_status,text.c_str());}
    else {SetWindowTextA(g_status,g_session->statusMessage().c_str());if(!g_endShown){g_endShown=true;MessageBoxA(g_window,g_session->statusMessage().c_str(),"Game over",MB_OK|MB_ICONINFORMATION);}}
}
void doAI(){while(g_session&&g_session->status()==bgf::GameStatus::IN_PROGRESS&&!g_session->humanTurn()){int moves=g_session->moveCount();g_session->stepAI();if(g_session->moveCount()==moves)break;}}
void onCell(int index){if(!g_session||g_session->status()!=bgf::GameStatus::IN_PROGRESS||!g_session->humanTurn())return;
    int r=index/g_cols,c=index%g_cols;
    if(g_kind==10){auto b=g_session->charBoard();char v=b->get_cell(r,c),s=g_session->currentChar();if(g_selected.first<0){if(v==s){g_selected={r,c};SetWindowTextA(g_status,"Piece selected. Click an adjacent empty square.");}return;}
        auto origin=g_selected;g_selected={-1,-1};if(v!=' ')return;if(g_session->click(r,c,0,origin)){doAI();render();}else render();return;}
    char a=actionValue();
    if(g_session->click(r,c,a,{-1,-1})){doAI();render();}
}
// Rebuild the controls on resize so larger boards remain visible.
void layout(HWND hwnd){RECT rc{};GetClientRect(hwnd,&rc);int w=rc.right;
    // A Win32 combo's window height also determines its dropped list height.
    // Keep a tall list area even though its closed field is one row high.
    MoveWindow(g_gameChoice,20,18,w-40,300,TRUE);
    MoveWindow(g_name1,20,78,(w-55)/2,25,TRUE);MoveWindow(g_name2,35+(w-55)/2,78,(w-55)/2,25,TRUE);
    MoveWindow(g_type1,20,120,(w-55)/2,120,TRUE);MoveWindow(g_type2,35+(w-55)/2,120,(w-55)/2,120,TRUE);
    MoveWindow(g_action,20,163,160,300,TRUE);MoveWindow(g_start,w-150,160,130,30,TRUE);MoveWindow(g_status,20,196,w-40,22,TRUE);
    if(g_session){int cell=std::clamp(std::min((w-50)/g_cols, (static_cast<int>(rc.bottom)-242)/g_rows)-5,38,86);int left=(w-(g_cols*(cell+5)-5))/2,top=225;for(int r=0;r<g_rows;++r)for(int c=0;c<g_cols;++c)MoveWindow(g_cells[r*g_cols+c],left+c*(cell+5),top+r*(cell+5),cell,cell,TRUE);}}
LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    if(msg==WM_CREATE){g_window=hwnd;g_font=CreateFontA(18,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");g_cellFont=CreateFontA(30,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
        g_gameChoice=CreateWindowA("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,0,0,0,200,hwnd,(HMENU)GameChoice,nullptr,nullptr);for(auto& x:games)comboAdd(g_gameChoice,x.title);SendMessageA(g_gameChoice,CB_SETCURSEL,0,0);
        g_name1=CreateWindowA("EDIT","Player X",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL|ES_LEFT,0,0,0,0,hwnd,(HMENU)NameOne,nullptr,nullptr);g_name2=CreateWindowA("EDIT","Player O",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL|ES_LEFT,0,0,0,0,hwnd,(HMENU)NameTwo,nullptr,nullptr);
        g_type1=CreateWindowA("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,0,0,0,100,hwnd,(HMENU)TypeOne,nullptr,nullptr);g_type2=CreateWindowA("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,0,0,0,100,hwnd,(HMENU)TypeTwo,nullptr,nullptr);
        g_action=CreateWindowA("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,0,0,0,100,hwnd,(HMENU)ActionChoice,nullptr,nullptr);g_start=CreateWindowA("BUTTON","Start / Restart",WS_CHILD|WS_VISIBLE,0,0,0,0,hwnd,(HMENU)StartButton,nullptr,nullptr);g_status=CreateWindowA("STATIC","Choose players and start a game",WS_CHILD|WS_VISIBLE,0,0,0,0,hwnd,(HMENU)StatusLabel,nullptr,nullptr);
        for(HWND h:{g_gameChoice,g_name1,g_name2,g_type1,g_type2,g_action,g_start,g_status})SendMessageA(h,WM_SETFONT,(WPARAM)g_font,TRUE);fillTypes();layout(hwnd);return 0;}
    if(msg==WM_SIZE){layout(hwnd);return 0;}
    if(msg==WM_COMMAND){int id=LOWORD(wp);if(id==GameChoice&&HIWORD(wp)==CBN_SELCHANGE){fillTypes();return 0;}if(id==StartButton){startGame();layout(hwnd);return 0;}if(id>=BoardFirst&&id<BoardFirst+100){onCell(id-BoardFirst);return 0;}return 0;}
    if(msg==WM_DESTROY){DeleteObject(g_font);DeleteObject(g_cellFont);PostQuitMessage(0);return 0;}return DefWindowProcA(hwnd,msg,wp,lp);
}
}
int WINAPI WinMain(HINSTANCE instance,HINSTANCE,LPSTR,int show){INITCOMMONCONTROLSEX cc{sizeof(cc),ICC_STANDARD_CLASSES};InitCommonControlsEx(&cc);WNDCLASSA wc{};wc.lpfnWndProc=WindowProc;wc.hInstance=instance;wc.lpszClassName="BoardGamesWindowsApp";wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassA(&wc);HWND w=CreateWindowA(wc.lpszClassName,"FCAI Board Games",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,690,800,nullptr,nullptr,instance,nullptr);ShowWindow(w,show);MSG m{};while(GetMessageA(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessageA(&m);}return (int)m.wParam;}
