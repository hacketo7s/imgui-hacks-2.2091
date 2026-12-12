# imgui-hacks-2.2091

made with help of geode bindings addresses (as usual lol) <br>
standalone dll with minhook, specifically a Proxy dll for libcocos2d
the proxy.def file was made with a program in one of my other repositories i forgot

Some hacks I made while I was away from my main laptop working on startpos cloning <br>

I tried a fair bit to make clicks on the imgui panel go to the game, but idk and its not THAT big of a deal for me. <br>
I ONLY made the cocos headers because I wanted the respawn delay logic to look like eclipse mod menu's loll <br>
Oh yeah the hook logic was copied from eclipse mod menu, goats <br>
Im using getprocaddress() for calling cocos functions because im compiling with gcc, which cannot link with the cocos windows lib blah blah on geode's repository, TLDR; c++ abi incompatabilities <br>
