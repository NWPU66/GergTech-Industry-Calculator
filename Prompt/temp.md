目前测试下来，交互的问题似乎比较大，我们来一步一步的改。

首先我需要将Node的UI逻辑从ProductionGraph中分离出来。创建两个文件，NodeWidget.h和NodeWidget.cpp，它们整体上使用“组合”设计模式，以下是演示，不一定完全按照我写的来，此处只表示大致思想：

// Widget基类
class Widget{
public:
    bool isMouseOver(){
        if(isInsideBoundaryBox){
            return true;
        }
        return false;
    }

private:
    string name;
    position;
    struct BoundaryBox{
        ......
    } boundaryBox;
};

//另一个子类
class NodeWidget : public Widget{
public:
    NodeWidget(RecipeNode& node){}

    bool isHovingTitle(){...}
    bool isHovingPort(){...}
    bool isHovingBody(){
        if(isMouseOverTitle() || isMouseOverPort()){
            return false;
        }
        return NodeWidget::isMouseOver();
    }

private:
    RecipeNode& node;

    Widget tilte;
    vector<Widget> ports;
}

//预制Node组件
class DefaultNodePort : public Widget{
public:
    DefaultNodePort(){}

private:
    const int DefaultPortRadius = ......;
    const color DefaultPortColor = ......;
}

class DefaultNodeTilte : public Widget{
public:
    DefaultNodeTilte(){}

private:
    const int DefaultTitleName = ......;
    const color DefaultTilteColor = ......;
}

在逻辑上，一个Node由3部分组成，并且title和port检测的优先级比body更高：

1. title：一个图块。左键可以拖动整个Node，右键可以弹出菜单
2. body：本质只一个imgui window，左键点击后会在右侧的属性栏显示该Node的属性，右键无效果
3. port：也是一个图块，左键可以拖动连接线，右键无效果
