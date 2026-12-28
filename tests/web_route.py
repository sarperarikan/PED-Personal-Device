"""Exercise the remote branch of voiceRequest with fake hardware and gateway."""
from pathlib import Path
import subprocess
root=Path(__file__).resolve().parents[1]
src=(root/'board/voice_io.h').read_text(encoding='utf8')
branch=src.split('if(agents::remote()){',1)[1].split('ready();return;',1)[0]
code=r'''
#include <cstring>
#include <cstdio>
static int captures,calls,promptID,status;
static bool noVoice,cancelled,english;
static char encoded[20];
static const char* text="";
namespace agents {
struct Target { int host,port,path,token; };
Target active(){return {};}
}
struct Music {void stop(){};} music;
struct Wifi {void setSleep(bool){}} WiFi;
namespace prompt {
int cancelled(){return 1;} int noVoice(){return 2;}
int webFailed(){return 3;} int errorTone(){return 4;}
int menu(unsigned n){return n;}
}
void play(int id){promptID=id;}
unsigned capture(){captures++;return 2;}
namespace relay{
bool run(int,int,int,int,const char*,unsigned frames, Music&,bool web=false,int* http=nullptr){
    if(http)*http=status;
    calls+=frames==2 ? (web?1:10) : 100;
    return status==200;
}
}
void exercise(bool force){
    bool ok=true,sleep=false,rec=true;
    captures=calls=promptID=0;
''' +branch+r'''
}
int main(){
 status=200; exercise(true);
 if(captures!=1||calls!=1||promptID){printf("W captures=%d relays=%d prompt=%d\\n",captures,calls,promptID);return 1;}
 exercise(false);if(captures!=1||calls!=10||promptID)return 2;
 status=501; exercise(true);if(promptID!=169)return 3;
 status=424; exercise(true);if(promptID!=3)return 4;
 status=502; exercise(true);if(promptID!=4)return 5;
 cancelled=true;exercise(true);if(calls||promptID!=1)return 6;
 puts("Web and ordinary voice routing PASS");
}
'''
p=root/'target/web_route.cpp'
p.parent.mkdir(exist_ok=True)
p.write_text(code,encoding="utf8")
subprocess.run(['cl','/nologo','/EHsc','/std:c++17',str(p),'/Fotarget/web_route.obj','/Fetarget/web_route.exe'],cwd=root,check=True)
raise SystemExit(subprocess.call([root/'target/web_route.exe']))
