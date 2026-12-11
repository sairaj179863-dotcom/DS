#include <iostream>
using namespace std;

struct Folder
{
string name; //folder name
Folder *left, *right; // Stores the address of the left and right subfolder.
};

Folder* createFolder(string name) // creates a function that receives a folder name.
{
Folder* newFolder = new Folder; // creates a new folder node in memory.
newFolder-&gt;name = name; // stores the folder name.
newFolder-&gt;left = NULL; // means there is no left subfolder initially.
newFolder-&gt;right = NULL; // means there is no right subfolder initially.
return newFolder;
}

void preorder(Folder* root)
{

if (root == NULL)
return;

cout &lt;&lt; root-&gt;name &lt;&lt; &quot; &quot;;
preorder(root-&gt;left);
preorder(root-&gt;right);
}

void searchFolder(Folder* root, string key)
{
if (root == NULL)
return;

if (root-&gt;name == key)
cout &lt;&lt; &quot;Folder found!&quot;;
else
{
searchFolder(root-&gt;left, key);
searchFolder(root-&gt;right, key);
}
}

int main()
{
Folder* root = createFolder(&quot;Main&quot;);

root-&gt;left = createFolder(&quot;Documents&quot;);

root-&gt;right = createFolder(&quot;Pictures&quot;);

root-&gt;left-&gt;left = createFolder(&quot;Assignments&quot;);
root-&gt;left-&gt;right = createFolder(&quot;Notes&quot;);

cout &lt;&lt; &quot;Folder Structure: &quot;;
preorder(root);

cout &lt;&lt; &quot;\n\nSearching for Notes: &quot;;
searchFolder(root, &quot;Notes&quot;);

return 0;
}
