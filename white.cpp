#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <climits>

using namespace std;

const int MAX_DEPTH = 7;
const int INF = 1000000;
const int EMPTY = 0, WHITE = 1, BLACK = 2;
const int PAWN = 1, KNIGHT = 2, BISHOP = 3, ROOK = 4, QUEEN = 5, KING = 6;

const int PAWN_VAL = 100;
const int KNIGHT_VAL = 300;
const int BISHOP_VAL = 350;
const int ROOK_VAL = 450;
const int QUEEN_VAL = 900;
const int KING_VAL = 20000;

const int pawn_table[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {40, 40, 40, 40, 40, 40, 40, 40},
    {30, 30, 30, 30, 30, 30, 30, 30},
    {20, 20, 20, 50, 60, 20, 20, 20},
    {0, 0, 0, 50, 60, 0, -100, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, -50, 50, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}
};

const int knight_table[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 30, 30, 0, 0, 0},
    {0, 0, 0, 30, 30, 0, 0, 0},
    {0, 0, 30, 0, 0, 50, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}
};

const int bishop_table[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 30, 0, 0, 0, 0, 0},
    {0, 0, 0, -100, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}
};

const int rook_table[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 70, 70, 50, 0, 0},
    {0, 0, 0, 70, 70, 50, 0, 0}
};

const int queen_table[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 200, 0, 0, 0, 0, 0},
    {0, 0, 0, 200, 0, 0, 0, 0}
};

const int king_table[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 50, 0, 0, 0, 50, 0}
};

struct Piece { int type, color; };
struct Move { int fr, fc, tr, tc, prom, score; bool castle, ep; };

class Board {
public:
    Piece sq[8][8];
    int side;
    bool wKM, bKM, wRA, wRH, bRA, bRH;
    int epR, epC;

    Board() {
        for(int i=0;i<8;i++) for(int j=0;j<8;j++) sq[i][j]={EMPTY,EMPTY};
        for(int i=0;i<8;i++){sq[1][i]={PAWN,BLACK};sq[6][i]={PAWN,WHITE};}
        int br[]={ROOK,KNIGHT,BISHOP,QUEEN,KING,BISHOP,KNIGHT,ROOK};
        for(int i=0;i<8;i++){sq[0][i]={br[i],BLACK};sq[7][i]={br[i],WHITE};}
        side=WHITE;wKM=bKM=wRA=wRH=bRA=bRH=false;epR=epC=-1;
    }

    Board(const Board&o){
        for(int i=0;i<8;i++)for(int j=0;j<8;j++)sq[i][j]=o.sq[i][j];
        side=o.side;wKM=o.wKM;bKM=o.bKM;wRA=o.wRA;wRH=o.wRH;bRA=o.bRA;bRH=o.bRH;epR=o.epR;epC=o.epC;
    }

    bool ok(int r,int c){return r>=0&&r<8&&c>=0&&c<8;}

    bool attacked(int r,int c,int ac){
        int pd=(ac==WHITE)?1:-1;
        for(int dc=-1;dc<=1;dc+=2){int pr=r+pd,pc=c+dc;if(ok(pr,pc)&&sq[pr][pc].type==PAWN&&sq[pr][pc].color==ac)return true;}
        int kdr[]={-2,-1,1,2,2,1,-1,-2},kdc[]={1,2,2,1,-1,-2,-2,-1};
        for(int i=0;i<8;i++){int nr=r+kdr[i],nc=c+kdc[i];if(ok(nr,nc)&&sq[nr][nc].type==KNIGHT&&sq[nr][nc].color==ac)return true;}
        int kgr[]={-1,-1,-1,0,0,1,1,1},kgc[]={-1,0,1,-1,1,-1,0,1};
        for(int i=0;i<8;i++){int nr=r+kgr[i],nc=c+kgc[i];if(ok(nr,nc)&&sq[nr][nc].type==KING&&sq[nr][nc].color==ac)return true;}
        int lr[]={-1,1,0,0},lc[]={0,0,-1,1};
        for(int d=0;d<4;d++){int nr=r+lr[d],nc=c+lc[d];while(ok(nr,nc)){if(sq[nr][nc].type!=EMPTY){if(sq[nr][nc].color==ac&&(sq[nr][nc].type==ROOK||sq[nr][nc].type==QUEEN))return true;break;}nr+=lr[d];nc+=lc[d];}}
        int dr[]={-1,-1,1,1},dc2[]={-1,1,-1,1};
        for(int d=0;d<4;d++){int nr=r+dr[d],nc=c+dc2[d];while(ok(nr,nc)){if(sq[nr][nc].type!=EMPTY){if(sq[nr][nc].color==ac&&(sq[nr][nc].type==BISHOP||sq[nr][nc].type==QUEEN))return true;break;}nr+=dr[d];nc+=dc2[d];}}
        return false;
    }

    bool inCheck(int c){int kr=-1,kc=-1;for(int i=0;i<8;i++)for(int j=0;j<8;j++)if(sq[i][j].type==KING&&sq[i][j].color==c){kr=i;kc=j;}if(kr==-1)return true;return attacked(kr,kc,c==WHITE?BLACK:WHITE);}

    vector<Move> gen(int col){
        vector<Move> m;
        for(int r=0;r<8;r++)for(int c=0;c<8;c++)if(sq[r][c].color==col){
            int t=sq[r][c].type;
            if(t==PAWN){
                int dir=(col==WHITE)?-1:1,sr=(col==WHITE)?6:1,epRow=(col==WHITE)?3:4;
                if(ok(r+dir,c)&&sq[r+dir][c].type==EMPTY){
                    if(r+dir==0||r+dir==7){int pr[]={QUEEN,ROOK,BISHOP,KNIGHT};for(int p:pr)m.push_back({r,c,r+dir,c,p,0,false,false});}
                    else{m.push_back({r,c,r+dir,c,0,0,false,false});if(r==sr&&sq[r+2*dir][c].type==EMPTY)m.push_back({r,c,r+2*dir,c,0,0,false,false});}
                }
                for(int dc=-1;dc<=1;dc+=2)if(ok(r+dir,c+dc)){
                    if(sq[r+dir][c+dc].color!=col&&sq[r+dir][c+dc].color!=EMPTY){
                        if(r+dir==0||r+dir==7){int pr[]={QUEEN,ROOK,BISHOP,KNIGHT};for(int p:pr)m.push_back({r,c,r+dir,c+dc,p,0,false,false});}
                        else m.push_back({r,c,r+dir,c+dc,0,0,false,false});
                    }
                    if(r==epRow&&epR==r&&epC==c+dc)m.push_back({r,c,r+dir,c+dc,0,0,false,true});
                }
            }else if(t==KNIGHT){
                int dr[]={-2,-1,1,2,2,1,-1,-2},dc[]={1,2,2,1,-1,-2,-2,-1};
                for(int i=0;i<8;i++){int nr=r+dr[i],nc=c+dc[i];if(ok(nr,nc)&&sq[nr][nc].color!=col)m.push_back({r,c,nr,nc,0,0,false,false});}
            }else if(t==BISHOP){
                int dr[]={-1,-1,1,1},dc[]={-1,1,-1,1};
                for(int d=0;d<4;d++){int nr=r+dr[d],nc=c+dc[d];while(ok(nr,nc)){if(sq[nr][nc].color==col)break;m.push_back({r,c,nr,nc,0,0,false,false});if(sq[nr][nc].color!=EMPTY)break;nr+=dr[d];nc+=dc[d];}}
            }else if(t==ROOK){
                int dr[]={-1,1,0,0},dc[]={0,0,-1,1};
                for(int d=0;d<4;d++){int nr=r+dr[d],nc=c+dc[d];while(ok(nr,nc)){if(sq[nr][nc].color==col)break;m.push_back({r,c,nr,nc,0,0,false,false});if(sq[nr][nc].color!=EMPTY)break;nr+=dr[d];nc+=dc[d];}}
            }else if(t==QUEEN){
                int bdr[]={-1,-1,1,1},bdc[]={-1,1,-1,1};
                for(int d=0;d<4;d++){int nr=r+bdr[d],nc=c+bdc[d];while(ok(nr,nc)){if(sq[nr][nc].color==col)break;m.push_back({r,c,nr,nc,0,0,false,false});if(sq[nr][nc].color!=EMPTY)break;nr+=bdr[d];nc+=bdc[d];}}
                int rdr[]={-1,1,0,0},rdc[]={0,0,-1,1};
                for(int d=0;d<4;d++){int nr=r+rdr[d],nc=c+rdc[d];while(ok(nr,nc)){if(sq[nr][nc].color==col)break;m.push_back({r,c,nr,nc,0,0,false,false});if(sq[nr][nc].color!=EMPTY)break;nr+=rdr[d];nc+=rdc[d];}}
            }else if(t==KING){
                int dr[]={-1,-1,-1,0,0,1,1,1},dc[]={-1,0,1,-1,1,-1,0,1};
                for(int i=0;i<8;i++){int nr=r+dr[i],nc=c+dc[i];if(ok(nr,nc)&&sq[nr][nc].color!=col)m.push_back({r,c,nr,nc,0,0,false,false});}
                if(col==WHITE){
                    if(!wKM&&!wRH&&sq[7][5].type==0&&sq[7][6].type==0&&!attacked(7,4,BLACK)&&!attacked(7,5,BLACK)&&!attacked(7,6,BLACK))m.push_back({7,4,7,6,0,0,true,false});
                    if(!wKM&&!wRA&&sq[7][3].type==0&&sq[7][2].type==0&&sq[7][1].type==0&&!attacked(7,4,BLACK)&&!attacked(7,3,BLACK)&&!attacked(7,2,BLACK))m.push_back({7,4,7,2,0,0,true,false});
                }else{
                    if(!bKM&&!bRH&&sq[0][5].type==0&&sq[0][6].type==0&&!attacked(0,4,WHITE)&&!attacked(0,5,WHITE)&&!attacked(0,6,WHITE))m.push_back({0,4,0,6,0,0,true,false});
                    if(!bKM&&!bRA&&sq[0][3].type==0&&sq[0][2].type==0&&sq[0][1].type==0&&!attacked(0,4,WHITE)&&!attacked(0,3,WHITE)&&!attacked(0,2,WHITE))m.push_back({0,4,0,2,0,0,true,false});
                }
            }
        }
        int pv[]={0,PAWN_VAL,KNIGHT_VAL,BISHOP_VAL,ROOK_VAL,QUEEN_VAL,KING_VAL};
        for(int i=0;i<m.size();i++){
            m[i].score=0;
            if(m[i].prom)m[i].score+=QUEEN_VAL;
            if(m[i].ep)m[i].score+=PAWN_VAL;
            if(sq[m[i].tr][m[i].tc].type!=EMPTY&&!m[i].ep)m[i].score+=pv[sq[m[i].tr][m[i].tc].type]*10-pv[sq[m[i].fr][m[i].fc].type];
        }
        sort(m.begin(),m.end(),[](const Move&a,const Move&b){return a.score>b.score;});
        vector<Move> legal;
        for(int i=0;i<m.size();i++){
            Board nb=*this;
            nb.make(m[i]);
            if(!nb.inCheck(col))legal.push_back(m[i]);
        }
        return legal;
    }

        void make(Move&mv){
        if(sq[mv.fr][mv.fc].type==KING){if(sq[mv.fr][mv.fc].color==WHITE)wKM=true;else bKM=true;}
        if(sq[mv.fr][mv.fc].type==ROOK){
            if(sq[mv.fr][mv.fc].color==WHITE){if(mv.fc==0)wRA=true;if(mv.fc==7)wRH=true;}
            else{if(mv.fc==0)bRA=true;if(mv.fc==7)bRH=true;}
        }
        if(sq[mv.tr][mv.tc].type==ROOK){
            if(sq[mv.tr][mv.tc].color==WHITE){if(mv.tr==7&&mv.tc==0)wRA=true;if(mv.tr==7&&mv.tc==7)wRH=true;}
            else{if(mv.tr==0&&mv.tc==0)bRA=true;if(mv.tr==0&&mv.tc==7)bRH=true;}
        }
        
        
        if(mv.ep){
            sq[mv.fr][mv.tc]={EMPTY,EMPTY};
        }
        
    
        epR=-1;epC=-1;
        

        if(sq[mv.fr][mv.fc].type==PAWN && abs(mv.tr-mv.fr)==2){
            epR=(mv.fr+mv.tr)/2;
            epC=mv.fc;
        }
        

        sq[mv.tr][mv.tc]=sq[mv.fr][mv.fc];
        sq[mv.fr][mv.fc]={EMPTY,EMPTY};
        

        if(mv.castle){
            int r=mv.fr;
            if(mv.tc==6){sq[r][5]=sq[r][7];sq[r][7]={EMPTY,EMPTY};}
            else{sq[r][3]=sq[r][0];sq[r][0]={EMPTY,EMPTY};}
        }
        

        if(mv.prom)sq[mv.tr][mv.tc].type=mv.prom;
        

        side=(side==WHITE)?BLACK:WHITE;
    }

    int eval(){
        int sc=0,pv[]={0,PAWN_VAL,KNIGHT_VAL,BISHOP_VAL,ROOK_VAL,QUEEN_VAL,KING_VAL};
        for(int r=0;r<8;r++)for(int c=0;c<8;c++)if(sq[r][c].type!=EMPTY){
            int v=pv[sq[r][c].type];
            switch(sq[r][c].type){
                case PAWN:v+=(sq[r][c].color==WHITE)?pawn_table[r][c]:pawn_table[7-r][c];break;
                case KNIGHT:v+=(sq[r][c].color==WHITE)?knight_table[r][c]:knight_table[7-r][c];break;
                case BISHOP:v+=(sq[r][c].color==WHITE)?bishop_table[r][c]:bishop_table[7-r][c];break;
                case ROOK:v+=(sq[r][c].color==WHITE)?rook_table[r][c]:rook_table[7-r][c];break;
                case QUEEN:v+=(sq[r][c].color==WHITE)?queen_table[r][c]:queen_table[7-r][c];break;
                case KING:v+=(sq[r][c].color==WHITE)?king_table[r][c]:king_table[7-r][c];break;
            }
            sc+=(sq[r][c].color==WHITE)?v:-v;
        }
        return sc;
    }

    int search(int d,int a,int b,bool mx){
        if(d==0)return eval();
        int col=mx?WHITE:BLACK;
        vector<Move>mv=gen(col);
        if(mv.empty()){if(inCheck(col))return mx?-INF+d:INF-d;return 0;}
        if(mx){int be=-INF;for(auto&m:mv){Board nb=*this;nb.make(m);int v=nb.search(d-1,a,b,false);be=max(be,v);a=max(a,v);if(b<=a)break;}return be;}
        else{int be=INF;for(auto&m:mv){Board nb=*this;nb.make(m);int v=nb.search(d-1,a,b,true);be=min(be,v);b=min(b,v);if(b<=a)break;}return be;}
    }

    Move best(){
        vector<Move>mv=gen(side);
        int savedSide=side;
        Move bm=mv[0];
        int be=(savedSide==WHITE)?-INF:INF;
        
        cout<<"\n===== AHAЛИЗ "<<mv.size()<<" ХОДОВ (ГЛУБИНА "<<MAX_DEPTH<<") =====\n";
        for(int i=0;i<mv.size();i++){
            Board nb=*this;
            nb.make(mv[i]);
            int v=nb.search(MAX_DEPTH-1,-INF,INF,savedSide!=WHITE);
            
            int opponent=nb.side;
            bool isCheck=nb.inCheck(opponent);
            bool isMate=isCheck && nb.gen(opponent).empty();
            
            if(i<7){
                string s;
                if(mv[i].castle)s=(mv[i].tc==6)?"O-O":"O-O-O";
                else{s+=(char)('a'+mv[i].fc);s+=to_string(8-mv[i].fr);s+=(sq[mv[i].tr][mv[i].tc].type!=EMPTY||mv[i].ep)?"x":"-";s+=(char)('a'+mv[i].tc);s+=to_string(8-mv[i].tr);if(mv[i].prom)s+="Q";}
                if(isMate)s+="#";
                else if(isCheck)s+="+";
                printf("  %2d. %-8s = %+d\n",i+1,s.c_str(),v);
            }
            
            if(isMate){bm=mv[i];be=v;break;}
            
            if((savedSide==WHITE && v>be)||(savedSide==BLACK && v<be)){
                be=v;bm=mv[i];
            }
        }
        string s;
        if(bm.castle)s=(bm.tc==6)?"O-O":"O-O-O";
        else{s+=(char)('a'+bm.fc);s+=to_string(8-bm.fr);s+=(sq[bm.tr][bm.tc].type!=EMPTY||bm.ep)?"x":"-";s+=(char)('a'+bm.tc);s+=to_string(8-bm.tr);if(bm.prom)s+="Q";}
        cout<<"ЛУЧШИЙ ХОД: "<<s<<" [ОЦЕНКА: "<<be<<"]\n";
        return bm;
    }

    void show(){
        cout<<"\n  a b c d e f g h\n";
        for(int r=0;r<8;r++){
            cout<<8-r<<" ";
            for(int c=0;c<8;c++){
                char p='.';
                if(sq[r][c].color==WHITE){switch(sq[r][c].type){case PAWN:p='P';break;case KNIGHT:p='N';break;case BISHOP:p='B';break;case ROOK:p='R';break;case QUEEN:p='Q';break;case KING:p='K';break;}}
                else if(sq[r][c].color==BLACK){switch(sq[r][c].type){case PAWN:p='p';break;case KNIGHT:p='n';break;case BISHOP:p='b';break;case ROOK:p='r';break;case QUEEN:p='q';break;case KING:p='k';break;}}
                cout<<p<<" ";
            }
            cout<<8-r<<"\n";
        }
        cout<<"  a b c d e f g h\n";
    }

        bool read(const string&in,Move&mv){
        mv={0,0,0,0,0,0,false,false};
        if(in=="O-O"){int r=(side==WHITE)?7:0;mv={r,4,r,6,0,0,true,false};return true;}
        if(in=="O-O-O"){int r=(side==WHITE)?7:0;mv={r,4,r,2,0,0,true,false};return true;}
        if(in.length()<4)return false;
        mv.fc=in[0]-'a';mv.fr=8-(in[1]-'0');mv.tc=in[2]-'a';mv.tr=8-(in[3]-'0');
        if(in.length()>4){switch(in[4]){case'q':mv.prom=QUEEN;break;case'r':mv.prom=ROOK;break;case'b':mv.prom=BISHOP;break;case'n':mv.prom=KNIGHT;break;default:return false;}}
        
        // АВТООПРЕДЕЛЕНИЕ EN PASSANT
        if(sq[mv.fr][mv.fc].type==PAWN && mv.fc!=mv.tc && sq[mv.tr][mv.tc].type==EMPTY){
            mv.ep=true;
        }
        
        return ok(mv.fr,mv.fc)&&ok(mv.tr,mv.tc);
    }

        bool legal(Move mv){
        vector<Move>m=gen(side);
        for(auto&x:m)
            if(x.fr==mv.fr&&x.fc==mv.fc&&x.tr==mv.tr&&x.tc==mv.tc&&x.prom==mv.prom&&x.castle==mv.castle&&x.ep==mv.ep)
                return true;
        return false;
    }
        };

int main(){
    Board bd;string in;Move mv;
    cout<<"ШАХМАТЫ: КОМПЬЮТЕР (БЕЛЫЕ) vs ВЫ (ЧЕРНЫЕ)\n";
    cout<<"ГЛУБИНА: "<<MAX_DEPTH<<" | ХОД: e7e5 | РОКИРОВКА: O-O\n\n";
    bd.show();
    
    cout<<"КОМП ДУМАЕТ...\n";
    time_t st=time(0);
    Move cm=bd.best();bd.make(cm);
    cout<<"ВРЕМЯ: "<<time(0)-st<<" СЕК\n";
    bd.show();
    
    while(true){
        if(bd.inCheck(BLACK))cout<<"ШАХ ЧЕРНЫМ!\n";
        cout<<"ВАШ ХОД: ";getline(cin,in);
        if(in=="quit")break;
        if(!bd.read(in,mv)||!bd.legal(mv)){cout<<"НЕВЕРНЫЙ ХОД!\n";continue;}
        bd.make(mv);bd.show();
        if(bd.inCheck(WHITE))cout<<"ШАХ БЕЛЫМ!\n";
        cout<<"КОМП ДУМАЕТ...\n";
        st=time(0);
        cm=bd.best();bd.make(cm);
        cout<<"ВРЕМЯ: "<<time(0)-st<<" СЕК\n";
        bd.show();
    }
}  