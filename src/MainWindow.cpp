#include "MainWindow.hpp"

#include "QT_GLRenderer.hpp"
#include <QDockWidget>
#include <QPushButton>
#include <QToolBar>
#include <QMenuBar>
#include <QSettings>
#include <QLabel>
#include <QLineEdit>

//constructs docks, saves as default layout, then restores previous user saved layout
MainWindow::MainWindow(){
    resize(1280, 720);

    setDockNestingEnabled(true);
    setAnimated(true);

    addToolBar(Qt::TopToolBarArea, createToolbarDock()); //add toolbar dock
    
    //create docks
    rendererDock = createRendererDock();
    timelineDock = createTimelineDock();
    sceneDock = createSceneDock();
    propertiesDock = createPropertiesDock();

    setupDefaultLayout(); //position created docks to the default layout

    //save it as the default layout
    defaultLayout = saveState();

    createMenuBar(); //File, Edit, etc.

    //restore user previous layout
    restoreLayout();
}

//callback on window close
void MainWindow::closeEvent(QCloseEvent* event){
    saveLayout(); //save current layout

    QMainWindow::closeEvent(event);
}

//sets up the default layout after the dock widgets are created
void MainWindow::setupDefaultLayout(){
    //This function is also used for restoring so this is included
    //make everything visible
    rendererDock->show();
    timelineDock->show();
    sceneDock->show();
    propertiesDock->show();

    //make them not floating
    rendererDock->setFloating(false);
    timelineDock->setFloating(false);
    sceneDock->setFloating(false);
    propertiesDock->setFloating(false);

    addDockWidget(Qt::LeftDockWidgetArea, rendererDock);
    //place each dock relative to the renderer and in relative sizes
    splitDockWidget(rendererDock, sceneDock, Qt::Horizontal);
    resizeDocks({rendererDock, sceneDock}, {3, 2}, Qt::Horizontal);

    splitDockWidget(rendererDock, timelineDock, Qt::Vertical);
    resizeDocks({rendererDock, timelineDock}, {4, 1}, Qt::Vertical);

    splitDockWidget(sceneDock, propertiesDock, Qt::Horizontal);
    resizeDocks({sceneDock, propertiesDock}, {1, 1}, Qt::Horizontal);
}

//create a fixed top menu bar
void MainWindow::createMenuBar(){
    QMenu* fileMenu = menuBar()->addMenu("&File");
    QMenu* editMenu = menuBar()->addMenu("&Edit");
    QMenu* viewMenu = menuBar()->addMenu("&View");

    //File
    fileMenu->addAction("Open...");
    fileMenu->addAction("Save");
    fileMenu->addSeparator();
    fileMenu->addAction("Exit", this, &QMainWindow::close);

    //Edit
    editMenu->addAction("Undo");
    editMenu->addAction("Redo");

    //View
    viewMenu->addAction(rendererDock->toggleViewAction());
    viewMenu->addAction(sceneDock->toggleViewAction());
    viewMenu->addAction(propertiesDock->toggleViewAction());
    viewMenu->addAction(timelineDock->toggleViewAction());

    viewMenu->addSeparator();

    viewMenu->addAction("Restore Default Layout", this,&MainWindow::setupDefaultLayout);
}

//save and restore the layout of docks
void MainWindow::saveLayout(){
    QSettings settings("CSIAUser","CSIA");

    settings.setValue("geometry",saveGeometry());
    settings.setValue("windowState",saveState());
}
void MainWindow::restoreLayout(){
    QSettings settings(
        "CSIAUser",
        "CSIA"
    );

    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());
}

//features enabled for dock widgets
auto QDFEATURES = QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable | QDockWidget::DockWidgetClosable;

//Create dockable widgets wrapping normal widgets
QToolBar* MainWindow::createToolbarDock(){
    QToolBar* toolbar = new QToolBar("Toolbar", this);
    toolbar->setObjectName("toolbar");

    toolbar->setMovable(true);
    toolbar->setFloatable(true);

    QAction* addParticleAction = toolbar->addAction("Add Particle");

    connect(addParticleAction, &QAction::triggered, this, [this](){
        ID id = scene.createParticle("Particle"); //create a particle in the scene

        refreshScenePanel(); //refresh scene panel display
        selectSceneObject(id); //select the created object

        if(rendererWidget){ //if renderer widget is present sync the scene
            rendererWidget->syncScene();
        }
    });
    


    toolbar->addAction("Add Field");

    //TODO: make this action actually work

    return toolbar;
}
QDockWidget* MainWindow::createRendererDock(){
    QDockWidget* dock = new QDockWidget("Renderer", this);
    dock->setObjectName("rendererDock");

    QWidget* dockContentWrapper = new QWidget(dock);
    dockContentWrapper->setProperty("role", "dockContentWrapper");

    QOpenGLWidget* renderer = createRenderer();

    QVBoxLayout* dockContentWrapperLayout = new QVBoxLayout(dockContentWrapper);
    dockContentWrapperLayout->addWidget(renderer);

    dock->setWidget(dockContentWrapper);

    dock->setFeatures(QDFEATURES);

    dock->setAllowedAreas(Qt::AllDockWidgetAreas);

    return dock;
}
QDockWidget* MainWindow::createTimelineDock(){
    QDockWidget* dock = new QDockWidget("Timeline", this);
    dock->setObjectName("timelineDock");

    QWidget* dockContentWrapper = new QWidget(dock);
    dockContentWrapper->setProperty("role", "dockContentWrapper");

    QWidget* timeline = createTimeline();

    QVBoxLayout* dockContentWrapperLayout = new QVBoxLayout(dockContentWrapper);
    dockContentWrapperLayout->addWidget(timeline);

    dock->setWidget(dockContentWrapper);

    dock->setFeatures(QDFEATURES);

    dock->setAllowedAreas(Qt::AllDockWidgetAreas);

    return dock;
}
QDockWidget* MainWindow::createSceneDock(){
    QDockWidget* dock = new QDockWidget("Scene", this);
    dock->setObjectName("sceneDock");

    QWidget* dockContentWrapper = new QWidget(dock);
    dockContentWrapper->setProperty("role", "dockContentWrapper");

    QWidget* panel = createScenePanel();

    QVBoxLayout* dockContentWrapperLayout = new QVBoxLayout(dockContentWrapper);
    dockContentWrapperLayout->addWidget(panel);

    dock->setWidget(dockContentWrapper);

    dock->setFeatures(QDFEATURES);

    dock->setAllowedAreas(Qt::AllDockWidgetAreas);

    return dock;
}
QDockWidget* MainWindow::createPropertiesDock(){
    QDockWidget* dock = new QDockWidget("Properties", this);
    dock->setObjectName("propertiesDock");

    QWidget* dockContentWrapper = new QWidget(dock);
    dockContentWrapper->setProperty("role", "dockContentWrapper");

    QWidget* panel = createPropertiesPanel();

    QVBoxLayout* dockContentWrapperLayout = new QVBoxLayout(dockContentWrapper);
    dockContentWrapperLayout->addWidget(panel);

    dock->setWidget(dockContentWrapper);

    dock->setFeatures(QDFEATURES);

    dock->setAllowedAreas(Qt::AllDockWidgetAreas);

    return dock;
}

//Create widgets used in dock widgets
QOpenGLWidget* MainWindow::createRenderer(){
    rendererWidget = new QT_GLRenderer();
    rendererWidget->setScene(&scene); //give managed scene to renderer

    return rendererWidget;
}
//TODO: make all functionalities related to the timeline
QWidget* MainWindow::createTimeline(){
    //timeline
    QWidget* timeline = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(timeline);

    //slider and time display
    QWidget* slidertime = new QWidget();
    QHBoxLayout* slidertimeLayout = new QHBoxLayout(slidertime);

    QSlider* slider = new QSlider(Qt::Horizontal);
    QLabel* time = new QLabel("0.00 s");

    slidertimeLayout->addWidget(slider, 1);
    slidertimeLayout->addWidget(time);

    //control buttons
    QWidget* buttons = new QWidget();
    QHBoxLayout* buttonsLayout = new QHBoxLayout(buttons);

    QPushButton* previous = new QPushButton("◀");
    QPushButton* play = new QPushButton("▶");
    QPushButton* pause = new QPushButton("▶|");
    QWidget* none = new QWidget();

    buttonsLayout->addWidget(previous);
    buttonsLayout->addWidget(play);
    buttonsLayout->addWidget(pause);
    buttonsLayout->addWidget(none, 1);

    layout->addWidget(slidertime);
    layout->addWidget(buttons);

    return timeline;
}
QWidget* MainWindow::createScenePanel(){
    QWidget* panel = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(panel);

    sceneTree = new QTreeWidget(panel); //lists scene objects
    sceneTree->setHeaderHidden(true);
    sceneTree->setSelectionMode(QAbstractItemView::SingleSelection);

    layout->addWidget(sceneTree);

    //on selection change
    connect(sceneTree, &QTreeWidget::currentItemChanged, this, [this](QTreeWidgetItem* current, QTreeWidgetItem*){
        if(current == nullptr){ //if nothing is selected
            selectedObjectID = 0;
            clearPropertiesPanel(); //show nothing in properties
            return;
        }
        
        //if something is selected
        ID id = (ID) current->data(0, Qt::UserRole).toULongLong();

        selectedObjectID = id;
        showSelectedObjectProperties(id);
    });

    refreshScenePanel();
    return panel;
}
QWidget* MainWindow::createPropertiesPanel(){
    QWidget* panel = new QWidget();
    propertiesLayout = new QFormLayout(panel);

    nameField = new QLineEdit(panel);
    propertiesLayout->addRow("Name:", nameField);

    char* axes[] = {"X", "Y", "Z"};
    
    propertiesLayout->addRow(new QLabel("Position(m):"));
    for(int i=0;i<3;i++){
        positionFields[i] = new QDoubleSpinBox(panel);
        positionFields[i]->setRange(-1000000.0, 1000000.0);
        positionFields[i]->setDecimals(3);
        positionFields[i]->setSingleStep(0.1);
        propertiesLayout->addRow(
            QString("\t%1:").arg(axes[i]),
            positionFields[i]
        );
    }
    propertiesLayout->addRow(new QLabel("Rotation(degrees):"));
    for(int i=0;i<3;i++){
        rotationFields[i] = new QDoubleSpinBox(panel);
        rotationFields[i]->setRange(-360000.0, 360000.0);
        rotationFields[i]->setDecimals(2);
        rotationFields[i]->setSingleStep(1.0);
        propertiesLayout->addRow(
            QString("\t%1:").arg(axes[i]),
            rotationFields[i]
        );
    }
    propertiesLayout->addRow(new QLabel("Scale:"));
    for(int i=0;i<3;i++){
        scaleFields[i] = new QDoubleSpinBox(panel);
        scaleFields[i]->setRange(-10000.0, 10000.0);
        scaleFields[i]->setDecimals(3);
        scaleFields[i]->setSingleStep(0.1);
        propertiesLayout->addRow(
            QString("\t%1:").arg(axes[i]),
            scaleFields[i]
        );
    }

    massField = new QDoubleSpinBox(panel);
    massField->setRange(-1000000000.0, 1000000000.0);
    massField->setDecimals(5);
    massField->setSingleStep(0.1);
    propertiesLayout->addRow("Mass(kg):", massField);

    chargeField = new QDoubleSpinBox(panel);
    chargeField->setRange(-1000000000.0, 1000000000.0);
    chargeField->setDecimals(5);
    chargeField->setSingleStep(0.1);
    propertiesLayout->addRow("Charge(C):", chargeField);

    //editing finished, save changes to the scene
    connect(nameField, &QLineEdit::editingFinished, this, [this](){
        //get selected object
        SceneObject* object = scene.getObject(selectedObjectID);

        if(object == nullptr){ //no object selected
            return;
        }

        QString name = nameField->text().trimmed();

        if(name.isEmpty()){ //if name field empty restore to old name
            nameField->setText(QString::fromStdString(object->getName()));
            return;
        }

        object->setName(name.toStdString());

        for(int i=0;i<sceneTree->topLevelItemCount();i++){
            QTreeWidgetItem* item = sceneTree->topLevelItem(i);

            if(item->data(0, Qt::UserRole).toULongLong() == selectedObjectID){
                item->setText(0, "Particle: " + name);
                break;
            }
        }
    });
    //non name fields connected to applyPropertyEdits()
    for(auto* field : positionFields){
        connect(field, &QDoubleSpinBox::valueChanged, this, [this](double){ applyPropertyEdits(); });
    }
    for(auto* field : rotationFields){
        connect(field, &QDoubleSpinBox::valueChanged, this, [this](double){ applyPropertyEdits(); });
    }
    for(auto* field : scaleFields){
        connect(field, &QDoubleSpinBox::valueChanged, this, [this](double){ applyPropertyEdits(); });
    }

    connect(massField, &QDoubleSpinBox::valueChanged, this, [this](double){ applyPropertyEdits(); });
    connect(chargeField, &QDoubleSpinBox::valueChanged, this, [this](double){ applyPropertyEdits(); });

    clearPropertiesPanel();
    return panel;
}

//Scene panel related functions
//refreshes the scene panel using scene
void MainWindow::refreshScenePanel(){
    if(sceneTree == nullptr){
        return;
    }

    sceneTree->clear();

    for(const auto& [id, object] : scene.getObjects()){
        QString typeName;

        switch(object->getType()){
            case SceneObjectType::PointParticle:
                typeName = "Particle";
                break;
            case SceneObjectType::FieldVolume:
                typeName = "Field";
                break;
        }

        QString itemName = QString::fromStdString(object->getName());

        QTreeWidgetItem* item = new QTreeWidgetItem(sceneTree);
        item->setText(0, typeName + ": " + itemName);
        item->setData(0, Qt::UserRole, QVariant::fromValue<qulonglong>(id));
    }
}
//make properties panel show properties of object [id]
void MainWindow::showSelectedObjectProperties(ID id){
    SceneObject* object = scene.getObject(id);

    if(object == nullptr){
        selectedObjectID = 0;
        clearPropertiesPanel();
        return;
    }

    selectedObjectID = id;

    QSignalBlocker blockName(nameField);
    QSignalBlocker blockMass(massField);
    QSignalBlocker blockCharge(chargeField);

    nameField->setText(QString::fromStdString(object->getName()));
    nameField->setEnabled(true);

    const Transform& transform = object->getTransform();

    float position[] = {
        transform.position.x,
        transform.position.y,
        transform.position.z
    };

    float rotation[] = {
        transform.rotation.x,
        transform.rotation.y,
        transform.rotation.z
    };

    float scale[] = {
        transform.scale.x,
        transform.scale.y,
        transform.scale.z
    };

    for(int i=0;i<3;i++){
        QSignalBlocker blockPosition(positionFields[i]);
        QSignalBlocker blockRotation(rotationFields[i]);
        QSignalBlocker blockScale(scaleFields[i]);

        positionFields[i]->setValue(position[i]);
        rotationFields[i]->setValue(rotation[i]);
        scaleFields[i]->setValue(scale[i]);

        positionFields[i]->setEnabled(true);
        rotationFields[i]->setEnabled(true);
        scaleFields[i]->setEnabled(true);
    }

    bool isParticle = object->getType() == SceneObjectType::PointParticle;

    massField->setEnabled(isParticle);
    chargeField->setEnabled(isParticle);

    if(isParticle){
        PointParticle* particle = (PointParticle*)object;
        massField->setValue(particle->getMass());
        chargeField->setValue(particle->getCharge());
    }
}

//clears properties panel so it shows nothing
void MainWindow::clearPropertiesPanel(){
    nameField->clear();
    nameField->setEnabled(false);
    for(int i=0;i<3;i++){
        positionFields[i]->setEnabled(false);
        rotationFields[i]->setEnabled(false);
        scaleFields[i]->setEnabled(false);
    }
    massField->setEnabled(false);
    chargeField->setEnabled(false);
}
//highlight object with a specific id in the scene tree
void MainWindow::selectSceneObject(ID id){
    if(sceneTree == nullptr){
        return;
    }
    //linear searches in sceneTree for the object with the id, then selects it
    for(int i=0;i<sceneTree->topLevelItemCount();i++){
        QTreeWidgetItem* item = sceneTree->topLevelItem(i);

        if(item->data(0, Qt::UserRole).toULongLong() == id){
            sceneTree->setCurrentItem(item);
            return;
        }
    }
}
//apply property edits to non-name attributes of selected item, syncs the renderer
void MainWindow::applyPropertyEdits(){
    SceneObject* object = scene.getObject(selectedObjectID);

    if(object == nullptr){
        return;
    }

    glm::vec3 position(
        positionFields[0]->value(),
        positionFields[1]->value(),
        positionFields[2]->value()
    );

    glm::vec3 rotation(
        rotationFields[0]->value(),
        rotationFields[1]->value(),
        rotationFields[2]->value()
    );

    glm::vec3 scale(
        scaleFields[0]->value(),
        scaleFields[1]->value(),
        scaleFields[2]->value()
    );

    object->setPosition(position);
    object->setRotation(rotation);
    object->setScale(scale);

    if(object->getType() == SceneObjectType::PointParticle){
        PointParticle* particle = (PointParticle*)object;
        particle->setMass(massField->value());
        particle->setCharge(chargeField->value());
    }

    //visual changes
    if(rendererWidget){
        rendererWidget->syncScene();
    }
}
