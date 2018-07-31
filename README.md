1,BD7210基于lib180529版本开发

	asm (" message' *        SDK  NAME  :      BFScales.c   	       * ' ");
	
	asm (" message' *   Compiler   Ver. :      V3.52                   * ' ");
	
	asm (" message' *   IDE3000    Ver. :      V7.96                   * ' ");
	
	asm (" message' *   RELEASE    Ver. :      2.0.2                   * ' ");
	
	asm (" message' *   RELEASE   DATA  :     2018/05/29               * ' ");
	
	asm (" message' *__________________________________________________* ' ");
	
	asm (" message' *    MCU / CFG Ver. :   BH66F2650 / 1.8            * ' ");
	
	asm (" message' *                       BH66F2660 / 1.2            * ' ");
	
	asm (" message' **************************************************** ' ");
	
	此版本编译器需要勾选enum为byte。
	
2，人体阻抗预设：

	差不多1Ω150的ADC值，建議設置300到1500之間。
	
	需求，双手握持姿势保持不变。
	
3，体重采样：

	可以此为参考
	
			82635   534069
			
						87331
						
			97b58	621400
			
						87313
						
			ad069   708713
			
						87295
						
			c2568   796008
			
4，测体重，和测量体脂需求同一个软件，方便管理。
