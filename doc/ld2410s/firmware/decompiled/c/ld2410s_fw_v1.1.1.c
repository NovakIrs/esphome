// Application code of the LD2410S firmware V1.1.1.
// Ghidra 12.2 decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.
// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.
#include "ghidra_types.h"

// ===== remap_vectors_and_start @ 08003748 =====

/* Name: high confidence. Copies 0x30 vectors from 0x08002C00 to RAM, VTOR=0x20000000, calls app
   init 0x0800DEAC */

undefined4 remap_vectors_and_start(void)

{
  byte bVar1;
  
  for (bVar1 = 0; bVar1 < 0x30; bVar1 = bVar1 + 1) {
    *(undefined4 *)(&DAT_20000000 + (uint)bVar1 * 4) =
         *(undefined4 *)(&DAT_08002c00 + (uint)bVar1 * 4);
  }
  DAT_e000ed08 = 0x20000000;
  app_main();
  return 0;
}


// ===== lptim1_init @ 080037a0 =====

/* Name: high confidence. Handle Instance=0x40007C00 (LPTIM1), prescaler 0xE00, HAL init call, hang
   on error */

void lptim1_init(void)

{
  int iVar1;
  
  DAT_20000bf8 = &DAT_40007c00;
  DAT_20000bfc = 0xe00;
  DAT_20000c00 = 0;
  iVar1 = lptim_init();
  if (iVar1 == 0) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== lptim1_start_single_shot @ 080037c8 =====

/* Name: high confidence. LPTIM IER|=ARRM, CR|=EN, ARR=g_cfg byte 0x200000DA, 0x41 us delay,
   CR|=SNGSTRT */

void lptim1_start_single_shot(void)

{
  *(uint *)(DAT_20000bf8 + 8) = *(uint *)(DAT_20000bf8 + 8) | 2;
  *(uint *)(DAT_20000bf8 + 0x10) = *(uint *)(DAT_20000bf8 + 0x10) | 1;
  *(uint *)(DAT_20000bf8 + 0x18) = (uint)DAT_200000da;
  delay_us(0x41);
  *(uint *)(DAT_20000bf8 + 0x10) = *(uint *)(DAT_20000bf8 + 0x10) | 2;
  return;
}


// ===== system_clock_config @ 0800380c =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Name: high confidence. RCC osc/clock config, HSI trim from 0x1FFF0F10, LPTIM1 clksel, RCC_APBENR1
   bit31 */

uint system_clock_config(void)

{
  uint uVar1;
  int iVar2;
  undefined4 local_5c [4];
  undefined4 local_4c;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_28;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  __aeabi_memclr((undefined *)&local_34,0x2c);
  local_38 = 0;
  local_3c = 0;
  local_40 = 0;
  local_44 = 0;
  local_34 = 0xf;
  local_20 = 0x100;
  local_1c = 0;
  local_18 = (_DAT_1fff0f10 & 0x1fff) + 0x8000;
  local_30 = 0;
  local_14 = 1;
  local_28 = 0;
  local_10 = 2;
  local_c = 0;
  iVar2 = rcc_osc_config(&local_34);
  if (iVar2 != 0) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  local_44 = 7;
  local_40 = 2;
  local_3c = 0;
  local_38 = 0;
  iVar2 = rcc_clock_config(&local_44,1);
  if (iVar2 != 0) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  local_5c[0] = 0x200;
  local_4c = 0x40000;
  iVar2 = rcc_periph_clk_config(local_5c);
  if (iVar2 == 0) {
    uVar1 = DAT_4002103c;
    DAT_4002103c = uVar1 | 0x80000000;
    uVar1 = DAT_4002103c;
    return uVar1 & 0x80000000;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== delay_us @ 080038bc =====

/* Name: high confidence. SysTick LOAD=us*(SystemCoreClock/1e6), poll COUNTFLAG, then stop SysTick
    */

void delay_us(int param_1)

{
  uint uVar1;
  
  systick_irq_disable();
  uVar1 = __aeabi_uidiv(DAT_200000ec,1000000);
  DAT_e000e014 = param_1 * uVar1;
  DAT_e000e018 = 0;
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 | 1;
  do {
    uVar1 = DAT_e000e010;
  } while ((uVar1 & 1) != 0 && (uVar1 & 0x10000) == 0);
  DAT_e000e010 = 0;
  DAT_e000e018 = 0;
  return;
}


// ===== config_load_from_flash @ 08003948 =====

/* Name: high confidence. Copies N words from flash 0x0800F804 into buffer; called with
   g_work_config, 0x17 words */

void config_load_from_flash(int param_1,uint param_2)

{
  uint local_c;
  
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    *(undefined4 *)(param_1 + local_c * 4) = *(undefined4 *)(&DAT_0800f804 + local_c * 4);
  }
  return;
}


// ===== config_flash_header @ 08003980 =====

/* Name: high confidence. Wrapper returning word at 0x0800F800; -1 (erased) selects default
   thresholds */

void config_flash_header(void)

{
  flash_param_page_header();
  return;
}


// ===== config_save_to_flash @ 08003988 =====

/* Name: high confidence. Wrapper: saves g_work_config (0x5C bytes) via flash page writer; after cmd
   0x70-0x78 */

void config_save_to_flash(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  flash_save_param_page(param_1,param_2 & 0xffff,param_2,param_4,param_2);
  return;
}


// ===== auto_threshold_process_frame @ 080039a8 =====

/* Name: medium confidence. Report type 3 path: on radar frame run DSP, set LPTIM period 0x3D,
   count, auto-thresh step */

void auto_threshold_process_frame(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = radar_collect_chirp(param_1,param_2 & 0xffff,3,3,param_2);
  if (iVar1 == 1) {
    on_radar_frame();
    DAT_20001498 = 1;
    coherent_average_4chirp();
    compute_energy_and_autothr_avg();
    DAT_200000da = 0x3d;
    DAT_20000dda = DAT_20000dda + 1;
    auto_threshold_step();
  }
  return;
}


// ===== process_radar_frame @ 08003a00 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: medium confidence. Per-frame processing and report step called from radar_frame_dispatch
   (not the C main) */

undefined2 process_radar_frame(undefined4 param_1,undefined2 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined2 local_c;
  
  __aeabi_memclr(&g_output,0x48);
  iVar1 = radar_collect_chirp(param_1,param_2,(undefined1)g_cfg);
  if (iVar1 == 1) {
    on_radar_frame();
    DAT_20001498 = 1;
    DAT_200016fa = 0;
    DAT_200016f8 = 0;
    coherent_average();
    memcpy(&DAT_200000e2,(undefined *)&g_cfg,10);
    uVar2 = detect_target();
    DAT_200016f8 = (undefined2)uVar2;
    DAT_200016fa = (undefined2)((uint)uVar2 >> 0x10);
    iVar1 = cfg_mode_out_of_range(_g_cfg,_DAT_200000dc,DAT_200000e0);
    if (iVar1 == 0) {
      detect_state_machine_step(CONCAT22(DAT_200016fa,DAT_200016f8));
      detect_state_apply_params();
    }
    build_radar_reg_init_table((undefined1)g_cfg);
    copy_to_output_and_distance(&DAT_200016f8);
    local_c = build_report_frame();
  }
  else {
    local_c = 0;
  }
  return local_c;
}


// ===== radar_seq_update_counter @ 08003af4 =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* Name: low confidence. Frame counter mod 0x20000C84 into 0x200007DC/DD with skip count 0x200000CC
   (type 0/3) */

void radar_seq_update_counter(byte param_1)

{
  byte extraout_r1;
  byte extraout_r1_00;
  
  if (DAT_200000cc == '\0') {
    __aeabi_uidiv((uint)param_1,(uint)DAT_20000c84);
    DAT_200007dc = extraout_r1_00;
    __aeabi_uidiv(DAT_200007dd + 1,(uint)DAT_20000c84);
    DAT_200007dd = DAT_200007dc;
  }
  else {
    DAT_200000cc = DAT_200000cc + -1;
    __aeabi_uidiv((uint)param_1,(uint)DAT_20000c84);
    DAT_200007dd = extraout_r1;
  }
  DAT_200007dc = DAT_200007dd;
  return;
}


// ===== radar_seq_store_type1_counter @ 08003b7c =====

/* Name: low confidence. Type-1 radar frame: decrement skip count 0x200000CD, store counter in
   0x200007DE */

void radar_seq_store_type1_counter(undefined2 param_1)

{
  if (DAT_200000cd != '\0') {
    DAT_200000cd = DAT_200000cd + -1;
  }
  DAT_200007de = param_1;
  return;
}


// ===== cmd_0070_72_74_76_78_write_param_group @ 08003bc4 =====

undefined2
cmd_0070_72_74_76_78_write_param_group
          (short *param_1,ushort param_2,undefined4 param_3,undefined2 *param_4)

{
  byte bVar1;
  int iVar2;
  undefined2 local_c;
  
  if ((DAT_200010e0 == 0) || (param_2 < 8)) {
    *param_4 = 0;
    local_c = 1;
  }
  else {
    config_timeout_restart();
    if (*param_1 == 0x70) {
      for (bVar1 = 0; iVar2 = __aeabi_idiv(param_2 - 2,6), (int)(uint)bVar1 < iVar2;
          bVar1 = bVar1 + 1) {
        switch(param_1[(uint)bVar1 * 3 + 1]) {
        case 0:
          g_cfg = CONCAT11(g_cfg._1_1_,(char)param_1[(uint)bVar1 * 3 + 2]);
          iVar2 = cfg_mode_out_of_range
                            (CONCAT22(DAT_200000da,g_cfg),CONCAT22(DAT_200000de,DAT_200000dc),
                             DAT_200000e0);
          if (iVar2 == 0) {
            g_cfg = g_cfg & 0xff00;
          }
          break;
        case 1:
          DAT_200014df = (undefined1)param_1[(uint)bVar1 * 3 + 2];
          break;
        case 2:
          DAT_200014ec = (ushort)param_1[(uint)bVar1 * 3 + 2] & 0xff;
          break;
        case 3:
          DAT_200014f0 = (undefined1)param_1[(uint)bVar1 * 3 + 2];
          break;
        case 4:
          DAT_200014f1 = (undefined1)param_1[(uint)bVar1 * 3 + 2];
          break;
        case 5:
          DAT_200014de = (byte)param_1[(uint)bVar1 * 3 + 2];
          if (DAT_200014de <= DAT_200014e0) {
            if (DAT_200014e0 == 0) {
              DAT_200014de = 1;
              DAT_200014e0 = 0;
            }
            else if (DAT_200014e0 == 0x10) {
              DAT_200014e0 = 0xf;
              DAT_200014de = 0x10;
            }
            else {
              DAT_200014de = DAT_200014e0 + 1;
            }
          }
          break;
        case 6:
          DAT_200014dc = (undefined1)param_1[(uint)bVar1 * 3 + 2];
          break;
        case 7:
          DAT_200014dd = (undefined1)param_1[(uint)bVar1 * 3 + 2];
          break;
        case 8:
          DAT_200014f2 = (undefined1)param_1[(uint)bVar1 * 3 + 2];
          break;
        case 9:
          DAT_200014f3 = (undefined1)param_1[(uint)bVar1 * 3 + 2];
          break;
        case 10:
          DAT_200014e0 = (byte)param_1[(uint)bVar1 * 3 + 2];
          if (DAT_200014de <= DAT_200014e0) {
            if (DAT_200014e0 == 0) {
              DAT_200014de = 1;
              DAT_200014e0 = 0;
            }
            else if (DAT_200014e0 == 0x10) {
              DAT_200014e0 = 0xf;
              DAT_200014de = 0x10;
            }
            else {
              DAT_200014de = DAT_200014e0 + 1;
            }
          }
          break;
        case 0xb:
          DAT_200014e4 = CONCAT22(param_1[(uint)bVar1 * 3 + 3],param_1[(uint)bVar1 * 3 + 2]);
          break;
        case 0xc:
          DAT_200014e8 = CONCAT22(param_1[(uint)bVar1 * 3 + 3],param_1[(uint)bVar1 * 3 + 2]);
          break;
        case 0xd:
          DAT_200014f4 = param_1[(uint)bVar1 * 3 + 2];
          break;
        default:
          *param_4 = 0;
          return 1;
        }
      }
    }
    else if (*param_1 == 0x72) {
      for (bVar1 = 0; iVar2 = __aeabi_idiv(param_2 - 2,6), (int)(uint)bVar1 < iVar2;
          bVar1 = bVar1 + 1) {
        if ((ushort)param_1[(uint)bVar1 * 3 + 1] < 0x10) {
          (&g_work_config)[(ushort)param_1[(uint)bVar1 * 3 + 1]] =
               (char)param_1[(uint)bVar1 * 3 + 2];
        }
      }
    }
    else if (*param_1 == 0x74) {
      for (bVar1 = 0; iVar2 = __aeabi_idiv(param_2 - 2,6), (int)(uint)bVar1 < iVar2;
          bVar1 = bVar1 + 1) {
        if ((ushort)param_1[(uint)bVar1 * 3 + 1] < 0x10) {
          (&DAT_200014ac)[(ushort)param_1[(uint)bVar1 * 3 + 1]] = (char)param_1[(uint)bVar1 * 3 + 2]
          ;
        }
      }
    }
    else if (*param_1 == 0x76) {
      for (bVar1 = 0; iVar2 = __aeabi_idiv(param_2 - 2,6), (int)(uint)bVar1 < iVar2;
          bVar1 = bVar1 + 1) {
        if ((ushort)param_1[(uint)bVar1 * 3 + 1] < 0x10) {
          (&DAT_200014bc)[(ushort)param_1[(uint)bVar1 * 3 + 1]] = (char)param_1[(uint)bVar1 * 3 + 2]
          ;
        }
      }
    }
    else if (*param_1 == 0x78) {
      for (bVar1 = 0; iVar2 = __aeabi_idiv(param_2 - 2,6), (int)(uint)bVar1 < iVar2;
          bVar1 = bVar1 + 1) {
        if ((ushort)param_1[(uint)bVar1 * 3 + 1] < 0x10) {
          (&DAT_200014cc)[(ushort)param_1[(uint)bVar1 * 3 + 1]] = (char)param_1[(uint)bVar1 * 3 + 2]
          ;
        }
      }
    }
    config_save_to_flash(&g_work_config,0x5c);
    *param_4 = 0;
    local_c = 0;
  }
  return local_c;
}


// ===== cmd_dispatch @ 08004240 =====

/* Name: high confidence. Looks up cmd word in g_cmd_table (12-byte rows, 0xFFFF end), calls
   handler, sends ACK */

void cmd_dispatch(ushort *param_1,uint param_2)

{
  undefined2 local_24 [2];
  uint local_20;
  undefined2 local_1c;
  uint local_18;
  ushort *local_14;
  
  local_20 = local_20 & 0xffff0000;
  while ((*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) != 0xffff &&
         ((uint)*param_1 != *(uint *)(&g_cmd_table + (local_20 & 0xffff) * 0xc)))) {
    local_20 = CONCAT22(local_20._2_2_,(short)local_20 + 1);
  }
  if (*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) != 0xffff) {
    local_18 = param_2;
    local_14 = param_1;
    if ((((*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) == 0x65) ||
         (*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) == 0x61)) ||
        (*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) == 0x60)) ||
       ((*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) == 100 ||
        (*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) == 0x11)))) {
      if (*(int *)(&g_cmd_table + (local_20 & 0xffff) * 0xc) == 0x11) {
        local_1c = (**(code **)(&DAT_20000154 + (local_20 & 0xffff) * 0xc))
                             (param_1,param_2 & 0xffff,&DAT_200010e4,local_24);
        DAT_20000dd8 = build_ack_frame_bytes(&DAT_200010e4,local_24[0],*local_14,local_1c);
      }
      else {
        (**(code **)(&DAT_20000158 + (local_20 & 0xffff) * 0xc))(param_1,param_2);
      }
    }
    else {
      local_1c = (**(code **)(&DAT_20000154 + (local_20 & 0xffff) * 0xc))
                           (param_1,param_2 & 0xffff,&DAT_200010e4,local_24);
      DAT_20000dd8 = build_ack_frame(&DAT_200010e4,local_24[0],*local_14,local_1c);
    }
    (*DAT_20001268)(&DAT_200007e0,DAT_20000dd8);
    delay_ms(100);
  }
  return;
}


// ===== config_init @ 080043f4 =====

void config_init(void)

{
  load_default_thresholds();
  serial_number_init();
  set_uart_send_fn(uart_send + 1);
  return;
}


// ===== uart_rx_poll @ 0800440c =====

void uart_rx_poll(void)

{
  int iVar1;
  
  iVar1 = uart_rx_block_get();
  if (iVar1 == 0) {
    uart_rx_take_frame();
    if (DAT_20001264 != 0) {
      cmd_parse(&g_rx_work_buf,DAT_20001264 & 0xffff);
      DAT_20001264 = 0;
    }
  }
  else {
    uart_rx_block_clear();
    uart_wake_enter_config();
  }
  return;
}


// ===== cmd_parse @ 08004454 =====

void cmd_parse(int param_1,uint param_2)

{
  uint uVar1;
  uint local_14;
  
  if ((param_1 != 0) && ((short)param_2 != 0)) {
    local_14 = 0;
    uVar1 = param_2;
    while (local_14 < (param_2 & 0xffff)) {
      switch(DAT_200008d6) {
      case 0:
        if (*(char *)(param_1 + local_14) == DAT_200000ce) {
          DAT_200008d8 = 0;
          uVar1 = 1;
          DAT_200008d6 = 1;
        }
        break;
      case 1:
        if (*(char *)(param_1 + local_14) == DAT_200000cf) {
          uVar1 = 2;
          DAT_200008d6 = 2;
        }
        else {
          uVar1 = 0;
          DAT_200008d6 = 0;
        }
        break;
      case 2:
        if (*(char *)(param_1 + local_14) == DAT_200000d0) {
          uVar1 = 3;
          DAT_200008d6 = 3;
        }
        else {
          uVar1 = 0;
          DAT_200008d6 = 0;
        }
        break;
      case 3:
        if (*(char *)(param_1 + local_14) == DAT_200000d1) {
          uVar1 = 4;
          DAT_200008d6 = 4;
        }
        else {
          uVar1 = 0;
          DAT_200008d6 = 0;
        }
        break;
      case 4:
        DAT_200008da = (ushort)*(byte *)(param_1 + local_14);
        uVar1 = 5;
        DAT_200008d6 = 5;
        break;
      case 5:
        DAT_200008da = DAT_200008da + (ushort)*(byte *)(param_1 + local_14) * 0x100;
        if (DAT_200008da < 0x77) {
          uVar1 = 6;
          DAT_200008d6 = 6;
        }
        else {
          uVar1 = 0;
          DAT_200008d6 = 0;
        }
        break;
      case 6:
        uVar1 = (uint)DAT_200008d8;
        DAT_200008d8 = DAT_200008d8 + 1;
        (&DAT_20000860)[uVar1] = *(undefined1 *)(param_1 + local_14);
        uVar1 = 0x7a;
        if (DAT_200008d8 == DAT_200008da) {
          uVar1 = 7;
          DAT_200008d6 = 7;
        }
        break;
      case 7:
        if (*(char *)(param_1 + local_14) == DAT_200000d2) {
          uVar1 = 8;
          DAT_200008d6 = 8;
        }
        else {
          uVar1 = 0;
          DAT_200008d6 = 0;
        }
        break;
      case 8:
        if (*(char *)(param_1 + local_14) == DAT_200000d3) {
          uVar1 = 9;
          DAT_200008d6 = 9;
        }
        else {
          uVar1 = 0;
          DAT_200008d6 = 0;
        }
        break;
      case 9:
        if (*(char *)(param_1 + local_14) == DAT_200000d4) {
          uVar1 = 10;
          DAT_200008d6 = 10;
        }
        else {
          uVar1 = 0;
          DAT_200008d6 = 0;
        }
        break;
      case 10:
        if (*(char *)(param_1 + local_14) == DAT_200000d5) {
          cmd_dispatch(&DAT_20000860,DAT_200008da,uVar1);
        }
        uVar1 = 0;
        DAT_200008d6 = 0;
        break;
      default:
        uVar1 = 0;
        DAT_200008d6 = 0;
      }
      local_14 = (uint)(ushort)((short)local_14 + 1);
    }
  }
  return;
}


// ===== cmd_0071_73_75_77_79_read_param_group @ 0800468c =====

/* WARNING (jumptable): Heritage AFTER dead removal. Revisit: 0xffffff84 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined2
cmd_0071_73_75_77_79_read_param_group
          (short *param_1,ushort param_2,undefined *param_3,ushort *param_4)

{
  byte bVar1;
  uint uVar2;
  ushort auStack_d0 [40];
  undefined4 local_80;
  uint local_7c;
  byte abStack_78 [16];
  byte abStack_68 [16];
  byte abStack_58 [16];
  byte abStack_48 [16];
  byte bStack_38;
  byte bStack_37;
  byte bStack_36;
  byte bStack_35;
  byte bStack_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  byte bStack_24;
  byte bStack_23;
  byte bStack_22;
  byte bStack_21;
  ushort uStack_20;
  ushort *local_1c;
  undefined *local_18;
  ushort local_14;
  short *local_10;
  undefined2 local_c;
  
  local_1c = param_4;
  local_18 = param_3;
  local_14 = param_2;
  local_10 = param_1;
  __aeabi_memclr(abStack_78,0x5c);
  local_7c = local_7c & 0xffffff00;
  local_80 = 0;
  __aeabi_memclr((undefined *)auStack_d0,0x50);
  config_load_from_flash(abStack_78,0x17);
  if ((DAT_200010e0 == 0) || (local_14 < 4)) {
    *local_1c = 0;
    local_c = 1;
  }
  else {
    config_timeout_restart();
    if (*local_10 == 0x71) {
      for (bVar1 = 0; (int)(uint)bVar1 < (int)(local_14 - 2) / 2; bVar1 = bVar1 + 1) {
        switch(local_10[bVar1 + 1]) {
        case 0:
          local_80 = (uint)(byte)g_cfg;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)(byte)g_cfg;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 1:
          local_80 = (uint)bStack_35;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_35;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 2:
          local_80 = local_28;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)local_28;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 3:
          local_80 = (uint)bStack_24;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_24;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 4:
          local_80 = (uint)bStack_23;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_23;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 5:
          local_80 = (uint)bStack_36;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_36;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 6:
          local_80 = (uint)bStack_38;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_38;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 7:
          local_80 = (uint)bStack_37;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_37;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 8:
          local_80 = (uint)bStack_22;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_22;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 9:
          local_80 = (uint)bStack_21;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_21;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 10:
          local_80 = (uint)bStack_34;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)bStack_34;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 0xb:
          local_80 = local_30;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)local_30;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 0xc:
          local_80 = local_2c;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)local_2c;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        case 0xd:
          local_80 = (uint)uStack_20;
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = uStack_20;
          auStack_d0[uVar2 + 1] = local_80._2_2_;
          local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
          break;
        default:
          *local_1c = 0;
          return 1;
        }
      }
    }
    else if (*local_10 == 0x73) {
      for (bVar1 = 0; (int)(uint)bVar1 < (int)(local_14 - 2) / 2; bVar1 = bVar1 + 1) {
        if ((ushort)local_10[bVar1 + 1] < 0x10) {
          local_80 = (uint)abStack_78[(ushort)local_10[bVar1 + 1]];
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)abStack_78[(ushort)local_10[bVar1 + 1]];
          auStack_d0[uVar2 + 1] = local_80._2_2_;
        }
        local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
      }
    }
    else if (*local_10 == 0x75) {
      for (bVar1 = 0; (int)(uint)bVar1 < (int)(local_14 - 2) / 2; bVar1 = bVar1 + 1) {
        if ((ushort)local_10[bVar1 + 1] < 0x10) {
          local_80 = (uint)abStack_68[(ushort)local_10[bVar1 + 1]];
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)abStack_68[(ushort)local_10[bVar1 + 1]];
          auStack_d0[uVar2 + 1] = local_80._2_2_;
        }
        local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
      }
    }
    else if (*local_10 == 0x77) {
      for (bVar1 = 0; (int)(uint)bVar1 < (int)(local_14 - 2) / 2; bVar1 = bVar1 + 1) {
        if ((ushort)local_10[bVar1 + 1] < 0x10) {
          local_80 = (uint)abStack_58[(ushort)local_10[bVar1 + 1]];
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)abStack_58[(ushort)local_10[bVar1 + 1]];
          auStack_d0[uVar2 + 1] = local_80._2_2_;
        }
        local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
      }
    }
    else if (*local_10 == 0x79) {
      for (bVar1 = 0; (int)(uint)bVar1 < (int)(local_14 - 2) / 2; bVar1 = bVar1 + 1) {
        if ((ushort)local_10[bVar1 + 1] < 0x10) {
          local_80 = (uint)abStack_48[(ushort)local_10[bVar1 + 1]];
          uVar2 = local_7c & 0xff;
          auStack_d0[uVar2] = (ushort)abStack_48[(ushort)local_10[bVar1 + 1]];
          auStack_d0[uVar2 + 1] = local_80._2_2_;
        }
        local_7c = CONCAT31(local_7c._1_3_,(char)local_7c + '\x02');
      }
    }
    memcpy(local_18,(undefined *)auStack_d0,(local_7c & 0xff) << 1);
    *local_1c = (ushort)(byte)local_7c;
    local_c = 0;
  }
  return local_c;
}


// ===== cmd_0002_radar_reg_bulk_read @ 08004b78 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined2
cmd_0002_radar_reg_bulk_read(int param_1,ushort param_2,undefined4 param_3,ushort *param_4)

{
  ushort uVar1;
  uint local_34;
  short local_30;
  undefined4 *local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  ushort *local_1c;
  undefined4 local_18;
  ushort local_14;
  int local_10;
  undefined2 local_c;
  
  local_20 = local_20 & 0xffff0000;
  local_24 = local_24 & 0xffff0000;
  local_28 = local_28 & 0xffff0000;
  local_2c = (undefined4 *)0x0;
  local_30 = 0x40;
  if ((param_1 == 0) || (param_2 == 0)) {
    local_c = 0;
  }
  else {
    local_1c = param_4;
    local_18 = param_3;
    local_14 = param_2;
    local_10 = param_1;
    config_timeout_restart();
    if (DAT_200010e0 == 0) {
      *local_1c = (ushort)local_24;
      local_20._0_2_ = 1;
    }
    else {
      local_30 = *(short *)(local_10 + 2) << 1;
      uVar1 = (ushort)((local_14 - 4) - ((int)(local_14 - 4) >> 0x1f) >> 1);
      local_24 = CONCAT22(local_24._2_2_,uVar1);
      if (uVar1 < 0x1f5) {
        local_2c = &local_18;
        local_28 = local_28 & 0xffff0000;
        while ((local_28 & 0xffff) < (local_24 & 0xffff)) {
          local_34 = local_34 & 0xffff0000;
          radar_reg_read_via_fn
                    ((undefined1)local_30,*(undefined1 *)((local_28 & 0xffff) * 2 + local_10 + 4),
                     &local_34);
          *(short *)((int)local_2c + (local_28 & 0xffff) * 2) = (short)local_34;
          local_28 = CONCAT22(local_28._2_2_,(short)local_28 + 1);
        }
        *local_1c = (ushort)local_24;
        local_20._0_2_ = 0;
      }
      else {
        *local_1c = uVar1;
        local_20._0_2_ = 1;
      }
    }
    local_c = (undefined2)local_20;
  }
  return local_c;
}


// ===== cmd_0011_read_serial @ 08004c88 =====

undefined2
cmd_0011_read_serial(int param_1,undefined2 param_2,undefined *param_3,undefined2 *param_4)

{
  undefined *p2;
  uint local_40;
  undefined auStack_3c [32];
  undefined2 *local_1c;
  undefined *local_18;
  undefined2 local_14;
  int local_10;
  undefined2 local_c;
  
  local_40 = 0;
  if (param_1 == 0) {
    *param_4 = 0;
    local_c = 1;
  }
  else {
    local_1c = param_4;
    local_18 = param_3;
    local_14 = param_2;
    local_10 = param_1;
    config_timeout_restart();
    if (DAT_200010e0 == 0) {
      *local_1c = 0;
      local_c = 1;
    }
    else {
      p2 = (undefined *)serial_number_get();
      memcpy((undefined *)&local_40,p2,0x24);
      memcpy(local_18,auStack_3c,local_40);
      *local_1c = (short)local_40;
      local_c = 0;
    }
  }
  return local_c;
}


// ===== cmd_0000_read_fw_version @ 08004d08 =====

undefined4
cmd_0000_read_fw_version
          (undefined4 param_1,undefined2 param_2,undefined2 *param_3,undefined2 *param_4)

{
  undefined4 local_24;
  undefined4 local_20;
  undefined2 local_1c;
  undefined2 uStack_1a;
  undefined2 *local_18;
  undefined2 *local_14;
  undefined2 local_10;
  undefined4 local_c;
  
  local_18 = param_4;
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  config_timeout_restart();
  _local_1c = CONCAT22(uStack_1a,1);
  local_20 = 0x10001;
  local_24 = 0x8000;
  if (DAT_20001620 == 0) {
    local_14[2] = 1;
    local_14[1] = 1;
    *local_14 = 1;
    *local_18 = 3;
  }
  else {
    memcpy((undefined *)local_14,(undefined *)&local_24,10);
    *local_18 = 5;
  }
  return 0;
}


// ===== cmd_0009_007A_auto_threshold_output_mode @ 08004d78 =====

undefined2
cmd_0009_007A_auto_threshold_output_mode
          (short *param_1,short param_2,undefined4 param_3,undefined2 *param_4)

{
  undefined2 local_c;
  
  if (DAT_200010e0 == 0) {
    *param_4 = 0;
    local_c = 1;
  }
  else {
    config_timeout_restart();
    if ((*param_1 == 0x7a) && (param_1[1] == 0)) {
      DAT_20000cd4 = (undefined1)param_1[2];
      *param_4 = 0;
      local_c = 0;
    }
    else if ((*param_1 == 9) && (param_2 == 8)) {
      DAT_20000cd4 = 3;
      DAT_200014f0 = (undefined1)param_1[1];
      DAT_200014f2 = (undefined1)param_1[2];
      DAT_200014f4 = param_1[3];
      *param_4 = 0;
      local_c = 0;
    }
    else {
      *param_4 = 0;
      local_c = 1;
    }
  }
  return local_c;
}


// ===== cmd_00FF_enable_config @ 08004e48 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4
cmd_00FF_enable_config(int param_1,ushort param_2,undefined2 *param_3,undefined2 *param_4)

{
  DAT_200010e0 = 1;
  config_timeout_stop();
  config_timeout_start();
  spi1_deinit();
  radar_spi_if_init(3);
  if (param_2 < 3) {
    DAT_20001620 = 0;
    *param_4 = 0;
  }
  else {
    DAT_20001620 = *(undefined2 *)(param_1 + 2);
    param_3[1] = 0x80;
    *param_3 = 3;
    *param_4 = 2;
  }
  return 0;
}


// ===== cmd_00FE_end_config @ 08004ec4 =====

undefined4 cmd_00FE_end_config(void)

{
  undefined4 uVar1;
  undefined2 *in_r3;
  
  uVar1 = DAT_40004404;
  *in_r3 = 0;
  DAT_200010e0 = 0;
  config_timeout_stop();
  if (DAT_20000cd4 == '\x03') {
    signal_state_reset();
  }
  else {
    apply_radar_mode_config((undefined1)g_cfg,1);
  }
  radar_stream_restart();
  return 0;
}


// ===== cmd_0012_write_eng_params @ 08004f24 =====

/* WARNING: Removing unreachable block (ram,0x08004ff2) */

undefined2
cmd_0012_write_eng_params(int param_1,uint param_2,undefined4 param_3,undefined2 *param_4)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  int iVar4;
  undefined2 local_1c;
  
  local_1c = 0;
  config_timeout_restart();
  if (DAT_200010e0 == 0) {
    local_1c = 1;
  }
  else {
    uVar3 = __aeabi_uidiv((param_2 & 0xffff) - 2,6);
    for (uVar1 = 0; uVar1 < (ushort)uVar3; uVar1 = uVar1 + 1) {
      iVar4 = param_1 + (uint)uVar1 * 6;
      sVar2 = *(short *)(iVar4 + 2);
      if (sVar2 == 0) {
        g_eng_params[0] = *(ushort *)(iVar4 + 4);
      }
      else if (sVar2 == 1) {
        g_eng_params[1] = *(ushort *)(iVar4 + 4);
      }
      else if (sVar2 == 2) {
        g_eng_params[2] = *(ushort *)(iVar4 + 4);
      }
      else {
        local_1c = 1;
      }
    }
    *param_4 = 0;
  }
  return local_1c;
}


// ===== cmd_0001_radar_reg_write_verify @ 08005028 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined2
cmd_0001_radar_reg_write_verify(int param_1,ushort param_2,undefined4 param_3,undefined2 *param_4)

{
  short sVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined1 local_30;
  uint local_28;
  undefined2 local_20;
  undefined2 local_c;
  
  local_20 = 0;
  local_28 = 0;
  if ((param_1 == 0) || (param_2 == 0)) {
    local_c = 0;
  }
  else {
    config_timeout_restart();
    if (DAT_200010e0 == 0) {
      local_20 = 1;
    }
    else {
      sVar1 = *(short *)(param_1 + 2) << 1;
      for (; local_28 < (param_2 - 4 >> 2 & 0xffff); local_28 = (uint)(ushort)((short)local_28 + 1))
      {
        iVar2 = param_1 + local_28 * 4;
        puVar3 = (undefined2 *)(iVar2 + 4);
        local_30 = (undefined1)sVar1;
        radar_reg_write_via_fn(local_30,*(undefined1 *)puVar3,*(undefined2 *)(iVar2 + 6));
        if (sVar1 == 0x40) {
          radar_reg_write_hook_stub(0x40,*puVar3,*(undefined2 *)(iVar2 + 6));
        }
        delay_ms(10);
        radar_reg_read_via_fn(local_30,*(undefined1 *)puVar3);
        if (*(short *)(iVar2 + 6) != 0) {
          local_20 = 1;
        }
      }
    }
    *param_4 = 0;
    local_c = local_20;
  }
  return local_c;
}


// ===== cmd_0010_write_serial @ 08005148 =====

undefined2
cmd_0010_write_serial(int param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4)

{
  undefined2 local_c;
  
  if (param_1 == 0) {
    *param_4 = 0;
    local_c = 1;
  }
  else {
    config_timeout_restart();
    if (DAT_200010e0 == 0) {
      *param_4 = 0;
      local_c = 1;
    }
    else if (*(ushort *)(param_1 + 2) < 0x21) {
      serial_number_set(*(ushort *)(param_1 + 2),param_1 + 4);
      flash_save_serial_number(&DAT_200016d0,(undefined2)DAT_200016cc);
      *param_4 = 0;
      local_c = 0;
    }
    else {
      *param_4 = 0;
      local_c = 1;
    }
  }
  return local_c;
}


// ===== serial_number_init @ 080051e4 =====

/* Name: high confidence. If flash 0x0800FB80 erased, write default "ICL_LP" serial; else load
   serial to RAM */

void serial_number_init(void)

{
  int iVar1;
  undefined4 local_10;
  undefined4 local_c;
  
  local_c = 0x504c;
  local_10 = 0x5f4c4349;
  iVar1 = serial_flash_read_word0();
  if (iVar1 == -1) {
    serial_number_set(8,&local_10);
    flash_save_serial_number(&DAT_200016d0,(undefined2)DAT_200016cc);
  }
  else {
    serial_flash_read(&DAT_200016cc,9);
  }
  return;
}


// ===== pwr_stop_mode_init @ 0800522c =====

/* Name: medium confidence. Sets cfg 0x200 and calls PWR_CR1 (0x40007000) config before low-power
   wait */

void pwr_stop_mode_init(void)

{
  DAT_20000d28 = 0x200;
  pwr_config_stop_mode();
  return;
}


// ===== flash_param_page_header @ 08005240 =====

/* Name: high confidence. Returns g_flash_param_page word (0x0800F800, length header) */

undefined4 flash_param_page_header(void)

{
  return g_flash_param_page;
}


// ===== flash_save_serial_number @ 08005254 =====

/* Name: high confidence. Erase page, write length to 0x0800FB80 and 8 words of serial to 0x0800FB84
    */

void flash_save_serial_number(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint local_14;
  undefined2 local_10;
  undefined4 local_c;
  
  local_10 = (undefined2)param_2;
  local_14 = param_2 & 0xffff;
  local_c = param_1;
  uVar1 = flash_erase_page();
  uVar2 = flash_program_words(&DAT_0800fb80,&local_14,1);
  flash_program_words(&DAT_0800fb84,local_c,8,8,uVar2,uVar1,param_2);
  return;
}


// ===== flash_save_param_page @ 0800529c =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: high confidence. Erase page 0x0800F800, write length header, then len/4 words to 0x0800F804
    */

void flash_save_param_page(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint local_14;
  ushort local_10;
  undefined4 local_c;
  
  local_10 = (ushort)param_2;
  local_14 = param_2 & 0xffff;
  local_c = param_1;
  uVar1 = flash_erase_page(&g_flash_param_page,7);
  uVar2 = flash_program_words(&g_flash_param_page,&local_14,1);
  flash_program_words(&DAT_0800f804,local_c,local_10 >> 2,&DAT_0800f804,uVar2,uVar1,param_2);
  return;
}


// ===== auto_threshold_step @ 080052ec =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: high confidence. Tracks per-gate max energy, after N*4 frames sets
   thresholds=20log10(max)+offset, saves */

void auto_threshold_step(void)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  float fVar4;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  
  if (0x17 < DAT_20000dda) {
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      iVar3 = __aeabi_fcmple(g_energy[bVar1],*(undefined4 *)(&DAT_2000095c + (uint)bVar1 * 4));
      if (iVar3 == 0) {
        *(float *)(&DAT_2000095c + (uint)bVar1 * 4) = g_energy[bVar1];
      }
      iVar3 = __aeabi_fcmple(*(undefined4 *)(&DAT_20000288 + (uint)bVar1 * 4),
                             *(undefined4 *)(&DAT_2000091c + (uint)bVar1 * 4));
      if (iVar3 == 0) {
        *(undefined4 *)(&DAT_2000091c + (uint)bVar1 * 4) =
             *(undefined4 *)(&DAT_20000288 + (uint)bVar1 * 4);
      }
      iVar3 = __aeabi_fcmple(*(undefined4 *)(&DAT_200013b0 + (uint)bVar1 * 4),
                             *(undefined4 *)(&DAT_200008dc + (uint)bVar1 * 4));
      if (iVar3 == 0) {
        *(undefined4 *)(&DAT_200008dc + (uint)bVar1 * 4) =
             *(undefined4 *)(&DAT_200013b0 + (uint)bVar1 * 4);
      }
    }
  }
  uVar2 = build_report_frame();
  uart_send(&g_uart_tx_buf,uVar2);
  if ((uint)DAT_200014f4 * 4 <= (uint)DAT_20000dda) {
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      iVar3 = __aeabi_fcmpgt(*(undefined4 *)(&DAT_2000095c + (uint)bVar1 * 4),0x3f800000);
      if (iVar3 == 0) {
        iVar3 = rand();
        __aeabi_idiv(iVar3,10);
        fVar4 = __aeabi_i2f(extraout_r1 + 100);
        *(float *)(&DAT_2000095c + (uint)bVar1 * 4) = fVar4;
      }
      fVar4 = __aeabi_fadd(*(float *)(&DAT_2000095c + (uint)bVar1 * 4),0.001);
      fVar4 = log10f(fVar4);
      fVar4 = __aeabi_fmul(fVar4,20.0);
      fVar4 = __aeabi_fadd(fVar4,0.5);
      iVar3 = __aeabi_f2iz(fVar4);
      (&g_work_config)[bVar1] = (char)iVar3 + DAT_200014f0;
      fVar4 = __aeabi_fadd(*(float *)(&DAT_2000095c + (uint)bVar1 * 4),0.001);
      fVar4 = log10f(fVar4);
      fVar4 = __aeabi_fmul(fVar4,20.0);
      fVar4 = __aeabi_fadd(fVar4,0.5);
      iVar3 = __aeabi_f2iz(fVar4);
      (&DAT_200014bc)[bVar1] = (char)iVar3 + DAT_200014f2;
      iVar3 = __aeabi_fcmpgt(*(undefined4 *)(&DAT_200008dc + (uint)bVar1 * 4),0x3f800000);
      if (iVar3 == 0) {
        iVar3 = rand();
        __aeabi_idiv(iVar3,10);
        fVar4 = __aeabi_i2f(extraout_r1_00 + 100);
        *(float *)(&DAT_200008dc + (uint)bVar1 * 4) = fVar4;
      }
      fVar4 = __aeabi_fadd(*(float *)(&DAT_200008dc + (uint)bVar1 * 4),0.001);
      fVar4 = log10f(fVar4);
      fVar4 = __aeabi_fmul(fVar4,20.0);
      fVar4 = __aeabi_fadd(fVar4,0.5);
      iVar3 = __aeabi_f2iz(fVar4);
      (&DAT_200014ac)[bVar1] = (char)iVar3 + DAT_200014f1;
      iVar3 = __aeabi_fcmpgt(*(undefined4 *)(&DAT_2000091c + (uint)bVar1 * 4),0x3f800000);
      if (iVar3 == 0) {
        iVar3 = rand();
        __aeabi_idiv(iVar3,10);
        fVar4 = __aeabi_i2f(extraout_r1_01 + 100);
        *(float *)(&DAT_2000091c + (uint)bVar1 * 4) = fVar4;
      }
      fVar4 = __aeabi_fadd(*(float *)(&DAT_2000091c + (uint)bVar1 * 4),0.001);
      fVar4 = log10f(fVar4);
      fVar4 = __aeabi_fmul(fVar4,20.0);
      fVar4 = __aeabi_fadd(fVar4,0.5);
      iVar3 = __aeabi_f2iz(fVar4);
      (&DAT_200014cc)[bVar1] = (char)iVar3 + DAT_200014f3;
    }
    __aeabi_memclr(&DAT_2000095c,0x40);
    __aeabi_memclr(&DAT_200008dc,0x40);
    __aeabi_memclr(&DAT_2000091c,0x40);
    config_save_to_flash(&g_work_config,0x5c);
    delay_ms(10);
    error_handler_reset();
  }
  return;
}


// ===== build_radar_reg_init_table @ 080055e0 =====

/* Name: medium confidence. Copies {reg,hi,lo} tables 0x0800EDE0/EF48/F0B0/F0D0 by mode into
   0x200006CC, count 0x2000164A */

void build_radar_reg_init_table(byte param_1)

{
  bool bVar1;
  uint local_20;
  uint local_1c;
  
  local_20 = 0;
  if (((param_1 & 0xf) == 1) || ((param_1 & 0xf) == 3)) {
    local_1c = 0;
    while( true ) {
      bVar1 = true;
      if (*(short *)(&DAT_0800ef48 + local_1c * 4) == 0xff) {
        bVar1 = *(short *)(&DAT_0800ef4a + local_1c * 4) != -1;
      }
      if (!bVar1) break;
      (&DAT_200006cc)[local_20 * 3] = (&DAT_0800ef48)[local_1c * 4];
      if (((ushort)local_1c < 0xb) || (2 < DAT_200014de)) {
        (&DAT_200006cd)[local_20 * 3] = (&DAT_0800ef4b)[local_1c * 4];
        (&DAT_200006ce)[local_20 * 3] = (char)*(undefined2 *)(&DAT_0800ef4a + local_1c * 4);
      }
      else if (*(short *)(&DAT_0800ef48 + local_1c * 4) == 0x77) {
        (&DAT_200006cd)[local_20 * 3] = 0x36;
        (&DAT_200006ce)[local_20 * 3] = 0xf;
      }
      else if (*(short *)(&DAT_0800ef48 + local_1c * 4) == 0x70) {
        (&DAT_200006cd)[local_20 * 3] = 0x1a;
        (&DAT_200006ce)[local_20 * 3] = 0xa0;
      }
      else if (*(short *)(&DAT_0800ef48 + local_1c * 4) == 0x6d) {
        (&DAT_200006cd)[local_20 * 3] = 0xe8;
        (&DAT_200006ce)[local_20 * 3] = 0xc0;
      }
      else if (*(short *)(&DAT_0800ef48 + local_1c * 4) == 0x2f) {
        (&DAT_200006cd)[local_20 * 3] = 0x43;
        (&DAT_200006ce)[local_20 * 3] = 0;
      }
      else {
        (&DAT_200006cd)[local_20 * 3] = (&DAT_0800ef4b)[local_1c * 4];
        (&DAT_200006ce)[local_20 * 3] = (char)*(undefined2 *)(&DAT_0800ef4a + local_1c * 4);
      }
      local_1c = (uint)(ushort)((ushort)local_1c + 1);
      local_20 = (uint)(byte)((char)local_20 + 1);
    }
    local_1c = 0;
    while( true ) {
      bVar1 = true;
      if (*(short *)(&DAT_0800f0d0 + local_1c * 4) == 0xff) {
        bVar1 = *(short *)(&DAT_0800f0d2 + local_1c * 4) != -1;
      }
      if (!bVar1) break;
      (&DAT_200006cc)[local_20 * 3] = (&DAT_0800f0d0)[local_1c * 4];
      (&DAT_200006cd)[local_20 * 3] = (&DAT_0800f0d3)[local_1c * 4];
      (&DAT_200006ce)[local_20 * 3] = (char)*(undefined2 *)(&DAT_0800f0d2 + local_1c * 4);
      local_1c = (uint)(ushort)((ushort)local_1c + 1);
      local_20 = (uint)(byte)((char)local_20 + 1);
    }
  }
  else {
    local_1c = 0;
    while( true ) {
      bVar1 = true;
      if (*(short *)(&DAT_0800ede0 + local_1c * 4) == 0xff) {
        bVar1 = *(short *)(&DAT_0800ede2 + local_1c * 4) != -1;
      }
      if (!bVar1) break;
      (&DAT_200006cc)[local_20 * 3] = (&DAT_0800ede0)[local_1c * 4];
      if (((ushort)local_1c < 0xb) || (2 < DAT_200014de)) {
        (&DAT_200006cd)[local_20 * 3] = (&DAT_0800ede3)[local_1c * 4];
        (&DAT_200006ce)[local_20 * 3] = (char)*(undefined2 *)(&DAT_0800ede2 + local_1c * 4);
      }
      else if (*(short *)(&DAT_0800ede0 + local_1c * 4) == 0x77) {
        (&DAT_200006cd)[local_20 * 3] = 0x36;
        (&DAT_200006ce)[local_20 * 3] = 0xf;
      }
      else if (*(short *)(&DAT_0800ede0 + local_1c * 4) == 0x70) {
        (&DAT_200006cd)[local_20 * 3] = 0x1a;
        (&DAT_200006ce)[local_20 * 3] = 0xa0;
      }
      else if (*(short *)(&DAT_0800ede0 + local_1c * 4) == 0x6d) {
        (&DAT_200006cd)[local_20 * 3] = 0xe8;
        (&DAT_200006ce)[local_20 * 3] = 0xc0;
      }
      else if (*(short *)(&DAT_0800ef48 + local_1c * 4) == 0x2f) {
        (&DAT_200006cd)[local_20 * 3] = 0x43;
        (&DAT_200006ce)[local_20 * 3] = 0;
      }
      else {
        (&DAT_200006cd)[local_20 * 3] = (&DAT_0800ede3)[local_1c * 4];
        (&DAT_200006ce)[local_20 * 3] = (char)*(undefined2 *)(&DAT_0800ede2 + local_1c * 4);
      }
      local_1c = (uint)(ushort)((ushort)local_1c + 1);
      local_20 = (uint)(byte)((char)local_20 + 1);
    }
    local_1c = 0;
    while( true ) {
      bVar1 = true;
      if (*(short *)(&DAT_0800f0b0 + local_1c * 4) == 0xff) {
        bVar1 = *(short *)(&DAT_0800f0b2 + local_1c * 4) != -1;
      }
      if (!bVar1) break;
      (&DAT_200006cc)[local_20 * 3] = (&DAT_0800f0b0)[local_1c * 4];
      (&DAT_200006cd)[local_20 * 3] = (&DAT_0800f0b3)[local_1c * 4];
      (&DAT_200006ce)[local_20 * 3] = (char)*(undefined2 *)(&DAT_0800f0b2 + local_1c * 4);
      local_1c = (uint)(ushort)((ushort)local_1c + 1);
      local_20 = (uint)(byte)((char)local_20 + 1);
    }
  }
  DAT_2000164a = (char)local_20;
  return;
}


// ===== IRQ9_Handler @ 08005ef0 =====

void IRQ9_Handler(void)

{
  return;
}


// ===== IRQ10_Handler @ 08005ef4 =====

void IRQ10_Handler(void)

{
  dma_irq_handler(DAT_20000d1c);
  return;
}


// ===== radar_frame_copy_payload @ 08005f54 =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* Name: medium confidence. Parser state 4: bulk memcpy of payload into 0x20000C0E, then state 5
   (tail) */

void radar_frame_copy_payload(int param_1,ushort param_2,ushort *param_3)

{
  ushort uVar1;
  
  if ((param_1 != 0) && (param_3 != (ushort *)0x0)) {
    if ((int)((uint)param_2 - (uint)*param_3) < (int)(uint)DAT_20000c7e) {
      uVar1 = param_2 - *param_3;
    }
    else {
      uVar1 = DAT_20000c7e;
    }
    memcpy(&DAT_20000c0e + DAT_20000c7c,(undefined *)(param_1 + (uint)*param_3),(uint)uVar1);
    DAT_20000c7c = DAT_20000c7c + uVar1;
    *param_3 = (uVar1 + *param_3) - 1;
    DAT_20000c7e = DAT_20000c7e - uVar1;
    if (DAT_20000c7e == 0) {
      DAT_20000c76 = 5;
      DAT_20000c7e = DAT_20000c82 - 8;
    }
  }
  return;
}


// ===== radar_frame_dispatch @ 08006014 =====

/* Name: medium confidence. called on complete radar frame; type 3 -> FUN_080039a8, else main();
   sends UART report */

void radar_frame_dispatch(int param_1,short param_2,undefined2 param_3)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_2 != 0)) {
    DAT_20001624 = 0;
    iVar1 = iap_precondition();
    if (iVar1 == 0) {
      iVar1 = select_report_type();
      if (iVar1 == 3) {
        auto_threshold_process_frame(param_1,param_3);
      }
      else {
        DAT_20001624 = process_radar_frame(param_1,param_3);
        if (DAT_20001624 != 0) {
          uart_send(&g_uart_tx_buf,DAT_20001624);
        }
      }
    }
  }
  return;
}


// ===== radar_frame_parse_bytes @ 08006094 =====

/* Name: high confidence. byte state machine over SPI DMA buffer: 0xAA header, nibble fields,
   payload, 0x55 tail */

char radar_frame_parse_bytes(int param_1,short param_2,short *param_3)

{
  char cVar1;
  uint uVar2;
  uint local_1c;
  short *local_18;
  uint local_14;
  int local_10;
  char local_c;
  
  local_14 = CONCAT22(local_14._2_2_,param_2);
  cVar1 = '\0';
  *param_3 = param_2;
  if ((param_1 == 0) || (param_2 == 0)) {
    local_c = '\0';
  }
  else {
    local_18 = param_3;
    local_10 = param_1;
    for (local_1c = local_1c & 0xffff0000;
        (local_1c & 0xffff) < (local_14 & 0xffff) && cVar1 == '\0';
        local_1c = CONCAT22(local_1c._2_2_,(short)local_1c + 1)) {
      switch(DAT_20000c76) {
      case 0:
        if (*(char *)(local_10 + (local_1c & 0xffff)) == -0x56) {
          DAT_20000c0e = *(undefined1 *)(local_10 + (local_1c & 0xffff));
          DAT_20000c7c = 1;
          DAT_20000c76 = 1;
        }
        break;
      case 1:
        radar_frame_parse_type(*(undefined1 *)(local_10 + (local_1c & 0xffff)));
        break;
      case 2:
        radar_frame_parse_index_mid(*(undefined1 *)(local_10 + (local_1c & 0xffff)));
        break;
      case 3:
        radar_frame_parse_index_low(*(undefined1 *)(local_10 + (local_1c & 0xffff)));
        break;
      case 4:
        radar_frame_copy_payload(local_10,local_14 & 0xffff,&local_1c);
        break;
      case 5:
        uVar2 = (uint)DAT_20000c7c;
        DAT_20000c7c = DAT_20000c7c + 1;
        (&DAT_20000c0e)[uVar2] = *(undefined1 *)(local_10 + (local_1c & 0xffff));
        DAT_20000c76 = 6;
        break;
      case 6:
        uVar2 = (uint)DAT_20000c7c;
        DAT_20000c7c = DAT_20000c7c + 1;
        (&DAT_20000c0e)[uVar2] = *(undefined1 *)(local_10 + (local_1c & 0xffff));
        DAT_20000c76 = 7;
        break;
      case 7:
        radar_frame_parse_pre_tail(*(undefined1 *)(local_10 + (local_1c & 0xffff)));
        break;
      case 8:
        cVar1 = radar_frame_check_tail(*(undefined1 *)(local_10 + (local_1c & 0xffff)));
        break;
      default:
        DAT_20000c76 = 0;
      }
    }
    *local_18 = *local_18 - (short)local_1c;
    local_c = cVar1;
  }
  return local_c;
}


// ===== radar_stream_init @ 08006210 =====

/* Name: medium confidence. main-loop init: clear parser, read radar data format, start SPI1 DMA
   receive (FUN_0800c4a8) */

void radar_stream_init(void)

{
  __aeabi_memclr(&DAT_20000c0e,0x72);
  DAT_20000c88 = 0;
  DAT_20000c86 = 0;
  DAT_20000c84 = 0;
  DAT_20000c82 = 0;
  DAT_20000c80 = 0;
  radar_read_stream_format();
  DAT_20000c7e = DAT_20000c82 + -8;
  spi1_slave_init_start_dma(DAT_20000c82 << 1);
  return;
}


// ===== radar_stream_restart @ 08006250 =====

/* Name: medium confidence. same body as radar_stream_init; called from cmd_00FE_end_config and
   FUN_0800a7ce */

void radar_stream_restart(void)

{
  __aeabi_memclr(&DAT_20000c0e,0x72);
  DAT_20000c88 = 0;
  DAT_20000c86 = 0;
  DAT_20000c84 = 0;
  DAT_20000c82 = 0;
  DAT_20000c80 = 0;
  radar_read_stream_format();
  DAT_20000c7e = DAT_20000c82 + -8;
  spi1_slave_init_start_dma(DAT_20000c82 << 1);
  return;
}


// ===== radar_spi_buffer_process @ 08006294 =====

/* Name: high confidence. called per ready DMA half (FUN_0800bbcc); runs parser, frame counter,
   dispatches frame */

void radar_spi_buffer_process(byte param_1,int param_2,ushort param_3)

{
  undefined2 local_28;
  ushort local_24 [2];
  char local_20;
  uint local_1c;
  int local_18;
  byte local_14;
  
  local_1c = CONCAT22(local_1c._2_2_,param_3);
  local_20 = '\0';
  local_28 = 0;
  local_24[0] = param_3;
  local_18 = param_2;
  local_14 = param_1;
  while (local_24[0] != 0) {
    local_20 = radar_frame_parse_bytes
                         ((local_18 + (local_1c & 0xffff)) - (uint)local_24[0],(uint)local_24[0],
                          local_24);
    (&DAT_200015c8)[local_14] = 0;
    if (local_20 != '\0') {
      switch((undefined1)DAT_20000c80) {
      case 0:
      case 3:
        radar_seq_update_counter((undefined1)DAT_20000c78);
        local_28 = DAT_20000c78;
        break;
      case 1:
        radar_seq_store_type1_counter(DAT_20000c7a);
        local_28 = DAT_20000c7a;
        break;
      case 2:
      }
      set_frame_done_flag(1);
      radar_frame_dispatch(&DAT_20000c0e,DAT_20000c82,local_28);
    }
  }
  return;
}


// ===== radar_frame_parse_type @ 08006370 =====

/* Name: high confidence. parser state 1: checks byte high nibble vs dataType (0x3x/0x4x/0x8x/0x2x),
   frame idx */

void radar_frame_parse_type(byte param_1)

{
  uint uVar1;
  bool bVar2;
  
  bVar2 = false;
  switch((undefined1)DAT_20000c80) {
  case 0:
    if (((param_1 & 0xf0) == 0x30) || ((param_1 & 0xf0) == 0xb0)) {
      DAT_20000c78 = (param_1 & 0xf) << 4;
      bVar2 = true;
    }
    break;
  case 1:
    if (((param_1 & 0xf0) == 0x40) || ((param_1 & 0xf0) == 0xc0)) {
      DAT_20000c7a = (param_1 & 0xf) << 4;
      bVar2 = true;
    }
    break;
  case 2:
    bVar2 = (param_1 & 0xf0) == 0x80;
    break;
  case 3:
    if (((param_1 & 0xf0) == 0x20) || ((param_1 & 0xf0) == 0xa0)) {
      DAT_20000c78 = (param_1 & 0xf) << 4;
      bVar2 = true;
    }
  }
  if (bVar2) {
    uVar1 = (uint)DAT_20000c7c;
    DAT_20000c7c = DAT_20000c7c + 1;
    (&DAT_20000c0e)[uVar1] = param_1;
    DAT_20000c76 = 2;
  }
  else {
    DAT_20000c76 = 0;
  }
  return;
}


// ===== radar_frame_parse_index_mid @ 08006480 =====

/* Name: medium confidence. parser state 2: adds nibble-encoded bits to frame/chirp index c78/c7a */

void radar_frame_parse_index_mid(byte param_1)

{
  uint uVar1;
  
  switch((undefined1)DAT_20000c80) {
  case 0:
  case 3:
    DAT_20000c78 = DAT_20000c78 + (param_1 & 8) * 0x20 + (ushort)(param_1 >> 4);
    break;
  case 1:
    DAT_20000c7a = DAT_20000c7a + (param_1 & 8) * 0x20 + (ushort)(param_1 >> 4);
    break;
  case 2:
  }
  uVar1 = (uint)DAT_20000c7c;
  DAT_20000c7c = DAT_20000c7c + 1;
  (&DAT_20000c0e)[uVar1] = param_1;
  DAT_20000c76 = 3;
  return;
}


// ===== radar_frame_parse_index_low @ 080064fc =====

/* Name: medium confidence. parser state 3: adds low byte to index c7a (dataType 1), then payload
   state */

void radar_frame_parse_index_low(byte param_1)

{
  uint uVar1;
  
  if (((char)DAT_20000c80 != '\0') && ((char)DAT_20000c80 == '\x01')) {
    DAT_20000c7a = DAT_20000c7a + (ushort)param_1;
  }
  uVar1 = (uint)DAT_20000c7c;
  DAT_20000c7c = DAT_20000c7c + 1;
  (&DAT_20000c0e)[uVar1] = param_1;
  DAT_20000c76 = 4;
  return;
}


// ===== radar_frame_parse_pre_tail @ 08006558 =====

/* Name: medium confidence. parser state 7: stores byte, moves to tail state 8 */

undefined8 radar_frame_parse_pre_tail(undefined4 param_1)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_20000c7c;
  DAT_20000c7c = DAT_20000c7c + 1;
  (&DAT_20000c0e)[uVar1] = (char)param_1;
  DAT_20000c76 = 8;
  return CONCAT44(param_1,1);
}


// ===== radar_frame_check_tail @ 08006580 =====

/* Name: high confidence. parser state 8: frame complete when byte == 0x55 */

bool radar_frame_check_tail(char param_1)

{
  uint uVar1;
  
  DAT_20000c76 = 0;
  if (param_1 == 'U') {
    uVar1 = (uint)DAT_20000c7c;
    DAT_20000c7c = DAT_20000c7c + 1;
    (&DAT_20000c0e)[uVar1] = 0x55;
  }
  return param_1 == 'U';
}


// ===== delay_ms @ 080065c4 =====

/* Name: high confidence. thin wrapper of hal_delay; called with 3000/10 in board init FUN_0800bad8
    */

void delay_ms(undefined4 param_1)

{
  hal_delay(param_1);
  return;
}


// ===== uart_wake_enter_config @ 080065d4 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: medium confidence. on UART-wake flag: sets config mode 0x200010E0, stops radar, sends
   0x01FF ACK {3,0x80} */

void uart_wake_enter_config(void)

{
  undefined4 local_10;
  undefined2 local_c;
  
  local_c = 1;
  local_10 = 0;
  config_mode_set();
  spi1_deinit();
  radar_spi_if_init();
  config_timeout_stop();
  config_timeout_start();
  local_10 = 0x800003;
  DAT_20001620 = 1;
  local_c = build_ack_frame(&local_10,2,0xff,0);
  (*DAT_20001268)(&DAT_200007e0,local_c);
  return;
}


// ===== iap_60_ready_query @ 08006640 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

bool iap_60_ready_query(undefined2 *param_1,undefined4 param_2)

{
  int iVar1;
  bool bVar2;
  undefined4 local_14;
  undefined4 local_10;
  undefined2 *local_c;
  
  local_14 = 0;
  local_10 = param_2;
  local_c = param_1;
  iVar1 = iap_precondition();
  bVar2 = iVar1 == 0;
  if (!bVar2) {
    local_14 = 2;
  }
  DAT_20000dd8 = iap_build_ack(*local_c,&local_14,4,bVar2);
  return bVar2;
}


// ===== iap_61_read_flag @ 0800668c =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

bool iap_61_read_flag(undefined2 *param_1,undefined4 param_2)

{
  int iVar1;
  bool bVar2;
  uint local_14;
  undefined4 local_10;
  undefined2 *local_c;
  
  local_14 = 0;
  local_10 = param_2;
  local_c = param_1;
  iVar1 = iap_precondition();
  bVar2 = iVar1 == 0;
  if (!bVar2) {
    local_14 = iap_flag_read(&g_flash_iap_page);
    local_14 = local_14 & 1;
  }
  DAT_20000dd8 = iap_build_ack(*local_c,&local_14,4,bVar2);
  return bVar2;
}


// ===== iap_65_read_chip_uid @ 080066ec =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

bool iap_65_read_chip_uid(undefined2 *param_1,undefined4 param_2)

{
  int iVar1;
  bool bVar2;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined2 *local_c;
  
  local_14 = 0;
  local_18 = 0;
  local_10 = param_2;
  local_c = param_1;
  config_timeout_stop();
  iVar1 = iap_precondition();
  bVar2 = iVar1 == 0;
  if (!bVar2) {
    local_18 = read_chip_uid();
    local_14 = local_18;
  }
  iap_build_ack(*local_c,&local_18,4,bVar2);
  return bVar2;
}


// ===== iap_64_erase_and_reboot @ 08006744 =====

undefined2 iap_64_erase_and_reboot(undefined2 *param_1)

{
  int iVar1;
  
  iVar1 = iap_precondition();
  if (iVar1 == 0) {
    DAT_20000dd8 = iap_build_ack(*param_1,0,0,1);
  }
  else {
    flash_erase_page(&g_flash_iap_page,1);
    flash_erase_page(&g_flash_param_page,7);
    system_reset();
  }
  return 1;
}


// ===== IRQ6_Handler @ 080067a8 =====

void IRQ6_Handler(void)

{
  exti_line_irq_handler(8);
  return;
}


// ===== low_power_stop_between_frames @ 080067b4 =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* Name: medium confidence. after frame: RXNEIE off, EXTI wake on PA3, deinit periph, STOP via WFI;
   reinit after */

void low_power_stop_between_frames(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  byte extraout_r1;
  
  uVar2 = __aeabi_uidiv(DAT_200014ec,DAT_200014e8);
  if (DAT_20001498 != '\0') {
    while( true ) {
      DAT_20001498 = '\0';
      *(uint *)(DAT_20000d8c + 0xc) = *(uint *)(DAT_20000d8c + 0xc) & 0xffffffdf;
      uVar1 = DAT_4002180c;
      DAT_4002180c = uVar1 | 8;
      uart_rx_pin_exti_wake_init();
      systick_irq_disable();
      *(uint *)(DAT_20000bf8 + 0x10) = *(uint *)(DAT_20000bf8 + 0x10) & 0xfffffffe;
      spi1_deinit();
      spi_deinit(&g_spi_ctx);
      SystemClock_Config();
      pwr_stop_mode_init();
      lptim1_start_single_shot();
      pwr_enter_stop_mode(0x4000,1);
      systick_irq_enable();
      system_clock_config();
      iVar3 = uart_rx_block_get();
      if ((((iVar3 != 0) || ((char)g_cfg != '\x02')) || (DAT_200014ec == DAT_200014e8)) ||
         ((iVar3 = cfg_mode_out_of_range
                             (CONCAT22(DAT_200000da,g_cfg),CONCAT22(DAT_200000de,DAT_200000dc),
                              DAT_200000e0), iVar3 != 0 ||
          (iVar3 = select_report_type(), iVar3 == 3)))) break;
      DAT_20001622 = DAT_20001622 + 1;
      __aeabi_uidiv((uint)DAT_20001622,uVar2 & 0xff);
      DAT_20001622 = extraout_r1;
      if (extraout_r1 == 0) break;
      uart2_init();
      if (DAT_20001624 != 0) {
        uart_send(&g_uart_tx_buf,DAT_20001624);
      }
    }
    gpio_pa12_reset();
    uart2_init();
    radar_spi_if_init(3);
    delay_us(0x640);
    hal_init_tick(0);
    radar_write_init_regs();
    DAT_20000c84 = DAT_200000dc;
    spi1_slave_init_start_dma((DAT_20000c82 & 0x7fff) << 1);
  }
  return;
}


// ===== build_ack_frame @ 08006aa0 =====

/* Name: high confidence. builds FD FC FB FA..04 03 02 01 frame at 0x200007E0: len, cmd|0x100,
   status, u16 payload */

short build_ack_frame(undefined *param_1,ushort param_2,undefined2 param_3,ushort param_4)

{
  ushort uVar1;
  int iVar2;
  uint local_1c;
  short local_14;
  
  local_1c = (uint)param_2;
  if (param_2 < 0x3b) {
    DAT_200007e0 = DAT_200000ce;
    DAT_200007e3 = DAT_200000d1;
    DAT_200007e2 = DAT_200000d0;
    DAT_200007e1 = DAT_200000cf;
    if (param_1 == (undefined *)0x0) {
      uRam200007e4 = 4;
      uRam200007e5 = 0;
    }
    else if (DAT_20001620 == 0) {
      iVar2 = local_1c * 2 + 2;
      uRam200007e4 = (undefined1)iVar2;
      uRam200007e5 = (undefined1)((uint)iVar2 >> 8);
    }
    else {
      iVar2 = local_1c * 2 + 4;
      uRam200007e4 = (undefined1)iVar2;
      uRam200007e5 = (undefined1)((uint)iVar2 >> 8);
    }
    bRam200007e7 = (byte)((ushort)param_3 >> 8) | 1;
    uRam200007e6 = (undefined1)param_3;
    uVar1 = 8;
    if ((DAT_20001620 != 0) || (param_1 == (undefined *)0x0)) {
      if (DAT_20001620 == 0) {
        param_4 = (ushort)(param_4 == 0);
      }
      uRam200007e8 = (undefined1)param_4;
      uRam200007e9 = (undefined1)(param_4 >> 8);
      uVar1 = 10;
    }
    if (param_1 != (undefined *)0x0) {
      memcpy(&DAT_200007e0 + uVar1,param_1,(uint)param_2 << 1);
      uVar1 = uVar1 + param_2 * 2;
    }
    (&DAT_200007e0)[uVar1] = DAT_200000d2;
    (&DAT_200007e3)[uVar1] = DAT_200000d5;
    (&DAT_200007e2)[uVar1] = DAT_200000d4;
    (&DAT_200007e1)[uVar1] = DAT_200000d3;
    local_14 = uVar1 + 4;
  }
  else {
    local_14 = 0;
  }
  return local_14;
}


// ===== build_ack_frame_bytes @ 08006c0c =====

/* Name: high confidence. ACK frame with status + u16 len + byte payload (used for cmd 0x11 read
   serial) */

short build_ack_frame_bytes(undefined *param_1,ushort param_2,undefined2 param_3,undefined2 param_4)

{
  ushort uVar1;
  uint local_1c;
  short local_14;
  
  local_1c = (uint)param_2;
  if ((uint)param_2 << 1 < 0x75) {
    DAT_200007e0 = DAT_200000ce;
    DAT_200007e3 = DAT_200000d1;
    DAT_200007e2 = DAT_200000d0;
    DAT_200007e1 = DAT_200000cf;
    uRam200007e4 = (undefined1)(local_1c + 6);
    uRam200007e5 = (undefined1)(local_1c + 6 >> 8);
    bRam200007e7 = (byte)((ushort)param_3 >> 8) | 1;
    uRam200007e6 = (undefined1)param_3;
    uRam200007e8 = (undefined1)param_4;
    uRam200007e9 = (undefined1)((ushort)param_4 >> 8);
    uVar1 = 10;
    if ((param_1 != (undefined *)0x0) && (param_2 != 0)) {
      uRam200007ea = (undefined1)param_2;
      uRam200007eb = (undefined1)(param_2 >> 8);
      memcpy((undefined *)0x200007ec,param_1,(uint)param_2);
      uVar1 = param_2 + 0xc;
    }
    (&DAT_200007e0)[uVar1] = DAT_200000d2;
    (&DAT_200007e3)[uVar1] = DAT_200000d5;
    (&DAT_200007e2)[uVar1] = DAT_200000d4;
    (&DAT_200007e1)[uVar1] = DAT_200000d3;
    local_14 = uVar1 + 4;
  }
  else {
    local_14 = 0;
  }
  return local_14;
}


// ===== build_report_frame @ 08006d20 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

short build_report_frame(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  undefined2 uVar5;
  uint uVar6;
  float fVar7;
  float p2;
  undefined4 local_24;
  byte bStack_1f;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  short local_14;
  
  cVar4 = select_report_type();
  __aeabi_memclr(&g_uart_tx_buf,0x80);
  if (((DAT_20000c8d & 0xf) == 0) || ((DAT_20000c8d & 0xf) == 1)) {
    out_pin_low();
  }
  else {
    out_pin_high();
  }
  local_24._1_1_ = (byte)((ushort)DAT_20000c90 >> 8);
  if (cVar4 == '\0') {
    g_uart_tx_buf = 0x6e;
    DAT_2000164c = DAT_20000c8d & 0xf;
    DAT_2000164e = local_24._1_1_;
    uRam2000164f = 0x62;
    local_14 = 5;
    DAT_2000164d = (char)DAT_20000c90;
  }
  else {
    g_uart_tx_buf = 0xf4;
    DAT_2000164e = 0xf1;
    DAT_2000164d = 0xf2;
    DAT_2000164c = 0xf3;
    if (cVar4 == '\x03') {
      uRam2000164f = 3;
      uRam20001650 = 0;
      cRam20001651 = '\x03';
      fVar7 = (float)__aeabi_ui2f(DAT_20000dda);
      p2 = __aeabi_i2f((uint)DAT_200014f4 << 2);
      fVar7 = __aeabi_fdiv(fVar7,p2);
      fVar7 = __aeabi_fmul(fVar7,100.0);
      local_24 = __aeabi_f2iz(fVar7);
      local_24 = local_24 & 0xffff;
      bRam20001652 = (byte)local_24;
      uRam20001653 = local_24._1_1_;
      uVar3 = 9;
    }
    else {
      if (cVar4 == '\x02') {
        local_24._0_1_ = 0x59;
      }
      else {
        local_24._0_1_ = 0x46;
      }
      uRam2000164f = (undefined1)local_24;
      uRam20001650 = 0;
      bRam20001652 = DAT_20000c8d;
      uVar2 = 8;
      if (cVar4 == '\x02') {
        uRam20001653 = (undefined1)g_cfg;
        uVar2 = 9;
      }
      cRam20001651 = cVar4;
      (&g_uart_tx_buf)[uVar2] = (char)DAT_20000c90;
      (&DAT_2000164c)[uVar2] = local_24._1_1_;
      uVar5 = DAT_20000c8e;
      (&g_uart_tx_buf)[(ushort)(uVar2 + 2)] = (char)DAT_20000c8e;
      local_24._1_1_ = (byte)((ushort)uVar5 >> 8);
      (&DAT_2000164c)[(ushort)(uVar2 + 2)] = local_24._1_1_;
      uVar3 = uVar2 + 4;
      if (cVar4 == '\x02') {
        (&g_uart_tx_buf)[uVar3] = DAT_200014de;
        (&g_uart_tx_buf)[(ushort)(uVar2 + 5)] = DAT_200014e0;
        uVar5 = float_to_u16_scaled(DAT_200014e4);
        (&g_uart_tx_buf)[(ushort)(uVar2 + 6)] = (char)uVar5;
        local_24._1_1_ = (byte)((ushort)uVar5 >> 8);
        (&DAT_2000164c)[(ushort)(uVar2 + 6)] = local_24._1_1_;
        uVar5 = float_to_u16_scaled(DAT_200014e8);
        (&g_uart_tx_buf)[(ushort)(uVar2 + 8)] = (char)uVar5;
        local_24._1_1_ = (byte)((ushort)uVar5 >> 8);
        (&DAT_2000164c)[(ushort)(uVar2 + 8)] = local_24._1_1_;
        uVar5 = float_to_u16_scaled(DAT_200014ec);
        (&g_uart_tx_buf)[(ushort)(uVar2 + 10)] = (char)uVar5;
        local_24._1_1_ = (byte)((ushort)uVar5 >> 8);
        (&DAT_2000164c)[(ushort)(uVar2 + 10)] = local_24._1_1_;
        (&g_uart_tx_buf)[(ushort)(uVar2 + 0xc)] = DAT_200014dc;
        (&DAT_2000164c)[(ushort)(uVar2 + 0xc)] = 0;
        uVar5 = DAT_20000c0a;
        (&g_uart_tx_buf)[(ushort)(uVar2 + 0xe)] = (char)DAT_20000c0a;
        local_24._1_1_ = (byte)((ushort)uVar5 >> 8);
        (&DAT_2000164c)[(ushort)(uVar2 + 0xe)] = local_24._1_1_;
        (&g_uart_tx_buf)[(ushort)(uVar2 + 0x10)] = DAT_200014dd;
        (&DAT_2000164c)[(ushort)(uVar2 + 0x10)] = 0;
        uVar5 = DAT_20000c0c;
        (&g_uart_tx_buf)[(ushort)(uVar2 + 0x12)] = (char)DAT_20000c0c;
        local_24._1_1_ = (byte)((ushort)uVar5 >> 8);
        (&DAT_2000164c)[(ushort)(uVar2 + 0x12)] = local_24._1_1_;
        bVar1 = DAT_20000c09;
        (&g_uart_tx_buf)[(ushort)(uVar2 + 0x14)] = DAT_20001623;
        (&DAT_2000164c)[(ushort)(uVar2 + 0x14)] = bVar1;
        uVar3 = uVar2 + 0x16;
      }
      for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
        fVar7 = __aeabi_fmul(*(float *)(&DAT_20000c94 + (uint)bVar1 * 4),100.0);
        uVar6 = __aeabi_f2uiz(fVar7);
        (&g_uart_tx_buf)[uVar3] = (char)uVar6;
        uStack_1d = (undefined1)(uVar6 >> 0x18);
        (&DAT_2000164e)[uVar3] = uStack_1d;
        uStack_1e = (undefined1)(uVar6 >> 0x10);
        (&DAT_2000164d)[uVar3] = uStack_1e;
        bStack_1f = (byte)(uVar6 >> 8);
        (&DAT_2000164c)[uVar3] = bStack_1f;
        uVar3 = uVar3 + 4;
      }
    }
    (&g_uart_tx_buf)[uVar3] = 0xf8;
    (&DAT_2000164e)[uVar3] = 0xf5;
    (&DAT_2000164d)[uVar3] = 0xf6;
    (&DAT_2000164c)[uVar3] = 0xf7;
    local_14 = uVar3 + 4;
  }
  return local_14;
}


// ===== copy_to_output_and_distance @ 080070e4 =====

void copy_to_output_and_distance(ushort *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  float fVar4;
  float local_2c [6];
  ushort local_14 [2];
  undefined4 local_10;
  ushort *local_c;
  
  local_10 = 0;
  local_14[0] = 0;
  local_2c[5] = 0.0;
  local_2c[4] = 0.0;
  local_2c[3] = 0.0;
  local_2c[2] = 0.0;
  local_2c[1] = 0.0;
  local_2c[0] = 0.0;
  g_output = 1;
  DAT_20000c8e = *param_1 * 0x46;
  if (((byte)g_cfg & 0xf) == 3) {
    if (DAT_200000e2 == '\x02') {
      for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
        *(float *)(&DAT_20000c94 + (uint)bVar1 * 4) = g_energy[bVar1];
      }
    }
    else {
      for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
        *(undefined4 *)(&DAT_20000c94 + (uint)bVar1 * 4) =
             *(undefined4 *)(&DAT_20000288 + (uint)bVar1 * 4);
      }
    }
  }
  else {
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      *(float *)(&DAT_20000c94 + (uint)bVar1 * 4) = g_energy[bVar1];
    }
  }
  local_c = param_1;
  iVar2 = cfg_mode_out_of_range
                    (CONCAT22(DAT_200000da,g_cfg),CONCAT22(DAT_200000de,DAT_200000dc),DAT_200000e0);
  if (iVar2 == 0) {
    if (((byte)g_cfg == '\x01') || ((byte)g_cfg == '\0')) {
      DAT_20000c90 = 0;
      local_14[0] = 0;
      __aeabi_memclr((undefined *)g_distance_history,0x14);
      g_distance_history_idx = 0;
    }
    else {
      if (((byte)g_cfg == '\x02') && (DAT_200000e2 == '\x01')) {
        local_14[0] = *local_c * 0x46;
        if (g_distance_history_idx < 10) {
          g_distance_history_idx = g_distance_history_idx + 1;
        }
        history_shift_push((undefined *)g_distance_history,(undefined *)local_14,10,2);
      }
      else if (local_c[1] == 1) {
        if (*local_c == DAT_200000e0) {
          if (*local_c == 0) {
            local_2c[5] = 35.0;
            iVar2 = __aeabi_f2iz(35.0);
            local_14[0] = (ushort)iVar2;
          }
          else {
            iVar2 = (uint)*local_c * 4;
            fVar4 = (float)parabolic_peak_interp
                                     ((uint)*local_c,*(undefined4 *)(&DAT_20000c94 + iVar2),
                                      *(undefined4 *)(&DAT_20000c94 + iVar2),
                                      *(undefined4 *)(&DAT_20000c98 + iVar2));
            local_2c[5] = __aeabi_fmul(fVar4,70.0);
            iVar2 = __aeabi_f2iz(local_2c[5]);
            local_14[0] = (ushort)iVar2;
          }
        }
        else if ((uint)*local_c == DAT_200000de - 1) {
          if (*local_c == 0) {
            local_2c[5] = 35.0;
            iVar2 = __aeabi_f2iz(35.0);
            local_14[0] = (ushort)iVar2;
          }
          else {
            uVar3 = (uint)*local_c;
            fVar4 = (float)parabolic_peak_interp
                                     (uVar3,*(undefined4 *)(&DAT_20000c94 + uVar3 * 4),
                                      *(undefined4 *)(&DAT_20000c90 + uVar3 * 2),
                                      *(undefined4 *)(&DAT_20000c94 + uVar3 * 4));
            local_2c[5] = __aeabi_fmul(fVar4,70.0);
            iVar2 = __aeabi_f2iz(local_2c[5]);
            local_14[0] = (ushort)iVar2;
          }
        }
        else {
          uVar3 = (uint)*local_c;
          fVar4 = (float)parabolic_peak_interp
                                   (uVar3,*(undefined4 *)(&DAT_20000c94 + uVar3 * 4),
                                    *(undefined4 *)(&DAT_20000c90 + uVar3 * 2),
                                    *(undefined4 *)(&DAT_20000c98 + uVar3 * 4));
          local_2c[5] = __aeabi_fmul(fVar4,70.0);
          iVar2 = __aeabi_f2iz(local_2c[5]);
          local_14[0] = (ushort)iVar2;
        }
        if (g_distance_history_idx < 10) {
          g_distance_history_idx = g_distance_history_idx + 1;
        }
        history_shift_push((undefined *)g_distance_history,(undefined *)local_14,10,2);
      }
      if (g_distance_history_idx == 0) {
        printf(&DAT_0800f179);
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      memcpy((undefined *)local_2c,(undefined *)g_distance_history,0x14);
      uVar3 = distance_average((undefined *)
                               ((int)local_2c + (10 - (uint)g_distance_history_idx) * 2),
                               (uint)g_distance_history_idx);
      DAT_20000c90 = (undefined2)uVar3;
    }
  }
  else if (((byte)g_cfg == '\x10') || ((byte)g_cfg == '\x13')) {
    DAT_20000c90 = 0;
    local_14[0] = 0;
    __aeabi_memclr((undefined *)g_distance_history,0x14);
    g_distance_history_idx = 0;
  }
  else if ((local_c[1] == 0) && (g_distance_history_idx == 0)) {
    DAT_20000c90 = 0;
    local_14[0] = 0;
    __aeabi_memclr((undefined *)g_distance_history,0x14);
    g_distance_history_idx = 0;
  }
  else {
    if (local_c[1] == 1) {
      local_14[0] = *local_c * 0x46;
    }
    else {
      local_14[0] = g_distance_history[9];
    }
    if (g_distance_history_idx < 10) {
      g_distance_history_idx = g_distance_history_idx + 1;
    }
    history_shift_push((undefined *)g_distance_history,(undefined *)local_14,10,2);
    memcpy((undefined *)local_2c,(undefined *)g_distance_history,0x14);
    uVar3 = distance_average((undefined *)((int)local_2c + (10 - (uint)g_distance_history_idx) * 2),
                             (uint)g_distance_history_idx);
    DAT_20000c90 = (undefined2)uVar3;
  }
  if (((byte)g_cfg == '\x02') || ((byte)g_cfg == '\x03')) {
    if (DAT_20000c09 == '\x01') {
      DAT_20000c8d = '\x03';
    }
    else {
      DAT_20000c8d = '\x02';
    }
  }
  else {
    DAT_20000c8d = (byte)g_cfg;
  }
  return;
}


// ===== cfg_mode_out_of_range @ 080074dc =====

/* Name: medium confidence. raw asm: returns (g_cfg byte0 >> 4) != 0; callers proceed only when 0 */

bool cfg_mode_out_of_range(byte param_1)

{
  return param_1 >> 4 != 0;
}


// ===== iap_flag_read @ 0800751e =====

undefined4 iap_flag_read(undefined4 *param_1)

{
  return *param_1;
}


// ===== uart_rx_pin_exti_wake_init @ 0800752c =====

/* Name: medium confidence. USART deinit, GPIOA pin3 as EXTI IT_RISING_FALLING pull-up, NVIC IRQ6
   enable */

void uart_rx_pin_exti_wake_init(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  uart2_deinit();
  uVar1 = DAT_40021034;
  DAT_40021034 = uVar1 | 1;
  uVar2 = DAT_40021034;
  local_18 = 0x10310000;
  local_14 = 1;
  local_10 = 2;
  local_1c = 8;
  gpio_init(0x50000000,&local_1c);
  hal_nvic_enable_irq();
  hal_nvic_set_priority(6,0,0);
  return;
}


// ===== compute_energy_and_autothr_avg @ 08007588 =====

/* Name: medium confidence. cmplx_mag of 3 bin sets; pushes energy to g_autothr_history, 16-frame
   mean at 0x20000288 */

void compute_energy_and_autothr_avg(void)

{
  byte bVar1;
  byte bVar2;
  float fVar3;
  int iVar4;
  
  __aeabi_memclr((undefined *)g_energy,0x40);
  __aeabi_memclr(&DAT_200013b0,0x40);
  arm_cmplx_mag_f32(&DAT_200013f0,(undefined *)g_energy,0x10);
  arm_cmplx_mag_f32(&DAT_20001330,&DAT_200013b0,0x10);
  __aeabi_memclr(&DAT_20000288,0x40);
  if (DAT_2000126d < 8) {
    DAT_2000126d = DAT_2000126d + 1;
    __aeabi_memclr(&g_autothr_history,0x400);
  }
  else {
    history_shift_push(&g_autothr_history,(undefined *)g_energy,0x10,0x40);
    if (DAT_200002c9 < 0x10) {
      DAT_200002c9 = DAT_200002c9 + 1;
    }
    for (bVar2 = 0; bVar2 < 0x10; bVar2 = bVar2 + 1) {
      for (bVar1 = 0; bVar1 < DAT_200002c9; bVar1 = bVar1 + 1) {
        iVar4 = (uint)bVar2 * 4;
        fVar3 = __aeabi_fdiv(*(float *)(&g_autothr_history + iVar4 + (0xf - (uint)bVar1) * 0x40),
                             16.0);
        fVar3 = __aeabi_fadd(*(float *)(&DAT_20000288 + iVar4),fVar3);
        *(float *)(&DAT_20000288 + iVar4) = fVar3;
      }
    }
  }
  __aeabi_memclr((undefined *)g_energy,0x40);
  arm_cmplx_mag_f32((undefined *)g_avg_bins,(undefined *)g_energy,0x10);
  return;
}


// ===== radar_read_stream_format @ 080076bc =====

/* Name: high confidence. reads radar reg 0x40 dataType (0 or 3), frame len n*4+8 (<0x69),
   "unsupport dataType" */

int radar_read_stream_format(char *param_1)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  char local_c;
  
  if (param_1 == (char *)0x0) {
    local_c = -1;
  }
  else {
    cVar1 = radar_get_data_type();
    *param_1 = cVar1;
    if (*param_1 == '\0') {
      sVar2 = radar_get_bin_count_type0();
      *(short *)(param_1 + 2) = sVar2 * 4 + 8;
    }
    else {
      if (*param_1 != '\x03') {
        printf("Error: unsupport dataType\r\n");
        local_c = -1;
        goto LAB_0800774a;
      }
      sVar2 = radar_get_bin_count_type3();
      *(short *)(param_1 + 2) = sVar2 * 4 + 8;
    }
    if (*(ushort *)(param_1 + 2) < 0x69) {
      uVar3 = radar_get_frame_hdr_mode();
      *(undefined2 *)(param_1 + 4) = uVar3;
      local_c = '\0';
    }
    else {
      printf("Error: dataLen is too long\r\n");
      local_c = -1;
    }
  }
LAB_0800774a:
  return (int)local_c;
}


// ===== select_report_type @ 0800775c =====

undefined1 select_report_type(void)

{
  return DAT_20000cd4;
}


// ===== uart_wake_exti_callback @ 08007f88 =====

/* Name: medium confidence. EXTI callback: if not set, sets wake flag (g_rx_err_flag) and reinits
   USART2 */

void uart_wake_exti_callback(void)

{
  int iVar1;
  
  iVar1 = uart_rx_block_get();
  if (iVar1 == 0) {
    uart_rx_block_set();
    uart2_init();
  }
  return;
}


// ===== read_chip_uid @ 080082e0 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 read_chip_uid(void)

{
  return _DAT_1fff0e00;
}


// ===== error_handler_reset @ 080084e8 =====

/* Name: medium confidence. wrapper calling system_reset_fault_path (SYSRESETREQ); used by
   FUN_080052ec */

void error_handler_reset(void)

{
  system_reset_fault_path();
  return;
}


// ===== hal_spi_error_callback @ 08009288 =====

/* Name: high confidence. prints "hspi->ErrorCode = %d"; called from SPI DMA error/complete
   callbacks */

void hal_spi_error_callback(int param_1)

{
  printf("hspi->ErrorCode = %d ",*(undefined4 *)(param_1 + 0x4c));
  return;
}


// ===== spi1_rx_cplt_callback @ 08009a40 =====

/* Name: high confidence. DMA IFCR(0x40020004) |= ch2 TC clear; sets ping-pong buf[1] ready flag
   0x200015C9 */

void spi1_rx_cplt_callback(void)

{
  uint uVar1;
  
  uVar1 = DAT_40020004;
  DAT_40020004 = uVar1 | 0x20;
  DAT_200015c9 = 1;
  return;
}


// ===== spi1_rx_half_cplt_callback @ 08009a58 =====

/* Name: high confidence. DMA IFCR |= ch2 HT clear; sets ping-pong buf[0] ready flag 0x200015C8 */

void spi1_rx_half_cplt_callback(void)

{
  uint uVar1;
  
  uVar1 = DAT_40020004;
  DAT_40020004 = uVar1 | 0x40;
  DAT_200015c8 = 1;
  return;
}


// ===== tim14_timeout_exit_config_mode @ 0800a7ce =====

/* Name: medium confidence. TIM update cb: stop TIM14 (3 s @10 kHz/30000), clear RX err,
   g_config_mode=0, restart radar rx */

void tim14_timeout_exit_config_mode(void)

{
  config_timeout_stop();
  uart_rx_block_clear();
  config_mode_clear();
  radar_stream_restart();
  return;
}


// ===== uart_rx_swap_buffer @ 0800a854 =====

uint uart_rx_swap_buffer(undefined4 *param_1)

{
  uint uVar1;
  
  uVar1 = g_rx_idx;
  *param_1 = g_rx_buf;
  g_rx_idx = 0;
  return uVar1;
}


// ===== uart_rx_store @ 0800a870 =====

void uart_rx_store(int *param_1)

{
  byte *pbVar1;
  int iVar2;
  
  iVar2 = DAT_40004400;
  if (iVar2 * 0x4000000 < 0) {
    pbVar1 = g_rx_buf + g_rx_idx;
    g_rx_idx = g_rx_idx + 1;
    *pbVar1 = (byte)*(undefined4 *)(*param_1 + 4);
  }
  return;
}


// ===== HardFault_Handler @ 0800ab38 =====

void HardFault_Handler(void)

{
  return;
}


// ===== radar_spi_if_init @ 0800ab3c =====

/* Name: high confidence. registers radar_reg_read/write as callbacks (0800BE4C) then inits SPI2
   0x40003800 (0800C514) */

void radar_spi_if_init(undefined1 param_1)

{
  code *local_14;
  code *local_10;
  undefined1 local_c;
  
  local_10 = radar_reg_read + 1;
  local_14 = radar_reg_write + 1;
  local_c = param_1;
  radar_set_reg_fns(&local_14);
  spi2_master_init();
  return;
}


// ===== radar_reg_read @ 0800ab64 =====

undefined4 radar_reg_read(undefined4 param_1,undefined4 param_2,undefined2 *param_3)

{
  int iVar1;
  byte local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined2 *local_1c;
  byte local_18;
  undefined3 uStack_17;
  undefined1 local_14;
  
  local_14 = (undefined1)param_1;
  _local_18 = CONCAT31(uStack_17,(byte)param_2);
  local_20 = (byte)param_2 | 0x80;
  local_1f = 0;
  local_1e = 0;
  local_1c = param_3;
  iVar1 = hal_spi_receive(&g_spi_ctx,&local_20,3,5000,param_1,param_2);
  if (iVar1 == 0) {
    *local_1c = CONCAT11(local_1f,local_1e);
    return 0;
  }
  printf("PY32_SPI_Read_Regs Error\r\n");
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== radar_reg_write @ 0800abc0 =====

undefined4 radar_reg_write(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined2 local_1c;
  undefined2 uStack_1a;
  undefined1 local_18;
  undefined3 uStack_17;
  undefined1 local_14;
  
  local_14 = (undefined1)param_1;
  local_20 = (undefined1)param_2;
  _local_18 = CONCAT31(uStack_17,local_20);
  _local_1c = CONCAT22(uStack_1a,(short)param_3);
  uVar1 = _local_1c;
  local_1c._1_1_ = (undefined1)((uint)param_3 >> 8);
  local_1f = local_1c._1_1_;
  local_1e = (undefined1)param_3;
  _local_1c = uVar1;
  iVar2 = hal_spi_transmit(&g_spi_ctx,&local_20,3,5000,param_1,param_2,param_3);
  if (iVar2 == 0) {
    return 0;
  }
  printf("PY32_SPI_Write_Regs Error\r\n");
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== iap_build_ack @ 0800ac20 =====

short iap_build_ack(undefined2 param_1,int param_2,ushort param_3,undefined2 param_4)

{
  uint local_30;
  undefined2 local_2c;
  undefined1 uStack_23;
  
  local_2c = 4;
  DAT_200007e0 = 0xfd;
  DAT_200007e1 = 0xfc;
  DAT_200007e2 = 0xfb;
  DAT_200007e3 = 0xfa;
  if (param_2 != 0) {
    local_2c = param_3 + 4;
  }
  uRam200007e4 = (undefined1)local_2c;
  uRam200007e5 = local_2c._1_1_;
  uRam200007e6 = (undefined1)param_1;
  bRam200007e7 = (byte)((ushort)param_1 >> 8) | 1;
  uRam200007e8 = (undefined1)param_4;
  uStack_23 = (undefined1)((ushort)param_4 >> 8);
  uRam200007e9 = uStack_23;
  if (param_2 != 0) {
    for (local_30 = 0; local_30 < param_3; local_30 = local_30 + 1) {
      *(undefined1 *)(local_30 + 0x200007ea) = *(undefined1 *)(param_2 + local_30);
    }
  }
  (&DAT_200007e0)[(ushort)(param_3 + 10)] = 4;
  (&DAT_200007e0)[(ushort)(param_3 + 0xb)] = 3;
  (&DAT_200007e0)[(ushort)(param_3 + 0xc)] = 2;
  (&DAT_200007e0)[(ushort)(param_3 + 0xd)] = 1;
  return param_3 + 0xe;
}


// ===== load_default_thresholds @ 0800ad44 =====

void load_default_thresholds(void)

{
  int iVar1;
  
  iVar1 = config_flash_header();
  if (iVar1 == -1) {
    memcpy(&g_work_config,g_default_trigger_thresholds + 0x30,0x10);
    memcpy(&DAT_200014ac,g_default_trigger_thresholds,0x10);
    memcpy(&DAT_200014bc,g_default_trigger_thresholds + 0x10,0x10);
    memcpy(&DAT_200014cc,g_default_trigger_thresholds + 0x20,0x10);
    DAT_200014dc = 0x28;
    DAT_200014dd = 6;
    DAT_200014de = 0xc;
    DAT_200014df = 4;
    DAT_200014e0 = 0;
    DAT_200014e4 = 5;
    DAT_200014e8 = 5;
    DAT_200014ec = 0x28;
    DAT_200014f0 = 2;
    DAT_200014f1 = 2;
    DAT_200014f2 = 1;
    DAT_200014f3 = 1;
    DAT_200014f4 = 0x78;
    config_save_to_flash(&g_work_config,0x5c);
  }
  else {
    config_load_from_flash(&g_work_config,0x17);
  }
  apply_radar_mode_config(DAT_20001480);
  set_report_type(0);
  return;
}


// ===== parabolic_peak_interp @ 0800ae20 =====

/* Name: high confidence. idx + (E[+1]-E[-1])/(2(2E0-E[-1]-E[+1])); result*70 cm in
   copy_to_output_and_distance */

void parabolic_peak_interp(undefined2 param_1,float param_2,float param_3,float param_4)

{
  float fVar1;
  float fVar2;
  
  fVar1 = __aeabi_fsub(param_4,param_3);
  fVar2 = __aeabi_fadd(param_2,param_2);
  fVar2 = __aeabi_fsub(fVar2,param_3);
  fVar2 = __aeabi_fsub(fVar2,param_4);
  fVar2 = __aeabi_fadd(fVar2,fVar2);
  fVar1 = __aeabi_fdiv(fVar1,fVar2);
  fVar2 = (float)__aeabi_ui2f(param_1);
  __aeabi_fadd(fVar2,fVar1);
  return;
}


// ===== radar_collect_chirp @ 0800ae90 =====

/* Name: medium confidence. per-mode chirp count (1 or 4) at 0x200000D6, sequence check, unpack I/Q
   via 0800D230; 1=frame done */

int radar_collect_chirp(undefined4 param_1,ushort param_2,byte param_3)

{
  undefined1 extraout_r1;
  undefined1 local_14;
  char local_c;
  
  param_3 = param_3 & 0xf;
  if (param_3 == 0) {
    DAT_200000d6 = 1;
  }
  else if (param_3 == 1) {
    DAT_200000d6 = 4;
  }
  else if (param_3 == 2) {
    DAT_200000d6 = 1;
  }
  else {
    DAT_200000d6 = 4;
  }
  if (param_2 == DAT_20000bf4) {
    __aeabi_uidiv(DAT_20000bf4 + 1,(uint)DAT_200000d6);
    local_14 = (undefined1)param_2;
    DAT_20000bf4 = extraout_r1;
    unpack_chirp_iq_be(param_1,local_14);
    if ((uint)param_2 == DAT_200000d6 - 1) {
      local_c = '\x01';
    }
    else {
      local_c = '\0';
    }
  }
  else {
    DAT_20000bf4 = 0;
    local_c = -1;
  }
  return (int)local_c;
}


// ===== iap_precondition @ 0800af64 =====

undefined4 iap_precondition(void)

{
  return DAT_200010e0;
}


// ===== lptim1_irq_handler @ 0800af70 =====

/* Name: medium confidence. no BL callers (vector); handles ARRM flag on handle 0x20000BF8 = LPTIM
   0x40007C00 */

void lptim1_irq_handler(void)

{
  lptim_irq_handler(&DAT_20000bf8);
  return;
}


// ===== coherent_average @ 0800af80 =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void coherent_average(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  float fVar5;
  float fVar6;
  byte extraout_r1;
  uint local_34;
  uint local_2c;
  undefined1 local_14;
  
  bVar2 = 0;
  iVar4 = cfg_mode_out_of_range
                    (CONCAT22(DAT_200000da,g_cfg),CONCAT22(DAT_200000de,DAT_200000dc),DAT_200000e0);
  if (iVar4 == 0) {
    if ((byte)g_cfg != DAT_200000e2) {
      DAT_20001649 = '\x01';
    }
  }
  else if ((byte)g_cfg == '\x13') {
    DAT_20000c08 = DAT_20000c08 + 1;
    __aeabi_uidiv((uint)DAT_20000c08,(uint)DAT_200014dd << 2);
    DAT_20000c08 = extraout_r1;
    if (extraout_r1 == 0) {
      DAT_200002c8 = 0;
      DAT_2000126c = 0;
      DAT_20001649 = '\x01';
    }
  }
  if ((((byte)g_cfg & 0xf) == 1) || (((byte)g_cfg & 0xf) == 3)) {
    bVar2 = 1;
  }
  bVar1 = bVar2;
  if (((byte)g_cfg == 0x13) || ((byte)g_cfg == 3)) {
    local_14 = 6;
  }
  else {
    local_14 = 3;
  }
  for (; local_2c = (uint)bVar1, local_2c < DAT_200000dc; bVar1 = bVar1 + 1) {
    mti_clutter_removal(&g_raw_chirps + local_2c * 0x40,local_14,DAT_20001649);
    if (DAT_20001649 == '\x01') {
      DAT_20001649 = '\0';
    }
    memcpy(&g_raw_chirps + local_2c * 0x40,&DAT_20000ddc,0x40);
  }
  __aeabi_memclr((undefined *)g_avg_bins,0x80);
  for (bVar1 = 0; bVar3 = bVar2, bVar1 < 0x10; bVar1 = bVar1 + 1) {
    for (; local_34 = (uint)bVar3, local_34 < DAT_200000dc; bVar3 = bVar3 + 1) {
      fVar5 = __aeabi_i2f((int)*(short *)(&g_raw_chirps + (uint)bVar1 * 4 + local_34 * 0x40));
      fVar6 = __aeabi_i2f((uint)DAT_200000dc - (uint)bVar2);
      fVar5 = __aeabi_fdiv(fVar5,fVar6);
      fVar5 = __aeabi_fadd(g_avg_bins[(uint)bVar1 * 2],fVar5);
      g_avg_bins[(uint)bVar1 * 2] = fVar5;
      fVar5 = __aeabi_i2f((int)*(short *)(&DAT_2000099e + local_34 * 0x40 + (uint)bVar1 * 4));
      fVar6 = __aeabi_i2f((uint)DAT_200000dc - (uint)bVar2);
      fVar5 = __aeabi_fdiv(fVar5,fVar6);
      fVar5 = __aeabi_fadd(g_avg_bins[(uint)bVar1 * 2 + 1],fVar5);
      g_avg_bins[(uint)bVar1 * 2 + 1] = fVar5;
    }
  }
  return;
}


// ===== distance_average @ 0800b1f0 =====

/* WARNING: Unknown calling convention */

uint distance_average(undefined *p1,uint p2)

{
  undefined2 uVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  byte local_24;
  uint local_18;
  ushort local_c;
  
  bVar2 = (byte)p2;
  uVar4 = 0;
  if (bVar2 < 5) {
    local_18 = 0;
    while (local_18 < (p2 & 0xff)) {
      uVar4 = uVar4 + *(short *)(p1 + local_18 * 2);
      local_18 = (uint)(byte)((char)local_18 + 1);
    }
    uVar5 = __aeabi_uidiv((uint)uVar4,p2 & 0xff);
    local_c = (ushort)uVar5;
  }
  else {
    for (bVar3 = 0; (int)(uint)bVar3 < (int)((p2 & 0xff) - 1); bVar3 = bVar3 + 1) {
      local_18 = 0;
      while ((int)local_18 < (int)(~(uint)bVar3 + (p2 & 0xff))) {
        if (*(ushort *)(p1 + local_18 * 2 + 2) < *(ushort *)(p1 + local_18 * 2)) {
          uVar1 = *(undefined2 *)(p1 + local_18 * 2);
          *(undefined2 *)(p1 + local_18 * 2) = *(undefined2 *)(p1 + local_18 * 2 + 2);
          *(undefined2 *)(p1 + local_18 * 2 + 2) = uVar1;
        }
        local_18 = (uint)(byte)((char)local_18 + 1);
      }
    }
    uVar4 = 0;
    if (bVar2 < 9) {
      local_24 = 1;
    }
    else {
      local_24 = 2;
    }
    if ((p2 & 1) == 0) {
      for (bVar3 = 0; bVar3 < (byte)(local_24 * '\x02' + 2); bVar3 = bVar3 + 1) {
        uVar4 = uVar4 + *(short *)(p1 + (((uint)(bVar2 >> 1) - (uint)local_24) + (uint)bVar3) * 2 +
                                        -2);
      }
      uVar5 = __aeabi_uidiv((uint)uVar4,(uint)local_24 * 2 + 2);
      local_c = (ushort)uVar5;
    }
    else {
      for (bVar2 = 0; bVar2 < (byte)(local_24 * '\x02' + 1); bVar2 = bVar2 + 1) {
        iVar6 = (p2 & 0xff) - 1;
        uVar4 = uVar4 + *(short *)(p1 + ((((uint)(iVar6 - (iVar6 >> 0x1f)) >> 1) - (uint)local_24) +
                                        (uint)bVar2) * 2);
      }
      uVar5 = __aeabi_uidiv((uint)uVar4,(uint)local_24 * 2 + 1);
      local_c = (ushort)uVar5;
    }
  }
  return (uint)local_c;
}


// ===== NMI_Handler @ 0800b3f0 =====

void NMI_Handler(void)

{
  return;
}


// ===== system_reset @ 0800b4bc =====

void system_reset(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== system_reset_fault_path @ 0800b4d0 =====

void system_reset_fault_path(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== detect_mode0_2_local_max @ 0800b4ec =====

void detect_mode0_2_local_max(ushort *param_1)

{
  byte bVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  float p1;
  double dVar5;
  
  param_1[1] = 0;
  *param_1 = 0;
  bVar1 = (byte)DAT_200000e0;
  do {
    if (DAT_200000de <= bVar1) {
LAB_0800b69e:
      if (((((byte)g_cfg & 0xf) == 2) && (DAT_20000c09 == '\x01')) && (param_1[1] == 1)) {
        DAT_20000c09 = '\0';
      }
      return;
    }
    p1 = g_energy[bVar1];
    if (bVar1 == DAT_200000e0) {
      dVar5 = __aeabi_f2d(p1);
      dVar5 = __aeabi_dadd(dVar5,0.001);
      fVar2 = __aeabi_d2f(dVar5);
      fVar2 = log10f(fVar2);
      fVar2 = __aeabi_fmul(fVar2,20.0);
      fVar3 = __aeabi_i2f((uint)g_active_thresholds[bVar1]);
      iVar4 = __aeabi_fcmplt(fVar2,fVar3);
      if ((iVar4 == 0) && (iVar4 = __aeabi_fcmplt(p1,g_energy[bVar1 + 1]), iVar4 == 0)) {
        param_1[1] = 1;
        *param_1 = (ushort)bVar1;
        goto LAB_0800b69e;
      }
    }
    else if ((uint)bVar1 == DAT_200000de - 1) {
      dVar5 = __aeabi_f2d(p1);
      dVar5 = __aeabi_dadd(dVar5,0.001);
      fVar2 = __aeabi_d2f(dVar5);
      fVar2 = log10f(fVar2);
      fVar2 = __aeabi_fmul(fVar2,20.0);
      fVar3 = __aeabi_i2f((uint)g_active_thresholds[bVar1]);
      iVar4 = __aeabi_fcmplt(fVar2,fVar3);
      if ((iVar4 == 0) && (iVar4 = __aeabi_fcmplt(p1,g_avg_bins[bVar1 + 0x1f]), iVar4 == 0)) {
        param_1[1] = 1;
        *param_1 = (ushort)bVar1;
        goto LAB_0800b69e;
      }
    }
    else {
      dVar5 = __aeabi_f2d(p1);
      dVar5 = __aeabi_dadd(dVar5,0.001);
      fVar2 = __aeabi_d2f(dVar5);
      fVar2 = log10f(fVar2);
      fVar2 = __aeabi_fmul(fVar2,20.0);
      fVar3 = __aeabi_i2f((uint)g_active_thresholds[bVar1]);
      iVar4 = __aeabi_fcmplt(fVar2,fVar3);
      if (((iVar4 == 0) && (iVar4 = __aeabi_fcmplt(p1,g_avg_bins[bVar1 + 0x1f]), iVar4 == 0)) &&
         (iVar4 = __aeabi_fcmplt(p1,g_energy[bVar1 + 1]), iVar4 == 0)) {
        param_1[1] = 1;
        *param_1 = (ushort)bVar1;
        goto LAB_0800b69e;
      }
    }
    bVar1 = bVar1 + 1;
  } while( true );
}


// ===== gpio_pa12_init_low @ 0800b6e8 =====

/* Name: medium confidence. IOPENR GPIOA, PA12 push-pull output, BRR -> low; boot-time radar control
   pin (purpose unknown) */

void gpio_pa12_init_low(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  uVar1 = DAT_40021034;
  DAT_40021034 = uVar1 | 1;
  uVar2 = DAT_40021034;
  local_1c = 0x1000;
  local_18 = 1;
  local_14 = 0;
  local_10 = 2;
  gpio_init(0x50000000,&local_1c);
  gpio_write_pin(0x50000000,0x1000,0);
  return;
}


// ===== flash_erase_page @ 0800b738 =====

/* Name: high confidence. 128 B aligned addr, flash unlock 08007E00, erase type 2 via 08007AC4,
   lock; IAP/serial store */

int flash_erase_page(uint param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_r3;
  undefined4 local_2c;
  uint local_28;
  uint local_24;
  undefined4 local_18;
  byte local_14;
  uint local_10;
  char local_c;
  
  local_14 = (byte)param_2;
  local_18 = 0;
  if ((param_1 & 0x7f) == 0) {
    local_10 = param_1;
    uVar1 = flash_unlock(0,param_2,param_2);
    local_2c = 2;
    local_28 = local_10;
    local_24 = (uint)local_14;
    iVar2 = flash_erase(&local_2c,&local_18,&local_18,extraout_r3,uVar1);
    if (iVar2 != 0) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    flash_lock();
    local_c = '\0';
  }
  else {
    local_c = -1;
  }
  return (int)local_c;
}


// ===== flash_program_words @ 0800b79c =====

/* Name: high confidence. addr+n*4 <= 0x08010000, 4-aligned, unlock, page program 08005A88, lock */

int flash_program_words(uint param_1,undefined4 param_2,ushort param_3)

{
  char local_c;
  
  if (param_1 + (uint)param_3 * 4 < 0x8010001) {
    if ((param_1 & 3) == 0) {
      flash_unlock();
      flash_program(param_1,param_2,param_3);
      flash_lock();
      local_c = '\0';
    }
    else {
      local_c = -1;
    }
  }
  else {
    local_c = -1;
  }
  return (int)local_c;
}


// ===== coherent_average_4chirp @ 0800b80c =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: medium confidence. chirp0 via k=3 filter; chirps 1-3 through k=3 and k=6 filters in
   parallel, averaged /3 */

void coherent_average_4chirp(void)

{
  byte bVar1;
  byte bVar2;
  float fVar3;
  int extraout_r1;
  bool local_18;
  
  __aeabi_uidiv((uint)DAT_20000dda,(uint)DAT_200014dd << 2);
  local_18 = extraout_r1 == 0;
  if (local_18) {
    DAT_200002c9 = 0;
    DAT_2000126d = 0;
  }
  for (bVar1 = 0; bVar1 < 4; bVar1 = bVar1 + 1) {
    if (bVar1 == 0) {
      mti_clutter_removal_chirp0(&g_raw_chirps,3,0);
      memcpy(&g_raw_chirps,&DAT_20000e5c,0x40);
    }
    else {
      mti_clutter_removal_k3(&g_raw_chirps + (uint)bVar1 * 0x40,3,0);
      mti_clutter_removal_k6(&g_raw_chirps + (uint)bVar1 * 0x40,6,local_18);
      if (local_18 == true) {
        local_18 = false;
      }
      memcpy(&DAT_20000a9c + (uint)bVar1 * 0x40,&DAT_20000e9c,0x40);
      memcpy(&g_raw_chirps + (uint)bVar1 * 0x40,&DAT_20000e1c,0x40);
    }
  }
  __aeabi_memclr((undefined *)g_avg_bins,0x80);
  __aeabi_memclr(&DAT_200013f0,0x80);
  __aeabi_memclr(&DAT_20001330,0x80);
  for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
    for (bVar2 = 1; bVar2 < 4; bVar2 = bVar2 + 1) {
      fVar3 = __aeabi_i2f((int)*(short *)(&g_raw_chirps + (uint)bVar1 * 4 + (uint)bVar2 * 0x40));
      fVar3 = __aeabi_fdiv(fVar3,3.0);
      fVar3 = __aeabi_fadd(*(float *)(&DAT_200013f0 + (uint)bVar1 * 8),fVar3);
      *(float *)(&DAT_200013f0 + (uint)bVar1 * 8) = fVar3;
      fVar3 = __aeabi_i2f((int)*(short *)(&DAT_2000099e + (uint)bVar2 * 0x40 + (uint)bVar1 * 4));
      fVar3 = __aeabi_fdiv(fVar3,3.0);
      fVar3 = __aeabi_fadd(*(float *)(&DAT_200013f4 + (uint)bVar1 * 8),fVar3);
      *(float *)(&DAT_200013f4 + (uint)bVar1 * 8) = fVar3;
      fVar3 = __aeabi_i2f((int)*(short *)(&DAT_20000a9c + (uint)bVar1 * 4 + (uint)bVar2 * 0x40));
      fVar3 = __aeabi_fdiv(fVar3,3.0);
      fVar3 = __aeabi_fadd(*(float *)(&DAT_20001330 + (uint)bVar1 * 8),fVar3);
      *(float *)(&DAT_20001330 + (uint)bVar1 * 8) = fVar3;
      fVar3 = __aeabi_i2f((int)*(short *)((uint)bVar2 * 0x40 + (uint)bVar1 * 4 + 0x20000a9e));
      fVar3 = __aeabi_fdiv(fVar3,3.0);
      fVar3 = __aeabi_fadd(*(float *)(&DAT_20001334 + (uint)bVar1 * 8),fVar3);
      *(float *)(&DAT_20001334 + (uint)bVar1 * 8) = fVar3;
    }
    fVar3 = __aeabi_i2f((int)*(short *)(&g_raw_chirps + (uint)bVar1 * 4));
    g_avg_bins[(uint)bVar1 * 2] = fVar3;
    fVar3 = __aeabi_i2f((int)*(short *)(&DAT_2000099e + (uint)bVar1 * 4));
    g_avg_bins[(uint)bVar1 * 2 + 1] = fVar3;
  }
  return;
}


// ===== PendSV_Handler @ 0800bad4 =====

void PendSV_Handler(void)

{
  return;
}


// ===== board_init @ 0800bad8 =====

/* Name: high confidence. HAL init, clocks, PWR clk, 3 s delay, GPIO PA12/PA2, UART, TIM14, radar
   SPI init; first in 0800DEAC */

void board_init(void)

{
  uint uVar1;
  
  hal_init();
  system_clock_config();
  lptim1_init();
  uVar1 = DAT_4002103c;
  DAT_4002103c = uVar1 | 0x10000000;
  uVar1 = DAT_4002103c;
  hal_init(uVar1 & 0x10000000);
  delay_ms(3000);
  gpio_pa12_init_low();
  out_pin_init();
  delay_ms(10);
  uart2_init();
  tim14_init();
  radar_spi_if_init(3);
  return;
}


// ===== signal_state_reset @ 0800bb38 =====

/* Name: medium confidence. cmd 0xFE: clears avg/background/history buffers, frame counter;
   re-applies mode, resends radar init */

void signal_state_reset(void)

{
  __aeabi_memclr((undefined *)g_avg_bins,0x80);
  __aeabi_memclr(&DAT_200013f0,0x80);
  DAT_2000126d = 0;
  DAT_200002c9 = 0;
  __aeabi_memclr(&DAT_20000288,0x40);
  __aeabi_memclr(&DAT_20000fdc,0x80);
  __aeabi_memclr(&DAT_20000f5c,0x80);
  DAT_20000dda = 0;
  build_radar_reg_init_table(3);
  radar_write_init_regs();
  return;
}


// ===== radar_dma_process_ready_halves @ 0800bbcc =====

/* Name: high confidence. main loop: for each ping-pong half flag 0x200015C8[i] parse SPI1 DMA
   buffer 0x200014F8 via 08006294 */

void radar_dma_process_ready_halves(void)

{
  byte bVar1;
  
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
    if ((&DAT_200015c8)[bVar1] != '\0') {
      radar_spi_buffer_process
                (bVar1,&DAT_200014f8 + (ushort)(DAT_20000c82 * (ushort)bVar1),DAT_20000c82);
    }
  }
  return;
}


// ===== radar_get_data_type @ 0800bc38 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: medium confidence. radar reg dev 0x40 reg 0x01 bits -> data type 0..4; used by frame format
   setup 080076BC */

undefined1 radar_get_data_type(void)

{
  ushort local_10 [2];
  undefined1 local_c;
  
  local_c = 0;
  local_10[0] = 0;
  radar_reg_read_via_fn(0x40,1,local_10);
  if ((int)((uint)local_10[0] * 0x80000) < 0) {
    local_c = 1;
  }
  else if ((int)((uint)local_10[0] * 0x20000000) < 0) {
    local_c = 0;
  }
  else if ((int)((uint)local_10[0] * 0x8000000) < 0) {
    local_c = 2;
  }
  else if ((int)((uint)local_10[0] * 0x40000000) < 0) {
    local_c = 3;
  }
  else {
    local_c = 4;
  }
  return local_c;
}


// ===== radar_get_frame_hdr_mode @ 0800bcbc =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: low confidence. if reg 0x32 check true read reg 0x0D ret 0 else read reg 0x33 ret 0x21;
   stored in frame format */

undefined2 radar_get_frame_hdr_mode(void)

{
  int iVar1;
  undefined2 local_10;
  
  iVar1 = radar_reg32_flags_clear();
  if (iVar1 == 0) {
    radar_reg_read(0x40,0xd);
    local_10 = 0;
  }
  else {
    radar_reg_read(0x40,0x33);
    local_10 = 0x21;
  }
  return local_10;
}


// ===== radar_reg32_flags_clear @ 0800bd0e =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: low confidence. reads radar reg 0x32, returns (val & 0x32)==0 */

bool radar_reg32_flags_clear(void)

{
  ushort local_10 [4];
  
  local_10[0] = 0;
  radar_reg_read_via_fn(0x40,0x32,local_10);
  return (local_10[0] & 0x32) == 0;
}


// ===== radar_get_bin_count_type0 @ 0800bd50 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: medium confidence. radar reg 0x05 value; frame length = val*4+8 for data type 0 */

undefined2 radar_get_bin_count_type0(void)

{
  undefined2 local_c [2];
  
  local_c[0] = 0x40;
  radar_reg_read_via_fn(0x40,5,local_c);
  return local_c[0];
}


// ===== radar_get_bin_count_type3 @ 0800bd74 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: medium confidence. radar reg 0x04 bits10:8 -> table 0x0800F114 (default 0x40); frame length
   for data type 3 */

undefined2 radar_get_bin_count_type3(void)

{
  ushort uVar1;
  ushort local_10 [2];
  undefined2 local_c;
  
  local_10[0] = 0x100;
  radar_reg_read_via_fn(0x40,4,local_10);
  uVar1 = local_10[0] >> 8 & 7;
  if (uVar1 < 5) {
    local_c = *(undefined2 *)(&DAT_0800f114 + (uint)uVar1 * 2);
  }
  else {
    local_c = 0x40;
  }
  return local_c;
}


// ===== radar_reg_write_hook_stub @ 0800bdd0 =====

/* Name: medium confidence. empty; called by cmd 0x01 after each write to radar dev 0x40 */

void radar_reg_write_hook_stub(void)

{
  return;
}


// ===== serial_flash_read_word0 @ 0800bdec =====

/* Name: high confidence. returns first word at flash 0x0800FB80 (serial store); -1 => blank,
   triggers default "ICL_PL" */

undefined4 serial_flash_read_word0(void)

{
  return DAT_0800fb80;
}


// ===== serial_flash_read @ 0800be00 =====

/* Name: high confidence. copies N words from flash 0x0800FB80 to RAM (serial number 0x200016CC, 9
   words) */

void serial_flash_read(int param_1,uint param_2)

{
  uint local_c;
  
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    *(undefined4 *)(param_1 + local_c * 4) = (&DAT_0800fb80)[local_c];
  }
  return;
}


// ===== set_uart_send_fn @ 0800be38 =====

/* Name: high confidence. stores fn ptr in 0x20001268; config_init passes uart send 0800DFD0, used
   to send ACKs */

void set_uart_send_fn(undefined4 param_1)

{
  DAT_20001268 = param_1;
  return;
}


// ===== radar_set_reg_fns @ 0800be4c =====

/* Name: high confidence. stores read/write callback pair into g_radar_reg_fns/0x20001644 */

void radar_set_reg_fns(undefined4 *param_1)

{
  DAT_20001644 = param_1[1];
  g_radar_reg_fns = *param_1;
  return;
}


// ===== out_pin_init @ 0800be68 =====

/* Name: medium confidence. IOPENR GPIOA, PA2 push-pull output, low; PA2 driven by report state (OT1
   presence pin?) */

void out_pin_init(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  uVar1 = DAT_40021034;
  DAT_40021034 = uVar1 | 1;
  uVar2 = DAT_40021034;
  local_1c = 4;
  local_18 = 1;
  local_14 = 0;
  local_10 = 2;
  gpio_init(0x50000000,&local_1c);
  gpio_write_pin(0x50000000,4,0);
  return;
}


// ===== out_pin_low @ 0800beb8 =====

/* Name: medium confidence. GPIOA BRR PA2; build_report_frame when state&0xF is 0 or 1 (no target)
    */

void out_pin_low(void)

{
  gpio_write_pin(0x50000000,4,0);
  return;
}


// ===== out_pin_high @ 0800bec8 =====

/* Name: medium confidence. GPIOA BSRR PA2; build_report_frame when state indicates presence */

void out_pin_high(void)

{
  gpio_write_pin(0x50000000,4,1);
  return;
}


// ===== apply_radar_mode_config @ 0800bed8 =====

/* Name: medium confidence. builds g_cfg (mode 0x0X/0x11-0x13, chirps, gate range 0x200014DE/DF),
   resets state, restarts radar */

void apply_radar_mode_config(uint param_1,undefined4 param_2)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  uint local_1c;
  undefined4 local_18;
  uint local_14;
  char local_10;
  byte local_c;
  
  local_c = (byte)param_1;
  local_10 = (char)param_2;
  local_14 = local_14 & 0xffff0000;
  local_18 = 0;
  if (local_c >> 4 == 0) {
    local_1c = 0;
    uVar2 = float_to_u16_scaled(DAT_200014e4,DAT_200014e4,param_2,param_1);
    local_1c = (uint)uVar2;
    local_18._0_2_ = 1;
  }
  else {
    uVar3 = param_1 & 0xff;
    if (uVar3 == 0x11) {
      local_1c = 0x3d0011;
      local_18._0_2_ = 4;
    }
    else if (uVar3 == 0x12) {
      local_1c = 0x12;
      uVar2 = float_to_u16_scaled(DAT_200014e8,DAT_200014e8,param_2,param_1);
      local_1c = (uint)uVar2;
      local_18._0_2_ = 1;
    }
    else if (uVar3 == 0x13) {
      local_1c = 0x3d0013;
      local_18._0_2_ = 4;
    }
    else {
      local_1c = 0x10;
      uVar2 = float_to_u16_scaled(DAT_200014e4,DAT_200014e4,param_2,param_1);
      local_1c = (uint)uVar2;
      local_18._0_2_ = 1;
    }
  }
  if ((uint)DAT_200014de + (uint)DAT_200014df < 0x11) {
    if (DAT_200014de < 3) {
      sVar1 = DAT_200014de + 1;
    }
    else {
      sVar1 = (ushort)DAT_200014de + (ushort)DAT_200014df;
    }
    local_18 = CONCAT22(sVar1,(undefined2)local_18);
  }
  else {
    local_18 = CONCAT22(0x10,(undefined2)local_18);
  }
  local_14 = CONCAT22(local_14._2_2_,(ushort)DAT_200014e0);
  load_active_thresholds_for_mode(local_1c,local_18,(ushort)DAT_200014e0);
  memcpy((undefined *)&g_cfg,(undefined *)&local_1c,10);
  memcpy(&DAT_200000e2,(undefined *)&local_1c,10);
  detect_state_reset();
  if (local_10 != '\0') {
    build_radar_reg_init_table((undefined1)g_cfg);
    radar_write_init_regs();
  }
  return;
}


// ===== detect_state_reset @ 0800c04c =====

/* Name: high confidence. Clears raw chirps, avg bins, energy, autothr history, output; reloads hold
   counter; caller bed8 */

void detect_state_reset(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  
  uVar2 = DAT_200014dc;
  DAT_200007da = 0;
  uVar3 = tenths_to_float(DAT_200014e8);
  DAT_20000c0a = seconds_to_frames(uVar2,uVar3);
  uVar1 = 0;
  DAT_200002c8 = 0;
  DAT_20001649 = 1;
  DAT_20000c09 = DAT_200002c8;
  DAT_20000c0c = uVar1;
  DAT_2000126c = DAT_200002c8;
  DAT_20001498 = DAT_200002c8;
  g_distance_history_idx = DAT_200002c8;
  __aeabi_memclr(&g_raw_chirps,0x100);
  __aeabi_memclr((undefined *)g_avg_bins,0x80);
  __aeabi_memclr((undefined *)g_energy,0x40);
  __aeabi_memclr(&g_autothr_history,0x400);
  __aeabi_memclr(&DAT_20000288,0x40);
  DAT_200016f8 = uVar1;
  DAT_200016fa = uVar1;
  __aeabi_memclr((undefined *)g_distance_history,0x14);
  __aeabi_memclr(&g_output,0x48);
  return;
}


// ===== tenths_to_float @ 0800c128 =====

/* Name: medium confidence. u2f(x)/10.0; converts config hold time (DAT_200014e8) for hold-frame
   count */

float tenths_to_float(undefined4 param_1)

{
  float fVar1;
  
  fVar1 = (float)__aeabi_ui2f(param_1);
  fVar1 = __aeabi_fdiv(fVar1,10.0);
  return fVar1;
}


// ===== float_to_u16_scaled @ 0800c144 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined2 float_to_u16_scaled(undefined4 param_1)

{
  byte bVar1;
  float fVar2;
  double dVar3;
  
  fVar2 = (float)__aeabi_ui2f(param_1);
  fVar2 = __aeabi_fdiv(fVar2,10.0);
  dVar3 = __aeabi_f2d(fVar2);
  dVar3 = __aeabi_dadd(dVar3,-0.5);
  dVar3 = __aeabi_dadd(dVar3,dVar3);
  bVar1 = __aeabi_d2uiz(SUB84(dVar3,0),(int)((ulonglong)dVar3 >> 0x20));
  return *(undefined2 *)(&DAT_20000130 + (uint)bVar1 * 2);
}


// ===== IRQ25_Handler @ 0800c1a0 =====

void IRQ25_Handler(void)

{
  return;
}


// ===== spi1_deinit @ 0800c334 =====

/* Name: high confidence. HAL_SPI_DeInit(&hspi1 @0x20000cd8, SPI1 0x40013000); called by
   cmd_00FF_enable_config */

void spi1_deinit(void)

{
  hal_spi_deinit(&DAT_20000cd8);
  return;
}


// ===== spi1_slave_init_start_dma @ 0800c4a8 =====

/* Name: high confidence. SPI1 0x40013000 slave 8-bit, HAL_SPI_Init, then Receive_DMA into
   0x200014f8 (radar data) */

void spi1_slave_init_start_dma(void)

{
  int iVar1;
  
  DAT_20000cd8 = &DAT_40013000;
  DAT_20000cf4 = 8;
  DAT_20000ce0 = 0;
  DAT_20000cec = 0;
  DAT_20000ce8 = 0;
  DAT_20000ce4 = 0x700;
  DAT_20000cf8 = 0;
  DAT_20000cf0 = 0;
  DAT_20000cfc = 0x8000;
  DAT_20000cdc = 0;
  iVar1 = hal_spi_init();
  if (iVar1 == 0) {
    syscfg_cfgr3_set_bits(0x200);
    hal_spi_receive_dma(&DAT_20000cd8,&DAT_200014f8,DAT_20000c82 << 1);
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== spi2_master_init @ 0800c514 =====

/* Name: high confidence. g_spi_ctx = SPI2 0x40003800, mode 0x104 master, 8-bit, NSS hard out,
   prescaler 0x18 */

void spi2_master_init(void)

{
  int iVar1;
  
  g_spi_ctx = &DAT_40003800;
  DAT_200015d4 = 0x104;
  DAT_200015d8 = 0;
  DAT_200015dc = 0x700;
  DAT_200015e0 = 0;
  DAT_200015e4 = 0;
  DAT_200015e8 = 0x40000;
  DAT_200015ec = 0x18;
  DAT_200015f0 = 0;
  iVar1 = spi_init();
  if (iVar1 == 0) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== SVC_Handler @ 0800c780 =====

void SVC_Handler(void)

{
  return;
}


// ===== set_frame_done_flag @ 0800c784 =====

/* Name: low confidence. Only writes DAT_200015cc; called with 1 after frame processed in 08006294
    */

void set_frame_done_flag(undefined4 param_1)

{
  DAT_200015cc = param_1;
  return;
}


// ===== set_report_type @ 0800c798 =====

/* Name: high confidence. Writes DAT_20000cd4 read by select_report_type; caller
   load_default_thresholds(0) */

void set_report_type(undefined1 param_1)

{
  DAT_20000cd4 = param_1;
  return;
}


// ===== history_shift_push @ 0800c7b0 =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* WARNING: Unknown calling convention */

void history_shift_push(undefined *p1,undefined *p2,uint p3,uint p4)

{
  memcpy(p1,p1 + (p4 & 0xff),((p3 & 0xffff) - 1) * (p4 & 0xff));
  memcpy(p1 + (p4 & 0xff) * ((p3 & 0xffff) - 1),p2,p4 & 0xff);
  return;
}


// ===== on_radar_frame @ 0800c804 =====

void on_radar_frame(void)

{
  gpio_write_pin(0x50000000,0x1000,1);
  return;
}


// ===== gpio_pa12_reset @ 0800c81e =====

/* Name: medium confidence. GPIO write 0x50000000 pin 0x1000 = 0 (counterpart of on_radar_frame
   which sets it) */

void gpio_pa12_reset(void)

{
  gpio_write_pin(0x50000000,0x1000,0);
  return;
}


// ===== detect_state_apply_params @ 0800c830 =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* Name: high confidence. On g_cfg state change (vs 0x200000e2) loads thresholds/gates/hold per
   state 0..3; caller main */

void detect_state_apply_params(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  if ((char)g_cfg != DAT_200000e2) {
    if ((char)g_cfg == '\0') {
      DAT_200000dc = 1;
      DAT_200000da = float_to_u16_scaled(DAT_200014e4);
      if ((uint)DAT_200014de + (uint)DAT_200014df < 0x11) {
        if (DAT_200014de < 3) {
          DAT_200000de = DAT_200014de + 1;
        }
        else {
          DAT_200000de = (ushort)DAT_200014de + (ushort)DAT_200014df;
        }
      }
      else {
        DAT_200000de = 0x10;
      }
      DAT_200000e0 = (ushort)DAT_200014e0;
      memcpy(g_active_thresholds,&g_work_config,0x10);
      DAT_20000c09 = 0;
    }
    else if ((char)g_cfg == '\x01') {
      DAT_200000dc = 4;
      DAT_200000da = 0x3d;
      DAT_200000de = (ushort)DAT_200014de;
      DAT_200000e0 = (ushort)DAT_200014e0;
      memcpy(g_active_thresholds,&DAT_200014ac,0x10);
      DAT_200007da = 0;
    }
    else if ((char)g_cfg == '\x02') {
      DAT_200000dc = 1;
      DAT_200000da = float_to_u16_scaled(DAT_200014ec);
      DAT_200000de = (ushort)DAT_200014de;
      DAT_200000e0 = (ushort)DAT_200014e0;
      memcpy(g_active_thresholds,&DAT_200014bc,0x10);
      uVar1 = DAT_200014dc;
      uVar2 = tenths_to_float(DAT_200014e8);
      DAT_20000c0a = seconds_to_frames(uVar1,uVar2);
      DAT_20001622 = 0;
    }
    else if ((char)g_cfg == '\x03') {
      DAT_200000dc = 4;
      DAT_200000da = 0x3d;
      DAT_200000de = (ushort)DAT_200014de;
      DAT_200000e0 = (ushort)DAT_200014e0;
      __aeabi_memclr(&g_autothr_history,0x400);
      memcpy(g_active_thresholds,&DAT_200014cc,0x10);
      DAT_200002c8 = 0;
      DAT_2000126c = 0;
    }
  }
  return;
}


// ===== detect_state_machine_step @ 0800c9dc =====

/* Name: high confidence. switch on g_cfg state 0..3 with hold counters; "Error State" printf on bad
   state; main */

void detect_state_machine_step(uint param_1)

{
  short sVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  
  uVar2 = DAT_200014dc;
  sVar1 = (short)(param_1 >> 0x10);
  switch((undefined1)g_cfg) {
  case 0:
    g_cfg._0_1_ = sVar1 != 0;
    if ((bool)(undefined1)g_cfg) {
      DAT_200007da = 0;
    }
    break;
  case 1:
    if (DAT_200007da < 0x18) {
      DAT_200007da = DAT_200007da + 1;
    }
    if ((DAT_200007da < 0x18) && (sVar1 == 1)) {
      if ((param_1 & 0xffff) < (uint)DAT_200000de) {
        g_cfg._0_1_ = 2;
      }
    }
    else if ((DAT_200007da == 0x18) && (((uint)DAT_200000de <= (param_1 & 0xffff) || (sVar1 == 0))))
    {
      g_cfg._0_1_ = 0;
    }
    break;
  case 2:
    if (sVar1 == 1) {
      g_cfg._0_1_ = 2;
      uVar3 = tenths_to_float(DAT_200014e8);
      DAT_20000c0a = seconds_to_frames(uVar2,uVar3);
    }
    else {
      if (DAT_20000c0a != 0) {
        DAT_20000c0a = DAT_20000c0a + -1;
      }
      if (DAT_20000c0a == 0) {
        g_cfg._0_1_ = 3;
        uVar3 = tenths_to_float(DAT_200014e8);
        DAT_20000c0a = seconds_to_frames(uVar2,uVar3);
        DAT_20000c0c = 0;
      }
      else {
        g_cfg._0_1_ = 2;
      }
    }
    break;
  case 3:
    if (DAT_20000c0c < (ushort)((ushort)DAT_200014dd * 4)) {
      DAT_20000c0c = DAT_20000c0c + 1;
    }
    if (((ushort)((ushort)DAT_200014dd * 4) < DAT_20000c0c) || (sVar1 != 1)) {
      if ((DAT_20000c0c == (ushort)((ushort)DAT_200014dd * 4)) && (sVar1 != 1)) {
        g_cfg._0_1_ = 0;
      }
    }
    else {
      g_cfg._0_1_ = 2;
      DAT_20000c09 = 1;
    }
    break;
  default:
    printf("========= Error State =========");
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}


// ===== SystemClock_Config @ 0800cbb8 =====

/* Name: high confidence. RCC_ClkInit{ClockType=7,HSI,div1} passed to HAL_RCC_ClockConfig(08008758),
   hang on fail */

void SystemClock_Config(void)

{
  int iVar1;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = 7;
  local_14 = 0;
  local_10 = 0;
  local_c = 0;
  iVar1 = rcc_clock_config(&local_18,0);
  if (iVar1 == 0) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== SysTick_Handler @ 0800cc40 =====

void SysTick_Handler(void)

{
  hal_inc_tick();
  uart_rx_idle_tick();
  return;
}


// ===== serial_number_get @ 0800cc80 =====

/* Name: high confidence. Returns &DAT_200016cc (len + bytes); caller cmd_0011_read_serial */

undefined4 * serial_number_get(void)

{
  return &DAT_200016cc;
}


// ===== serial_number_set @ 0800cc84 =====

/* Name: high confidence. len+memcpy into 0x200016cc/0x200016d0; callers cmd_0010_write_serial,
   flash load 080051e4 */

void serial_number_set(ushort param_1,undefined *param_2)

{
  if ((param_1 != 0) && (param_2 != (undefined *)0x0)) {
    DAT_200016cc = (uint)param_1;
    memcpy(&DAT_200016d0,param_2,(uint)param_1);
  }
  return;
}


// ===== IRQ19_Handler @ 0800ccc4 =====

void IRQ19_Handler(void)

{
  hal_tim_irq_handler(&DAT_20000d4c);
  return;
}


// ===== detect_target @ 0800cdbc =====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined4 detect_target(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  double dVar7;
  undefined4 local_c;
  
  local_c = 0;
  __aeabi_memclr((undefined *)g_energy,0x40);
  arm_cmplx_mag_f32((undefined *)g_avg_bins,(undefined *)g_energy,0x10);
  switch((byte)g_cfg & 0xf) {
  case 0:
  case 2:
    detect_mode0_2_local_max(&local_c);
    break;
  case 1:
    for (bVar2 = 0; bVar2 < 0x10; bVar2 = bVar2 + 1) {
      fVar4 = __aeabi_fadd(g_energy[bVar2],0.001);
      fVar4 = log10f(fVar4);
      fVar4 = __aeabi_fmul(fVar4,20.0);
      fVar5 = __aeabi_i2f((uint)g_active_thresholds[bVar2]);
      iVar6 = __aeabi_fcmplt(fVar4,fVar5);
      if (iVar6 == 0) {
        local_c = CONCAT22(1,(ushort)bVar2);
        return local_c;
      }
    }
    break;
  case 3:
    __aeabi_memclr(&DAT_20000288,0x40);
    if (7 < DAT_2000126c) {
      history_shift_push(&g_autothr_history,(undefined *)g_energy,0x10,0x40);
      if (DAT_200002c8 < 0x10) {
        DAT_200002c8 = DAT_200002c8 + 1;
      }
      for (bVar2 = 0; bVar2 < 0x10; bVar2 = bVar2 + 1) {
        for (bVar1 = 0; bVar1 < DAT_200002c8; bVar1 = bVar1 + 1) {
          iVar6 = (uint)bVar2 * 4;
          fVar4 = __aeabi_fdiv(*(float *)(&g_autothr_history + iVar6 + (0xf - (uint)bVar1) * 0x40),
                               16.0);
          fVar4 = __aeabi_fadd(*(float *)(&DAT_20000288 + iVar6),fVar4);
          *(float *)(&DAT_20000288 + iVar6) = fVar4;
        }
      }
      bVar2 = (byte)DAT_200000e0;
      while( true ) {
        if (DAT_200000de < 9) {
          uVar3 = DAT_200000de;
        }
        else {
          uVar3 = 8;
        }
        if (uVar3 <= bVar2) break;
        if (bVar2 == DAT_200000e0) {
          dVar7 = __aeabi_f2d(*(float *)(&DAT_20000288 + (uint)bVar2 * 4));
          dVar7 = __aeabi_dadd(dVar7,0.001);
          fVar4 = __aeabi_d2f(dVar7);
          fVar4 = log10f(fVar4);
          fVar4 = __aeabi_fmul(fVar4,20.0);
          fVar5 = __aeabi_i2f((uint)g_active_thresholds[bVar2]);
          iVar6 = __aeabi_fcmplt(fVar4,fVar5);
          if (((iVar6 == 0) &&
              (iVar6 = __aeabi_fcmplt(*(float *)(&DAT_20000288 + (uint)bVar2 * 4),
                                      *(float *)(&DAT_2000028c + (uint)bVar2 * 4)), iVar6 == 0)) &&
             (iVar6 = __aeabi_fcmplt(*(float *)(&DAT_20000288 + (uint)bVar2 * 4),10.0), iVar6 == 0))
          {
            local_c = CONCAT22(1,(ushort)bVar2);
            return local_c;
          }
        }
        else if ((uint)bVar2 == DAT_200000de - 1) {
          dVar7 = __aeabi_f2d(*(float *)(&DAT_20000288 + (uint)bVar2 * 4));
          dVar7 = __aeabi_dadd(dVar7,0.001);
          fVar4 = __aeabi_d2f(dVar7);
          fVar4 = log10f(fVar4);
          fVar4 = __aeabi_fmul(fVar4,20.0);
          fVar5 = __aeabi_i2f((uint)g_active_thresholds[bVar2]);
          iVar6 = __aeabi_fcmplt(fVar4,fVar5);
          if (((iVar6 == 0) &&
              (iVar6 = __aeabi_fcmplt(*(float *)(&DAT_20000288 + (uint)bVar2 * 4),
                                      *(float *)(&DAT_20000284 + (uint)bVar2 * 4)), iVar6 == 0)) &&
             (iVar6 = __aeabi_fcmplt(*(float *)(&DAT_20000288 + (uint)bVar2 * 4),10.0), iVar6 == 0))
          {
            local_c = CONCAT22(1,(ushort)bVar2);
            return local_c;
          }
        }
        else {
          dVar7 = __aeabi_f2d(*(float *)(&DAT_20000288 + (uint)bVar2 * 4));
          dVar7 = __aeabi_dadd(dVar7,0.001);
          fVar4 = __aeabi_d2f(dVar7);
          fVar4 = log10f(fVar4);
          fVar4 = __aeabi_fmul(fVar4,20.0);
          fVar5 = __aeabi_i2f((uint)g_active_thresholds[bVar2]);
          iVar6 = __aeabi_fcmplt(fVar4,fVar5);
          if ((((iVar6 == 0) &&
               (iVar6 = __aeabi_fcmplt(*(float *)(&DAT_20000288 + (uint)bVar2 * 4),
                                       *(float *)(&DAT_20000284 + (uint)bVar2 * 4)), iVar6 == 0)) &&
              (iVar6 = __aeabi_fcmplt(*(float *)(&DAT_20000288 + (uint)bVar2 * 4),
                                      *(float *)(&DAT_2000028c + (uint)bVar2 * 4)), iVar6 == 0)) &&
             (iVar6 = __aeabi_fcmplt(*(float *)(&DAT_20000288 + (uint)bVar2 * 4),10.0), iVar6 == 0))
          {
            local_c = CONCAT22(1,(ushort)bVar2);
            return local_c;
          }
        }
        local_c = 0;
        bVar2 = bVar2 + 1;
      }
      return local_c;
    }
    DAT_2000126c = DAT_2000126c + 1;
    __aeabi_memclr(&g_autothr_history,0x400);
    break;
  default:
    printf("========= Error State =========\r\n");
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return local_c;
}


// ===== tim14_init @ 0800d1b8 =====

/* Name: high confidence. htim @0x20000d4c = TIM14 0x40002000, PSC 4799, ARR 29999,
   HAL_TIM_Base_Init; config timeout */

void tim14_init(void)

{
  int iVar1;
  
  DAT_20000d4c = &DAT_40002000;
  DAT_20000d58 = 29999;
  DAT_20000d50 = 0x12bf;
  DAT_20000d5c = 0;
  DAT_20000d54 = 0;
  DAT_20000d60 = 0;
  DAT_20000d64 = 0;
  iVar1 = hal_tim_base_init();
  if (iVar1 == 0) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== config_timeout_restart @ 0800d1f0 =====

/* Name: high confidence. TIM14 CNT(+0x24)=0; called by every cmd_* handler while in config mode */

void config_timeout_restart(void)

{
  *(undefined4 *)(DAT_20000d4c + 0x24) = 0;
  return;
}


// ===== config_timeout_start @ 0800d1fc =====

/* Name: high confidence. HAL_TIM_Base_Start_IT(&htim14); called by cmd_00FF_enable_config */

void config_timeout_start(void)

{
  int iVar1;
  
  iVar1 = hal_tim_base_start_it(&DAT_20000d4c);
  if (iVar1 == 0) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== config_timeout_stop @ 0800d210 =====

/* Name: high confidence. HAL_TIM_Base_Stop_IT(&htim14) + CNT=0; cmd_00FE_end_config, timeout
   handler 0800a7ce */

void config_timeout_stop(void)

{
  int iVar1;
  
  iVar1 = hal_tim_base_stop_it(&DAT_20000d4c);
  if (iVar1 == 0) {
    *(undefined4 *)(DAT_20000d4c + 0x24) = 0;
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== unpack_chirp_iq_be @ 0800d230 =====

/* Name: high confidence. Copies 16 big-endian int16 I/Q pairs from SPI frame (+4) into g_raw_chirps
   row n */

void unpack_chirp_iq_be(int param_1,byte param_2)

{
  byte bVar1;
  int iVar2;
  undefined2 *local_c;
  
  local_c = (undefined2 *)(&g_raw_chirps + (uint)param_2 * 0x40);
  for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
    iVar2 = (uint)bVar1 * 4 + param_1;
    *local_c = CONCAT11(*(undefined1 *)(iVar2 + 4),*(undefined1 *)(iVar2 + 5));
    iVar2 = (uint)bVar1 * 4 + param_1;
    local_c[1] = CONCAT11(*(undefined1 *)(iVar2 + 6),*(undefined1 *)(iVar2 + 7));
    local_c = local_c + 2;
  }
  return;
}


// ===== uart2_deinit @ 0800d2ec =====

/* Name: high confidence. HAL_UART_DeInit(&huart @0x20000d8c); caller 0800752c reconfigures PA3 as
   EXTI */

void uart2_deinit(void)

{
  hal_uart_deinit(&DAT_20000d8c);
  return;
}


// ===== uart2_init @ 0800d374 =====

/* Name: high confidence. huart = USART 0x40004400, 115200 8N1, mode 0xC, HAL_UART_Init, CR1|=RXNEIE
    */

void uart2_init(void)

{
  DAT_20000d8c = &DAT_40004400;
  DAT_20000d90 = 0x1c200;
  DAT_20000d94 = 0;
  DAT_20000d98 = 0;
  DAT_20000d9c = 0;
  DAT_20000da4 = 0;
  DAT_20000da0 = 0xc;
  hal_uart_init();
  DAT_20000d8c[3] = DAT_20000d8c[3] | 0x20;
  return;
}


// ===== uart_rx_idle_tick @ 0800d3ac =====

/* Name: high confidence. SysTick: after 10 ms without RX byte sets g_rx_idle_flag (frame end) */

void uart_rx_idle_tick(void)

{
  if ((DAT_2000178c != 0) && (DAT_20001790 = DAT_20001790 + 1, 10 < DAT_20001790)) {
    g_rx_idle_flag = 1;
    DAT_2000178c = 0;
  }
  return;
}


// ===== USART_IRQHandler @ 0800d5b0 =====

void USART_IRQHandler(void)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = uart_rx_block_get();
  if (iVar2 == 0) {
    uart_rx_isr_body();
  }
  else {
    uVar1 = DAT_40004404;
  }
  return;
}


// ===== uart_rx_isr_body @ 0800d5d4 =====

void uart_rx_isr_body(void)

{
  uart_rx_store(&DAT_20000d8c);
  DAT_20001790 = 0;
  DAT_2000178c = 1;
  return;
}


// ===== config_mode_clear @ 0800d69c =====

/* Name: high confidence. DAT_200010e0 (config mode flag) = 0; called by timeout handler 0800a7ce */

void config_mode_clear(void)

{
  DAT_200010e0 = 0;
  return;
}


// ===== uart_rx_block_clear @ 0800d6a8 =====

/* Name: medium confidence. g_rx_err_flag=0; while set USART IRQ discards RX bytes; callers timeout
   handler, uart_rx_poll */

void uart_rx_block_clear(void)

{
  g_rx_err_flag = 0;
  return;
}


// ===== mti_clutter_removal_k3 @ 0800d6b4 =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: high confidence. Same IIR, state 0x2000105c, k=3, out 0x20000e9c; runs in parallel with _k6
   on chirps 1-3 */

void mti_clutter_removal_k3(int param_1,sbyte param_2,char param_3)

{
  byte bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  
  if (param_3 != '\0') {
    DAT_200010dc = '\0';
  }
  if (DAT_200010dc == '\0') {
    DAT_200010dc = '\x01';
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
      *(float *)(&DAT_2000105c + (uint)bVar1 * 8) = fVar2;
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
      *(float *)(&DAT_20001060 + (uint)bVar1 * 8) = fVar2;
    }
    __aeabi_memclr(&DAT_20000e9c,0x40);
  }
  for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
    DAT_20001478 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
    DAT_2000147c = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
    fVar2 = DAT_20001478;
    fVar3 = __aeabi_i2f(1 << param_2);
    fVar2 = __aeabi_fdiv(fVar2,fVar3);
    fVar4 = __aeabi_i2f((1 << param_2) + -1);
    fVar4 = __aeabi_fmul(fVar4,*(float *)(&DAT_2000105c + (uint)bVar1 * 8));
    fVar3 = __aeabi_fdiv(fVar4,fVar3);
    fVar2 = __aeabi_fadd(fVar2,fVar3);
    *(float *)(&DAT_2000105c + (uint)bVar1 * 8) = fVar2;
    fVar2 = DAT_2000147c;
    fVar3 = __aeabi_i2f(1 << param_2);
    fVar2 = __aeabi_fdiv(fVar2,fVar3);
    fVar4 = __aeabi_i2f((1 << param_2) + -1);
    fVar4 = __aeabi_fmul(fVar4,*(float *)(&DAT_20001060 + (uint)bVar1 * 8));
    fVar3 = __aeabi_fdiv(fVar4,fVar3);
    fVar2 = __aeabi_fadd(fVar2,fVar3);
    *(float *)(&DAT_20001060 + (uint)bVar1 * 8) = fVar2;
    fVar2 = __aeabi_fsub(DAT_20001478,*(float *)(&DAT_2000105c + (uint)bVar1 * 8));
    iVar5 = __aeabi_f2iz(fVar2);
    *(short *)(&DAT_20000e9c + (uint)bVar1 * 4) = (short)iVar5;
    fVar2 = __aeabi_fsub(DAT_2000147c,*(float *)(&DAT_20001060 + (uint)bVar1 * 8));
    iVar5 = __aeabi_f2iz(fVar2);
    *(short *)(&DAT_20000e9e + (uint)bVar1 * 4) = (short)iVar5;
  }
  return;
}


// ===== mti_clutter_removal @ 0800d8a8 =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void mti_clutter_removal(int param_1,sbyte param_2,char param_3)

{
  byte bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  
  if (param_3 != '\0') {
    DAT_200010dd = '\0';
  }
  if (DAT_200010dd == '\0') {
    DAT_200010dd = '\x01';
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
      g_mti_background[(uint)bVar1 * 2] = fVar2;
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
      g_mti_background[(uint)bVar1 * 2 + 1] = fVar2;
    }
    __aeabi_memclr(&DAT_20000ddc,0x40);
  }
  else {
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      DAT_20001470 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
      DAT_20001474 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
      fVar2 = DAT_20001470;
      fVar3 = __aeabi_i2f(1 << param_2);
      fVar2 = __aeabi_fdiv(fVar2,fVar3);
      fVar4 = __aeabi_i2f((1 << param_2) + -1);
      fVar4 = __aeabi_fmul(fVar4,g_mti_background[(uint)bVar1 * 2]);
      fVar3 = __aeabi_fdiv(fVar4,fVar3);
      fVar2 = __aeabi_fadd(fVar2,fVar3);
      g_mti_background[(uint)bVar1 * 2] = fVar2;
      fVar2 = DAT_20001474;
      fVar3 = __aeabi_i2f(1 << param_2);
      fVar2 = __aeabi_fdiv(fVar2,fVar3);
      fVar4 = __aeabi_i2f((1 << param_2) + -1);
      fVar4 = __aeabi_fmul(fVar4,g_mti_background[(uint)bVar1 * 2 + 1]);
      fVar3 = __aeabi_fdiv(fVar4,fVar3);
      fVar2 = __aeabi_fadd(fVar2,fVar3);
      g_mti_background[(uint)bVar1 * 2 + 1] = fVar2;
      fVar2 = __aeabi_fsub(DAT_20001470,g_mti_background[(uint)bVar1 * 2]);
      iVar5 = __aeabi_f2iz(fVar2);
      *(short *)(&DAT_20000ddc + (uint)bVar1 * 4) = (short)iVar5;
      fVar2 = __aeabi_fsub(DAT_20001474,g_mti_background[(uint)bVar1 * 2 + 1]);
      iVar5 = __aeabi_f2iz(fVar2);
      *(short *)(&DAT_20000dde + (uint)bVar1 * 4) = (short)iVar5;
    }
  }
  return;
}


// ===== mti_clutter_removal_k6 @ 0800da9c =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: high confidence. Same IIR, state 0x20000f5c, k=6, out 0x20000e1c; same input chirp as _k3,
   not in series */

void mti_clutter_removal_k6(int param_1,sbyte param_2,char param_3)

{
  byte bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  
  if (param_3 != '\0') {
    DAT_200010de = '\0';
  }
  if (DAT_200010de == '\0') {
    DAT_200010de = '\x01';
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
      *(float *)(&DAT_20000f5c + (uint)bVar1 * 8) = fVar2;
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
      *(float *)(&DAT_20000f60 + (uint)bVar1 * 8) = fVar2;
    }
    __aeabi_memclr(&DAT_20000e1c,0x40);
  }
  for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
    DAT_20001478 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
    DAT_2000147c = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
    fVar2 = DAT_20001478;
    fVar3 = __aeabi_i2f(1 << param_2);
    fVar2 = __aeabi_fdiv(fVar2,fVar3);
    fVar4 = __aeabi_i2f((1 << param_2) + -1);
    fVar4 = __aeabi_fmul(fVar4,*(float *)(&DAT_20000f5c + (uint)bVar1 * 8));
    fVar3 = __aeabi_fdiv(fVar4,fVar3);
    fVar2 = __aeabi_fadd(fVar2,fVar3);
    *(float *)(&DAT_20000f5c + (uint)bVar1 * 8) = fVar2;
    fVar2 = DAT_2000147c;
    fVar3 = __aeabi_i2f(1 << param_2);
    fVar2 = __aeabi_fdiv(fVar2,fVar3);
    fVar4 = __aeabi_i2f((1 << param_2) + -1);
    fVar4 = __aeabi_fmul(fVar4,*(float *)(&DAT_20000f60 + (uint)bVar1 * 8));
    fVar3 = __aeabi_fdiv(fVar4,fVar3);
    fVar2 = __aeabi_fadd(fVar2,fVar3);
    *(float *)(&DAT_20000f60 + (uint)bVar1 * 8) = fVar2;
    fVar2 = __aeabi_fsub(DAT_20001478,*(float *)(&DAT_20000f5c + (uint)bVar1 * 8));
    iVar5 = __aeabi_f2iz(fVar2);
    *(short *)(&DAT_20000e1c + (uint)bVar1 * 4) = (short)iVar5;
    fVar2 = __aeabi_fsub(DAT_2000147c,*(float *)(&DAT_20000f60 + (uint)bVar1 * 8));
    iVar5 = __aeabi_f2iz(fVar2);
    *(short *)(&DAT_20000e1e + (uint)bVar1 * 4) = (short)iVar5;
  }
  return;
}


// ===== mti_clutter_removal_chirp0 @ 0800dc8c =====

/* WARNING: Restarted to delay deadcode elimination for space: ram */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* Name: high confidence. Same IIR, state 0x20000fdc, chirp 0, k=3, no output on first call; caller
   0800b80c */

void mti_clutter_removal_chirp0(int param_1,sbyte param_2,char param_3)

{
  byte bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  
  if (param_3 != '\0') {
    DAT_200010df = '\0';
  }
  if (DAT_200010df == '\0') {
    DAT_200010df = '\x01';
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
      *(float *)(&DAT_20000fdc + (uint)bVar1 * 8) = fVar2;
      fVar2 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
      *(float *)(&DAT_20000fe0 + (uint)bVar1 * 8) = fVar2;
    }
    __aeabi_memclr(&DAT_20000e5c,0x40);
  }
  else {
    for (bVar1 = 0; bVar1 < 0x10; bVar1 = bVar1 + 1) {
      DAT_20001478 = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4));
      DAT_2000147c = __aeabi_i2f((int)*(short *)(param_1 + (uint)bVar1 * 4 + 2));
      fVar2 = DAT_20001478;
      fVar3 = __aeabi_i2f(1 << param_2);
      fVar2 = __aeabi_fdiv(fVar2,fVar3);
      fVar4 = __aeabi_i2f((1 << param_2) + -1);
      fVar4 = __aeabi_fmul(fVar4,*(float *)(&DAT_20000fdc + (uint)bVar1 * 8));
      fVar3 = __aeabi_fdiv(fVar4,fVar3);
      fVar2 = __aeabi_fadd(fVar2,fVar3);
      *(float *)(&DAT_20000fdc + (uint)bVar1 * 8) = fVar2;
      fVar2 = DAT_2000147c;
      fVar3 = __aeabi_i2f(1 << param_2);
      fVar2 = __aeabi_fdiv(fVar2,fVar3);
      fVar4 = __aeabi_i2f((1 << param_2) + -1);
      fVar4 = __aeabi_fmul(fVar4,*(float *)(&DAT_20000fe0 + (uint)bVar1 * 8));
      fVar3 = __aeabi_fdiv(fVar4,fVar3);
      fVar2 = __aeabi_fadd(fVar2,fVar3);
      *(float *)(&DAT_20000fe0 + (uint)bVar1 * 8) = fVar2;
      fVar2 = __aeabi_fsub(DAT_20001478,*(float *)(&DAT_20000fdc + (uint)bVar1 * 8));
      iVar5 = __aeabi_f2iz(fVar2);
      *(short *)(&DAT_20000e5c + (uint)bVar1 * 4) = (short)iVar5;
      fVar2 = __aeabi_fsub(DAT_2000147c,*(float *)(&DAT_20000fe0 + (uint)bVar1 * 8));
      iVar5 = __aeabi_f2iz(fVar2);
      *(short *)(&DAT_20000e5e + (uint)bVar1 * 4) = (short)iVar5;
    }
  }
  return;
}


// ===== fputc @ 0800de80 =====

/* Name: high confidence. HAL_UART_Transmit(&huart, &ch, 1, 0xffff), returns ch; passed to printf
   core */

undefined4 fputc(undefined4 param_1)

{
  undefined4 local_c;
  
  local_c = param_1;
  hal_uart_transmit(&DAT_20000d8c,&local_c,1,0xffff);
  return local_c;
}


// ===== uart_rx_block_get @ 0800dea4 =====

/* Name: medium confidence. Returns g_rx_err_flag; USART_IRQHandler reads DR and drops byte when set
    */

undefined1 uart_rx_block_get(void)

{
  return g_rx_err_flag;
}


// ===== app_main @ 0800deac =====

/* Name: high confidence. Called after vector copy to RAM: init, config_init, radar reg load,
   forever poll loop */

void app_main(void)

{
  board_init();
  config_init();
  build_radar_reg_init_table(DAT_20001480);
  radar_write_init_regs();
  radar_stream_init();
  do {
    radar_dma_process_ready_halves();
    uart_rx_poll();
    low_power_stop_between_frames();
  } while( true );
}


// ===== uart_rx_copy_to_work_buf @ 0800dee0 =====

/* Name: high confidence. memcpy to g_rx_work_buf, store length DAT_20001264 (cmd_parse input) */

void uart_rx_copy_to_work_buf(undefined *param_1,uint param_2)

{
  memcpy(&g_rx_work_buf,param_1,param_2);
  DAT_20001264 = param_2;
  return;
}


// ===== radar_reg_read_via_fn @ 0800df04 =====

void radar_reg_read_via_fn(undefined1 param_1,undefined1 param_2,undefined4 param_3)

{
  (*DAT_20001644)(param_1,param_2,param_3);
  return;
}


// ===== radar_reg_write_via_fn @ 0800df38 =====

void radar_reg_write_via_fn(uint param_1,uint param_2,uint param_3)

{
  (*g_radar_reg_fns)(param_1 & 0xff,param_2 & 0xff,param_3 & 0xffff,param_3,param_1,param_2,param_3)
  ;
  return;
}


// ===== config_mode_set @ 0800df7c =====

/* Name: high confidence. DAT_200010e0 (config mode flag) = 1; caller 080065d4 (enable config) */

void config_mode_set(void)

{
  DAT_200010e0 = 1;
  return;
}


// ===== uart_rx_block_set @ 0800df88 =====

/* Name: medium confidence. g_rx_err_flag=1 (RX bytes then dropped by USART IRQ); caller 08007f88 */

void uart_rx_block_set(void)

{
  g_rx_err_flag = 1;
  return;
}


// ===== uart_rx_take_frame @ 0800df94 =====

/* Name: high confidence. If g_rx_idle_flag: uart_rx_swap_buffer, copy frame to work buf, clear flag
    */

void uart_rx_take_frame(void)

{
  if (g_rx_idle_flag == 1) {
    DAT_20001700 = uart_rx_swap_buffer();
    uart_rx_copy_to_work_buf(DAT_20001704,DAT_20001700);
    g_rx_idle_flag = 0;
  }
  return;
}


// ===== uart_send @ 0800dfd0 =====

/* Name: high confidence. HAL_UART_Transmit(&huart, buf, len, 1000); callers config_init, ack/report
   senders */

void uart_send(undefined4 param_1,uint param_2)

{
  hal_uart_transmit(&DAT_20000d8c,param_1,param_2 & 0xffff,1000,param_2);
  return;
}


// ===== load_active_thresholds_for_mode @ 0800e000 =====

/* Name: high confidence. Copies one of 4 threshold rows to g_active_thresholds, near gates -6/-5 dB
   if 0x200014de<3 */

void load_active_thresholds_for_mode(byte param_1)

{
  byte bVar1;
  
  if ((param_1 & 0xf) == 0) {
    memcpy(g_active_thresholds,&g_work_config,0x10);
    DAT_20000c09 = 0;
  }
  else if ((param_1 & 0xf) == 1) {
    memcpy(g_active_thresholds,&DAT_200014ac,0x10);
    if (DAT_200014de < 3) {
      for (bVar1 = 0; bVar1 < 6; bVar1 = bVar1 + 1) {
        g_active_thresholds[bVar1] = g_active_thresholds[bVar1] - 6;
      }
    }
  }
  else if ((param_1 & 0xf) == 2) {
    memcpy(g_active_thresholds,&DAT_200014bc,0x10);
    if (DAT_200014de < 3) {
      for (bVar1 = 0; bVar1 < 6; bVar1 = bVar1 + 1) {
        g_active_thresholds[bVar1] = g_active_thresholds[bVar1] - 5;
      }
    }
  }
  else {
    memcpy(g_active_thresholds,&DAT_200014cc,0x10);
    if (DAT_200014de < 3) {
      for (bVar1 = 0; bVar1 < 6; bVar1 = bVar1 + 1) {
        g_active_thresholds[bVar1] = g_active_thresholds[bVar1] - 5;
      }
    }
  }
  return;
}


// ===== seconds_to_frames @ 0800e154 =====

/* Name: medium confidence. n*float -> int, 0 stays 0, minimum 1; used with tenths_to_float for hold
   counter */

short seconds_to_frames(byte param_1,float param_2)

{
  float fVar1;
  int iVar2;
  short local_c;
  
  if (param_1 == 0) {
    local_c = 0;
  }
  else {
    fVar1 = __aeabi_i2f((uint)param_1);
    fVar1 = __aeabi_fmul(fVar1,param_2);
    iVar2 = __aeabi_f2iz(fVar1);
    local_c = (short)iVar2;
    if (local_c == 0) {
      local_c = 1;
    }
  }
  return local_c;
}


// ===== radar_write_init_regs @ 0800e1b0 =====

/* Name: high confidence. HAL_SPI_Transmit(&g_spi_ctx, 0x200006cc, count*3, 5000): {reg,hi,lo} table
   to ICL1112 */

void radar_write_init_regs(void)

{
  hal_spi_transmit(&g_spi_ctx,&DAT_200006cc,(uint)DAT_2000164a * 3,5000);
  return;
}


