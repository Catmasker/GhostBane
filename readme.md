----------项目整体介绍----------

----项目结构----
  --代码文件--
    Game.h/cpp
        Game<Singleton>
    Window.h/cpp
        Window<Singleton> 
        ParticleSystem<Singleton> 
    Individual.h/cpp
        Individual(抽象基类)
        player(继承Individual)
        weapon 
        enemy(继承Individual)
        boss(继承enemy)
        IndividualManager<Singleton>
    Resource.h/cpp
        Chinese_Font<Singleton> 
        SoundManager<Singleton>
    Bubble.h/cpp
        Bubble

  --其余文件--
    UML.png
    UML.puml
    CMakeList.txt
    Readme.md
    include
        raylib.h
    src
        libraylib.a
    sounds
        全部音频文件



----UML----
1.UML类关系图：见UML.png或UML.puml
![UML.png](UML.png)
2.各类UML图
