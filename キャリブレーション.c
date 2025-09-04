//--------------------------------------------------------------------------------
#include "D_Main.h"
#include "D_I2C.h"
#include "D_SIO.h"
#include "D_EIO.h"
//--------------------------------------------------------------------------------
// Program Name : キャリブレーション.C
//--------------------------------------------------------------------------------
void user_main(void)
{
    BOOL set_hmc(void);
    BYTE adrs = HMC_ADRS;
    BYTE n = 0;
    gI2C_Buf[n++] = 0x47; //"G"
    gI2C_Buf[n++] = 0x74; //
    gI2C_Buf[n++] = 0x72; //Operational mode
    i2c_send(adrs, n);
    gI2C_Buf[0] = 0x4c; //"L"
    i2c_send(adrs, 1);
      	// モード変更終了
    wait_ms(100);
    set_Led(1, LED_ON);
      	// キャリブレーション
    lcd_putX(1, (ROMC *)"ｷｬﾘﾌﾞﾚｰｼｮﾝ");
    motor(30, -30);
    wait_ms(500);
    gI2C_Buf[0] = 0x43;//"C"
    i2c_send(adrs, 1);
    wait_ms(20000);
    gI2C_Buf[0] = 0x45;//"E"
    i2c_send(adrs, 1);
      	// 終了
    wait_ms(500);
    motor(0, 0);
    set_Led(2, LED_ON);
    lcd_putX(1, (ROMC *)"END");
    wait_ms(100);
}
//--------------------------------------------------------------------------------
