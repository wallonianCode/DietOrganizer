#include <DietManager/MainWindow.hpp>

#include <QAction>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>


namespace DietManager
{

/*
 * The compiler obtains the default argument from the declaration.
 * Repeating it in the definition would cause a redefinition error
 * if both declarations are visible in the same scope.
 */
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      recipeList_(nullptr),
      recipeDetails_(nullptr)
{
	 /**
     * Both the central widget and the layout will survive the
     * constructor on the heap. The pointers themselves, and thereby
     * the access to these objects, will be gone right after object
     * creation. We do not need them. The Layout is intended to
     * remain the same, and the central widget will not move.
     * Both will be destructed according to Qt's ownership management
     * system.
     */

    createMenus();
    createCentralWidget();
}


void MainWindow::createMenus()
{
    // File menu
		/*
		 * QMenuBar: the horizontal menu bar at the top of the window.
		 * QMenu:    an individual menu, such as File or Help
		 * QAction:  an individual command, such as Exit or About
		 */

		/*
		 * menuBar() is a member function inherited by our MainWindow from 
		 *           QMainWindow. It returns a pointer to the QMenuBar 
		 *           belonging to our main window.
		 *           There is no need to create a QMenuBar oneself.
		 * QMenu::addMenu() returns a pointer to the newly created QMenu 
		 * 									instance.
		 * A menu essentially is a container for QAction objects.
		 */
    QMenu* fileMenu = menuBar()->addMenu("&File");

    QAction* exitAction = fileMenu->addAction("E&xit");
		/*
		 * The connect() function is one of the central mechanisms of Qt.
		 * It establishes a communication channel between two objects, 
		 * allowing one object to notify another that something has 
		 * happened.
		 *
		 * Signal & Slot mechanism
		 *  1. The QAction emits a signal indicating that it has been 
		 *     triggered.
		 *  2. MainWindow: receives that signal and executes its close() 
		 *  	 function.
		 */
    connect(exitAction, &QAction::triggered, 
				this, &QWidget::close);

    // Help menu
    QMenu* helpMenu = menuBar()->addMenu("&Help");

    QAction* aboutAction = helpMenu->addAction("&About");
		/*
		 * The signal can also be, rather than a member function, a 
		 * lambda expression.
		 */
    connect(aboutAction,
            &QAction::triggered,
            this,
            [this]()
            {
                QMessageBox::about(
                    this,
                    "About DietManager",
                    "DietManager\nA food and recipe management \
										application.");
            });
}


void MainWindow::createCentralWidget()
{
    // Create central widget
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Create main layout
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    // Create content layout
    QHBoxLayout* contentLayout = new QHBoxLayout();

    // Recipe catalogue
    QVBoxLayout* recipeLayout = new QVBoxLayout();

    QLabel* recipeTitle = new QLabel("Recipes");
    recipeList_ = new QListWidget();

    recipeLayout->addWidget(recipeTitle);
    recipeLayout->addWidget(recipeList_);

    // Recipe details
    QVBoxLayout* detailsLayout = new QVBoxLayout();

    QLabel* detailsTitle = new QLabel("Recipe details");
    recipeDetails_ = new QLabel("Select a recipe.");

    recipeDetails_->setWordWrap(true);
    recipeDetails_->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    detailsLayout->addWidget(detailsTitle);
    detailsLayout->addWidget(recipeDetails_);

    // Assemble content layout
    contentLayout->addLayout(recipeLayout, 1);
    contentLayout->addLayout(detailsLayout, 2);

    mainLayout->addLayout(contentLayout);

    // Recipe actions
    QHBoxLayout* buttonLayout = new QHBoxLayout();

    QPushButton* addButton = new QPushButton("Add recipe");
    QPushButton* editButton = new QPushButton("Edit recipe");
    QPushButton* removeButton = new QPushButton("Remove recipe");

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(removeButton);

    mainLayout->addLayout(buttonLayout);
}

void MainWindow::addRecipe()
{
}
void MainWindow::editRecipe()
{
}
void MainWindow::removeRecipe()
{
}

}; // namespace DietManager
