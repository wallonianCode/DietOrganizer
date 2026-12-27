#ifndef DIETMANAGER_MAINWINDOW_HPP
#define DIETMANAGER_MAINWINDOW_HPP

#include <QMainWindow>

/*
 * In this class, the label and listWidget attributes are declared, not 
 * instantiated. Therefore, there is no need to include <QLabel> & 
 * <QListWidget>. This would add the full declaration of these classes.
 * This would bloat this header for no purpose.
 * This header has to be processed by the translation units every time it  * is included into another class.
 * Better reduce compile-time dependencies.
 * <QLabel> & <QListWidget> will be added to the source file.
 */
class QLabel;
class QListWidget;

namespace DietManager
{

class MainWindow : public QMainWindow
{
public:
		/*
		 * The main window will normally have no parent widget.
		 * This parameter however, makes MainWindow compatible with 
		 * Qt's ownership system.
		 */
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void createMenus();
    void createCentralWidget();

    void addRecipe();
    void editRecipe();
    void removeRecipe();
	
		/*
		 * Qt's parent-child ownership system manages the lifetime of 
		 * pointers to widgets.
		 *
		 * Qt's parent-child ownership system.
		 * -> provides an automatic memory-management mechanism for objects
		 *    derived from QObject, particularly GUI widgets.
		 *
		 * QWidget* window = new QWidget();
		 * QPushButton* button = new QPushButton(window);
		 *
		 * delete window;
		 * -> the parent (window) assumes ownership of the child.
		 *    the parent must be passed as a constructor argument.
		 *    - in this way, Qt registers the child in the parent's 
		 *      internal list of children.
		 *      This list may be accessed in the following way:
		 *      	parent->children();
		 *      	child->parent();
		 *    as the parent is destroyed, the child is also destroyed.
		 *    (the parent maintains responsibility for destroying its 
		 *     children).
		 *    as the child is destroyed, it is removed from the parent's 
		 *    children list.
		 *
		 * QPushButton* addButton = new QPushButton("Add recipe");
		 * buttonLayout->addWidget(addButton);
		 * -> here, no parent has been specified to the constructor.
		 *    However, when a widget is inserted into a layout that belongs 
		 *    to a widget hierarchy, Qt establishes the appropriate widget 
		 *    parent relationship.
		 *
		 * Qt destroys local objects in reverse construction order.
		 * Therefore, this is not recommended:
		 *  	QPushButton button("Quit");
		 *
     * 		QWidget window;
		 *
     *    button.setParent(&window);
		 *
		 *    -> when window is destroyed, it attempts to destroy child 
		 *       button, even though button is a stack object.
		 *       The button would then be destroyed once again once its 
		 *       scope ends. (this can result in undefined behavior).
		 * Henceforth, dynamically allocated child objects are the usual 
		 * approach. 
		 *
		 * Do not use smart pointer! 
		 * 	Since the parent assumes ownership, putting the child into an 
		 * 	std::unique_ptr would introduce two competing ownership 
		 * 	mechanism.
		 * 	An unique_ptr is movable, but not copy-constuctible. 
		 * 	In this way, it ensures the unicity of the ownership.
		 * 	A shared_ptr is movable & copy-constructible. It holds 
		 * 	a reference counter that gets increased every time a 
		 * 	new owner is added.
		 *
		 * std::weak_ptr: might be used to refer to the object managed 
		 * by a shared_ptr, without owning it (it does not 'point' to it).
		 * 
		 * auto shared = std::make_shared<Recipe>();
		 *
		 * std::weak_ptr<Recipe> weak = shared;
		 *
		 * Once shared has been destroyed, weak becomes 'expired'.
		 *  weak.expired() = true;
		 *  Before checking the expiration status of a pointer, 
		 *  it is recommended to lock the pointer.
		 *  This prevents other owners to release the object between the 
		 *  expiration check and the attempt to access it.
		 *
		 * Stack/Heap
		 *  -> The Heap (free store) is the memory area from which 
		 *     dynamically allocated storage is obtained.
		 *     Dynamic allocation: the object exists until explicitely 
		 *     destroyed or its owning mechanism destroys it, independently 
		 *     of the scope in which the pointer was declared.
		 *  -> Stack: informal term for memory commonly allocated for 
		 *            automatic storage duration.
		 */
    QListWidget* recipeList_;
    QLabel* recipeDetails_;
};

}

#endif
