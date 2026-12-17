/* @080000c0 boot_usb_pcd_init OK */

int __stdcall_softfp boot_usb_pcd_init(L434_PCD *pcd)

{
  uint uVar1;
  
  uVar1 = 0;
  if (pcd == (L434_PCD *)0x0) {
    return 1;
  }
  if (pcd->state == 0) {
    pcd->lock = 0;
    boot_usb_enable_clock_and_irq(pcd);
  }
  pcd->state = 3;
  for (; uVar1 < pcd->endpoint_count; uVar1 = uVar1 + 1) {
    pcd->in_ep[uVar1].is_in = 1;
    pcd->in_ep[uVar1].number = (byte)uVar1;
    pcd->in_ep[uVar1].type = 0;
    pcd->in_ep[uVar1].max_packet = 0;
    pcd->in_ep[uVar1].buffer = (byte *)0x0;
    pcd->in_ep[uVar1].remaining = 0;
  }
  for (uVar1 = 0; uVar1 < pcd->endpoint_count; uVar1 = uVar1 + 1) {
    pcd->out_ep[uVar1].is_in = 0;
    pcd->out_ep[uVar1].number = (byte)uVar1;
    pcd->out_ep[uVar1].type = 0;
    pcd->out_ep[uVar1].max_packet = 0;
    pcd->out_ep[uVar1].buffer = (byte *)0x0;
    pcd->out_ep[uVar1].remaining = 0;
  }
  pcd->usb->CNTR = 1;
  pcd->usb->CNTR = 0;
  pcd->usb->ISTR = 0;
  pcd->usb->BTABLE = 0;
  pcd->usb->CNTR = 0xbf00;
  pcd->pending_address = 0;
  pcd->state = 1;
  if (pcd->enable_lpm == 1) {
    boot_usb_enable_lpm(pcd);
  }
  if (pcd->enable_bcd == 1) {
    boot_usb_enable_battery_charging_detection(pcd);
  }
  return 0;
}


/* @08000186 boot_usb_pcd_deinit OK */

int __stdcall_softfp boot_usb_pcd_deinit(L434_PCD *pcd)

{
  if (pcd == (L434_PCD *)0x0) {
    return 1;
  }
  pcd->state = 3;
  boot_usb_pcd_stop(pcd);
  boot_usb_pcd_msp_deinit(pcd);
  pcd->state = 0;
  return 0;
}


/* @080001ac boot_usb_pcd_start OK */

int __stdcall_softfp boot_usb_pcd_start(L434_PCD *pcd)

{
  pcd->usb->BCDR = pcd->usb->BCDR | 0x8000;
  return 0;
}


/* @080001c0 boot_usb_pcd_stop OK */

int __stdcall_softfp boot_usb_pcd_stop(L434_PCD *pcd)

{
  int iVar1;
  uint *puVar2;
  
  puVar2 = &pcd->lock;
  if (*puVar2 == 1) {
    iVar1 = 2;
  }
  else {
    *puVar2 = 1;
    pcd->usb->CNTR = 1;
    pcd->usb->ISTR = 0;
    pcd->usb->CNTR = 3;
    *puVar2 = 0;
    iVar1 = 0;
  }
  return iVar1;
}


/* @080001f6 boot_usb_pcd_irq OK */

void __stdcall_softfp boot_usb_pcd_irq(L434_PCD *pcd)

{
  L434_USB_Regs *pLVar1;
  
  if ((int)((uint)pcd->usb->ISTR << 0x10) < 0) {
    boot_usb_pcd_transfer_irq(pcd);
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x15) < 0) {
    pLVar1->ISTR = (ushort)DAT_08000390 & pLVar1->ISTR;
    boot_usb_reset_callback(pcd);
    boot_usb_pcd_set_address(pcd,0);
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x11) < 0) {
    pLVar1->ISTR = (ushort)DAT_08000394 & pLVar1->ISTR;
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x12) < 0) {
    pLVar1->ISTR = (ushort)DAT_08000398 & pLVar1->ISTR;
  }
  pLVar1 = pcd->usb;
  if ((pLVar1->ISTR & 0x1000) != 0) {
    pLVar1->CNTR = (ushort)DAT_0800039c & pLVar1->CNTR;
    pcd->usb->CNTR = 0xbf00;
    if (pcd->enable_lpm == 1) {
      pLVar1 = pcd->usb;
      pcd->lpm_active = 1;
      pcd->lpm_state = 0;
      pLVar1->LPMCSR = pLVar1->LPMCSR | 1;
      pLVar1->LPMCSR = pLVar1->LPMCSR | 2;
    }
    boot_usb_resume_callback(pcd);
    pcd->usb->ISTR = (ushort)DAT_080003a0 & pcd->usb->ISTR;
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x14) < 0) {
    pLVar1->ISTR = (ushort)DAT_080003a4 & pLVar1->ISTR;
    pcd->usb->CNTR = pcd->usb->CNTR | 8;
    pcd->usb->CNTR = pcd->usb->CNTR | 4;
    if ((pcd->usb->ISTR & 0x1000) == 0) {
      boot_usb_suspend_callback(pcd);
    }
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x18) < 0) {
    pLVar1->ISTR = (ushort)DAT_080003a8 & pLVar1->ISTR;
    if (pcd->lpm_state == 0) {
      pcd->usb->CNTR = pcd->usb->CNTR | 4;
      pcd->usb->CNTR = pcd->usb->CNTR | 8;
      pcd->lpm_state = 1;
      pcd->besl = (int)(uint)pcd->usb->LPMCSR >> 2 & 0x3c;
      boot_usb_lpm_hook_noop();
    }
    else {
      boot_usb_suspend_callback(pcd);
    }
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x16) < 0) {
    pLVar1->ISTR = (ushort)DAT_080003ac & pLVar1->ISTR;
    boot_usb_sof_callback(pcd);
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x17) < 0) {
    pLVar1->ISTR = (ushort)DAT_080003b0 & pLVar1->ISTR;
  }
  return;
}


/* @080003b4 boot_usb_pcd_set_address OK */

int __stdcall_softfp boot_usb_pcd_set_address(L434_PCD *pcd,uint address)

{
  uint *puVar1;
  
  puVar1 = &pcd->lock;
  if (*puVar1 == 1) {
    return 2;
  }
  *puVar1 = 1;
  if (address == 0) {
    pcd->usb->DADDR = 0x80;
  }
  else {
    pcd->pending_address = (byte)address;
  }
  *puVar1 = 0;
  return 0;
}


/* @080003e0 boot_usb_pcd_open_ep OK */

int __stdcall_softfp boot_usb_pcd_open_ep(L434_PCD *pcd,uint ep,uint max_packet,uint type)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  ushort *puVar6;
  L434_USB_Endpoint *pLVar7;
  L434_USB_Regs *pLVar8;
  uint uVar9;
  uint uVar10;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar7 = pcd->in_ep;
  }
  else {
    pLVar7 = pcd->out_ep;
  }
  pLVar7 = pLVar7 + (ep & 0x7f);
  pLVar7->number = (byte)ep & 0x7f;
  pLVar7->is_in = (byte)(ep >> 7);
  pLVar7->max_packet = max_packet;
  pLVar7->type = (byte)type;
  if (pcd->lock == 1) {
    iVar5 = 2;
  }
  else {
    pcd->lock = 1;
    bVar1 = pLVar7->type;
    uVar2 = (ushort)DAT_0800069c;
    if (bVar1 == 0) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6 | 0x200;
    }
    else if (bVar1 == 2) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6;
    }
    else if (bVar1 < 2) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6 | 0x400;
    }
    else if (bVar1 == 3) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6 | 0x600;
    }
    uVar9 = DAT_080006a0;
    puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
    uVar4 = (ushort)DAT_080006a4;
    uVar3 = (ushort)DAT_080006a0;
    *puVar6 = *puVar6 & uVar4 | (ushort)pLVar7->number | uVar3;
    pLVar8 = pcd->usb;
    uVar2 = (ushort)DAT_080006a8;
    if (pLVar7->double_buffer == 0) {
      iVar5 = (uint)pLVar7->number * 8;
      uVar2 = uVar2 & pLVar7->pma;
      if (pLVar7->is_in == 0) {
        *(ushort *)((int)&pLVar8->EP0R + (uVar9 >> 5) + (uint)pLVar8->BTABLE + iVar5) = uVar2;
        puVar6 = (ushort *)
                 ((int)&pcd->usb->EP0R +
                 DAT_08000820 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8);
        uVar9 = pLVar7->max_packet;
        if (uVar9 < 0x3f) {
          uVar10 = uVar9 >> 1;
          if ((int)(uVar9 << 0x1f) < 0) {
            uVar10 = uVar10 + 1;
          }
          *puVar6 = (ushort)(uVar10 << 10);
        }
        else {
          uVar10 = uVar9 >> 5;
          if ((uVar9 & 0x1f) == 0) {
            uVar10 = uVar10 - 1;
          }
          *puVar6 = (ushort)(uVar10 << 10) | 0x8000;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        if ((int)((uint)*puVar6 << 0x11) < 0) {
          *puVar6 = (ushort)DAT_08000824 | uVar4 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_08000828 & *puVar6 ^ 0x3000;
      }
      else {
        *(ushort *)((int)&pLVar8[0xb].EP3R + (uint)pLVar8->BTABLE + iVar5) = uVar2;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = (ushort)DAT_080006ac | uVar4 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_080006b0 & *puVar6 ^ 0x20;
      }
    }
    else {
      (&pLVar8->EP0R)[(uint)pLVar7->number * 2] =
           (ushort)DAT_0800082c | (&pLVar8->EP0R)[(uint)pLVar7->number * 2] & uVar4;
      *(ushort *)((int)&pcd->usb[0xb].EP3R + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           pLVar7->pma0 & uVar2;
      *(ushort *)
       ((int)&pcd->usb->EP0R + (uVar9 >> 5) + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           uVar2 & pLVar7->pma1;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      if (pLVar7->is_in == 0) {
        if ((*puVar6 & 0x4000) != 0) {
          *puVar6 = (ushort)DAT_08000824 | *puVar6 & uVar4;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        uVar2 = (ushort)DAT_080006ac;
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = *puVar6 & uVar4 | uVar2;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar2 | uVar4 & *puVar6;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = (ushort)DAT_08000828 & *puVar6 ^ 0x3000 | uVar3;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_080006b0 & *puVar6;
      }
      else {
        if ((*puVar6 & 0x4000) != 0) {
          *puVar6 = (ushort)DAT_08000824 | *puVar6 & uVar4;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = (ushort)DAT_080006ac | *puVar6 & uVar4;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = (ushort)DAT_08000824 | uVar4 & *puVar6;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = (ushort)DAT_080006b0 & *puVar6 | uVar3;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_08000828 & *puVar6;
      }
    }
    pcd->lock = 0;
    iVar5 = 0;
  }
  return iVar5;
}


/* @080006b4 boot_usb_pcd_close_ep OK */

int __stdcall_softfp boot_usb_pcd_close_ep(L434_PCD *pcd,uint ep)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  uint *puVar4;
  L434_USB_Endpoint *pLVar5;
  ushort *puVar6;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar5 = pcd->in_ep;
  }
  else {
    pLVar5 = pcd->out_ep;
  }
  pLVar5 = pLVar5 + (ep & 0x7f);
  pLVar5->number = (byte)ep & 0x7f;
  pLVar5->is_in = (byte)(ep >> 7);
  puVar4 = &pcd->lock;
  if (*puVar4 == 1) {
    iVar3 = 2;
  }
  else {
    *puVar4 = 1;
    puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
    uVar1 = (ushort)DAT_08000824;
    uVar2 = (ushort)DAT_08000970;
    if (pLVar5->double_buffer == 0) {
      if (pLVar5->is_in == 0) {
        if ((int)((uint)*puVar6 << 0x11) < 0) {
          *puVar6 = uVar1 | uVar2 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
        *puVar6 = (ushort)DAT_0800097c | (ushort)DAT_08000828 & *puVar6;
      }
      else {
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = (ushort)DAT_08000974 | uVar2 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
        *puVar6 = (ushort)DAT_0800097c | (ushort)DAT_08000978 & *puVar6;
      }
    }
    else if (pLVar5->is_in == 0) {
      if ((*puVar6 & 0x4000) != 0) {
        *puVar6 = uVar1 | *puVar6 & uVar2;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      uVar1 = (ushort)DAT_08000974;
      if ((int)((uint)*puVar6 << 0x19) < 0) {
        *puVar6 = *puVar6 & uVar2 | uVar1;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = uVar1 | uVar2 & *puVar6;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      uVar2 = (ushort)DAT_0800097c;
      *puVar6 = (ushort)DAT_08000828 & *puVar6 | uVar2;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = uVar2 | (ushort)DAT_08000978 & *puVar6;
    }
    else {
      if ((*puVar6 & 0x4000) != 0) {
        *puVar6 = uVar1 | *puVar6 & uVar2;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      if ((int)((uint)*puVar6 << 0x19) < 0) {
        *puVar6 = (ushort)DAT_08000974 | *puVar6 & uVar2;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = (ushort)DAT_08000824 | uVar2 & *puVar6;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      uVar2 = (ushort)DAT_0800097c;
      *puVar6 = (ushort)DAT_08000978 & *puVar6 | uVar2;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = uVar2 | (ushort)DAT_08000828 & *puVar6;
    }
    iVar3 = 0;
    *puVar4 = 0;
  }
  return iVar3;
}


/* @08000830 boot_usb_pcd_receive OK */

int __stdcall_softfp boot_usb_pcd_receive(L434_PCD *pcd,uint ep,byte *buffer,uint size)

{
  byte bVar1;
  uint uVar2;
  ushort *puVar3;
  uint uVar4;
  uint uVar5;
  L434_USB_Endpoint *pLVar6;
  uint uVar7;
  
  uVar5 = ep & 0x7f;
  pLVar6 = pcd->out_ep + uVar5;
  pcd->out_ep[uVar5].buffer = buffer;
  pcd->out_ep[uVar5].remaining = size;
  pcd->out_ep[uVar5].transferred = 0;
  pcd->out_ep[uVar5].is_in = 0;
  uVar7 = ep & 0x7f;
  pLVar6->number = (byte)uVar7;
  uVar4 = pcd->out_ep[uVar5].remaining;
  uVar2 = pcd->out_ep[uVar5].max_packet;
  if (uVar2 < uVar4) {
    pcd->out_ep[uVar5].remaining = uVar4 - uVar2;
    uVar4 = uVar2;
  }
  else {
    pcd->out_ep[uVar5].remaining = 0;
  }
  if (pcd->out_ep[uVar5].double_buffer == 0) {
    puVar3 = (ushort *)((int)&pcd->usb->EP0R + DAT_08000b14 + (uint)pcd->usb->BTABLE + uVar7 * 8);
    if (uVar4 < 0x3f) {
      uVar2 = uVar4 >> 1;
      if ((int)(uVar4 << 0x1f) < 0) {
        uVar2 = uVar2 + 1;
      }
      *puVar3 = (ushort)(uVar2 << 10);
    }
    else {
      uVar2 = uVar4 >> 5;
      if ((uVar4 & 0x1f) == 0) {
        uVar2 = uVar2 - 1;
      }
      *puVar3 = (ushort)(uVar2 << 10) | 0x8000;
    }
  }
  else {
    bVar1 = pcd->out_ep[uVar5].is_in;
    if (bVar1 == 0) {
      puVar3 = (ushort *)((int)&pcd->usb->EP0R + DAT_08000b18 + (uint)pcd->usb->BTABLE + uVar7 * 8);
      if (uVar4 < 0x3f) {
        uVar2 = uVar4 >> 1;
        if ((int)(uVar4 << 0x1f) < 0) {
          uVar2 = uVar2 + 1;
        }
        *puVar3 = (ushort)(uVar2 << 10);
      }
      else {
        uVar2 = uVar4 >> 5;
        if ((uVar4 & 0x1f) == 0) {
          uVar2 = uVar2 - 1;
        }
        *puVar3 = (ushort)(uVar2 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(short *)((int)&pcd->usb->EP0R + DAT_08000b18 + (uint)pcd->usb->BTABLE + uVar7 * 8) =
           (short)uVar4;
    }
    bVar1 = pcd->out_ep[uVar5].is_in;
    if (bVar1 == 0) {
      puVar3 = (ushort *)
               ((int)&pcd->usb->EP0R +
               DAT_08000b14 + (uint)pcd->usb->BTABLE + (uint)pLVar6->number * 8);
      if (uVar4 < 0x3f) {
        uVar2 = uVar4 >> 1;
        if ((int)(uVar4 << 0x1f) < 0) {
          uVar2 = uVar2 + 1;
        }
        *puVar3 = (ushort)(uVar2 << 10);
      }
      else {
        uVar2 = uVar4 >> 5;
        if ((uVar4 & 0x1f) == 0) {
          uVar2 = uVar2 - 1;
        }
        *puVar3 = (ushort)(uVar2 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(short *)((int)&pcd->usb->EP0R +
                DAT_08000b14 + (uint)pcd->usb->BTABLE + (uint)pLVar6->number * 8) = (short)uVar4;
    }
  }
  puVar3 = &pcd->usb->EP0R + (uint)pLVar6->number * 2;
  *puVar3 = (ushort)DAT_0800097c | (ushort)DAT_08000bb0 & *puVar3 ^ 0x3000;
  return 0;
}


/* @08000980 boot_usb_pcd_rx_count OK */

uint __stdcall_softfp boot_usb_pcd_rx_count(L434_PCD *pcd,uint ep)

{
  return pcd->out_ep[ep & 0x7f].transferred & 0xffff;
}


/* @08000996 boot_usb_pcd_transmit OK */

int __stdcall_softfp boot_usb_pcd_transmit(L434_PCD *pcd,uint ep,byte *buffer,uint size)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  uint uVar4;
  uint uVar5;
  ushort *puVar6;
  L434_USB_Endpoint *pLVar7;
  uint uVar8;
  
  uVar4 = ep & 0x7f;
  pLVar7 = pcd->in_ep + uVar4;
  pcd->in_ep[uVar4].buffer = buffer;
  pcd->in_ep[uVar4].remaining = size;
  pcd->in_ep[uVar4].transferred = 0;
  pcd->in_ep[uVar4].is_in = 1;
  pLVar7->number = (byte)ep & 0x7f;
  uVar5 = pcd->in_ep[uVar4].remaining;
  uVar8 = pcd->in_ep[uVar4].max_packet;
  if (uVar8 < uVar5) {
    pcd->in_ep[uVar4].remaining = uVar5 - uVar8;
    uVar5 = uVar8;
  }
  else {
    pcd->in_ep[uVar4].remaining = 0;
  }
  uVar3 = (undefined2)uVar5;
  if (pcd->in_ep[uVar4].double_buffer == 0) {
    boot_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar4].buffer,(uint)pcd->in_ep[uVar4].pma,
                       uVar5 & 0xffff);
    *(undefined2 *)
     ((int)&pcd->usb->EP0R + DAT_08000b18 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
         uVar3;
  }
  else {
    bVar1 = pcd->in_ep[uVar4].is_in;
    if (bVar1 == 0) {
      puVar6 = (ushort *)
               ((int)&pcd->usb->EP0R +
               DAT_08000b18 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8);
      if (uVar5 < 0x3f) {
        uVar8 = uVar5 >> 1;
        if ((uVar5 & 1) != 0) {
          uVar8 = uVar8 + 1;
        }
        *puVar6 = (ushort)(uVar8 << 10);
      }
      else {
        uVar8 = uVar5 >> 5;
        if ((uVar5 & 0x1f) == 0) {
          uVar8 = uVar8 - 1;
        }
        *puVar6 = (ushort)(uVar8 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(undefined2 *)
       ((int)&pcd->usb->EP0R + DAT_08000b18 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           uVar3;
    }
    bVar1 = pcd->in_ep[uVar4].is_in;
    if (bVar1 == 0) {
      puVar6 = (ushort *)
               ((int)&pcd->usb->EP0R +
               DAT_08000b14 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8);
      if (uVar5 < 0x3f) {
        uVar8 = uVar5 >> 1;
        if ((uVar5 & 1) != 0) {
          uVar8 = uVar8 + 1;
        }
        *puVar6 = (ushort)(uVar8 << 10);
      }
      else {
        uVar8 = uVar5 >> 5;
        if ((uVar5 & 0x1f) == 0) {
          uVar8 = uVar8 - 1;
        }
        *puVar6 = (ushort)(uVar8 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(undefined2 *)
       ((int)&pcd->usb->EP0R + DAT_08000b14 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           uVar3;
    }
    if ((int)((uint)(&pcd->usb->EP0R)[(uint)pLVar7->number * 2] << 0x19) < 0) {
      uVar2 = pcd->in_ep[uVar4].pma1;
    }
    else {
      uVar2 = pcd->in_ep[uVar4].pma0;
    }
    boot_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar4].buffer,(uint)uVar2,uVar5 & 0xffff);
    bVar1 = pcd->in_ep[uVar4].is_in;
    if (bVar1 == 0) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = (ushort)DAT_08000c78 | (ushort)DAT_08000c74 & *puVar6;
    }
    else if (bVar1 == 1) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = (ushort)DAT_08000c7c | (ushort)DAT_08000c74 & *puVar6;
    }
  }
  puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
  *puVar6 = (ushort)DAT_08000c84 | (ushort)DAT_08000c80 & *puVar6 ^ 0x30;
  return 0;
}


/* @08000b1c boot_usb_pcd_set_stall OK */

int __stdcall_softfp boot_usb_pcd_set_stall(L434_PCD *pcd,uint ep)

{
  ushort uVar1;
  int iVar2;
  ushort *puVar3;
  uint *puVar4;
  L434_USB_Endpoint *pLVar5;
  
  puVar4 = &pcd->lock;
  if (*puVar4 == 1) {
    iVar2 = 2;
  }
  else {
    *puVar4 = 1;
    if ((int)(ep << 0x18) < 0) {
      pLVar5 = pcd->in_ep + (ep & 0x7f);
    }
    else {
      pLVar5 = pcd->out_ep + ep;
    }
    pLVar5->stalled = 1;
    pLVar5->number = (byte)ep & 0x7f;
    pLVar5->is_in = (byte)(ep >> 7);
    puVar3 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
    uVar1 = (ushort)DAT_08000c84;
    if (pLVar5->number == 0) {
      *puVar3 = uVar1 | (ushort)(DAT_08000c84 >> 3) ^ (ushort)DAT_08000c88 & *puVar3;
    }
    else if (pLVar5->is_in == 0) {
      *puVar3 = uVar1 | (ushort)DAT_08000c8c & *puVar3 ^ 0x1000;
    }
    else {
      *puVar3 = uVar1 | (ushort)DAT_08000c80 & *puVar3 ^ 0x10;
    }
    iVar2 = 0;
    *puVar4 = 0;
  }
  return iVar2;
}


/* @08000bb4 boot_usb_pcd_clear_stall OK */

int __stdcall_softfp boot_usb_pcd_clear_stall(L434_PCD *pcd,uint ep)

{
  int iVar1;
  uint *puVar2;
  ushort *puVar3;
  L434_USB_Endpoint *pLVar4;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar4 = pcd->in_ep + (ep & 0x7f);
  }
  else {
    pLVar4 = pcd->out_ep + ep;
  }
  pLVar4->stalled = 0;
  pLVar4->number = (byte)ep & 0x7f;
  pLVar4->is_in = (byte)(ep >> 7);
  puVar2 = &pcd->lock;
  if (*puVar2 == 1) {
    iVar1 = 2;
  }
  else {
    *puVar2 = 1;
    puVar3 = &pcd->usb->EP0R + (uint)pLVar4->number * 2;
    if (pLVar4->is_in == 0) {
      if ((int)((uint)*puVar3 << 0x11) < 0) {
        *puVar3 = (ushort)DAT_08000c7c | (ushort)DAT_08000c74 & *puVar3;
      }
      puVar3 = &pcd->usb->EP0R + (uint)pLVar4->number * 2;
      *puVar3 = (ushort)DAT_08000c84 | (ushort)DAT_08000c8c & *puVar3 ^ 0x3000;
    }
    else {
      if ((int)((uint)*puVar3 << 0x19) < 0) {
        *puVar3 = (ushort)DAT_08000c78 | (ushort)DAT_08000c74 & *puVar3;
      }
      puVar3 = &pcd->usb->EP0R + (uint)pLVar4->number * 2;
      *puVar3 = (ushort)DAT_08000c84 | (ushort)DAT_08000c80 & *puVar3 ^ 0x30;
    }
    *puVar2 = 0;
    iVar1 = 0;
  }
  return iVar1;
}


/* @08000c6e boot_usb_pcd_flush_stub OK */

int __stdcall_softfp boot_usb_pcd_flush_stub(L434_PCD *pcd,uint ep)

{
  return 0;
}


/* @08000c90 boot_usb_write_pma OK */

void __stdcall_softfp boot_usb_write_pma(byte *usb,byte *src,uint offset,uint size)

{
  byte *pbVar1;
  uint uVar2;
  
  pbVar1 = usb + offset + 0x400;
  for (uVar2 = size + 1 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined2 *)pbVar1 = *(undefined2 *)src;
    pbVar1 = pbVar1 + 2;
    src = src + 2;
  }
  return;
}


/* @08000cb6 boot_usb_read_pma OK */

void __stdcall_softfp boot_usb_read_pma(byte *usb,byte *dst,uint offset,uint size)

{
  byte *pbVar1;
  uint uVar2;
  
  pbVar1 = usb + offset + 0x400;
  for (uVar2 = size + 1 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined2 *)dst = *(undefined2 *)pbVar1;
    pbVar1 = pbVar1 + 2;
    dst = dst + 2;
  }
  return;
}


/* @08000cd2 boot_usb_pcd_transfer_irq OK */

void __stdcall_softfp boot_usb_pcd_transfer_irq(L434_PCD *pcd)

{
  ushort uVar1;
  ushort uVar2;
  L434_USB_Regs *pLVar3;
  ushort *puVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  uint size;
  L434_USB_Endpoint *pLVar8;
  uint uVar9;
  
  while( true ) {
    pLVar3 = pcd->usb;
    uVar2 = pLVar3->ISTR;
    if ((uVar2 & 0x8000) == 0) break;
    uVar9 = uVar2 & 0xf;
    if ((uVar2 & 0xf) == 0) {
      uVar1 = pLVar3->EP0R;
      if ((int)((uint)uVar2 << 0x1b) < 0) {
        if ((int)((uint)uVar1 << 0x14) < 0) {
          uVar9 = *(ushort *)
                   ((int)&pLVar3->EP0R +
                   DAT_08001004 + (uint)pLVar3->BTABLE + (uint)pcd->out_ep[0].number * 8) & 0x3ff;
          pcd->out_ep[0].transferred = uVar9;
          boot_usb_read_pma((byte *)pcd->usb,pcd->setup_packet,(uint)pcd->out_ep[0].pma,uVar9);
          pcd->usb->EP0R = (ushort)DAT_08001008 & pcd->usb->EP0R;
          boot_usb_setup_callback(pcd);
        }
        else if ((uVar1 & 0x8000) != 0) {
          pLVar3->EP0R = (ushort)DAT_08001008 & pLVar3->EP0R;
          iVar6 = DAT_08001004;
          uVar2 = *(ushort *)
                   ((int)&pcd->usb->EP0R +
                   DAT_08001004 + (uint)pcd->usb->BTABLE + (uint)pcd->out_ep[0].number * 8);
          uVar9 = uVar2 & 0x3ff;
          pcd->out_ep[0].transferred = uVar9;
          if ((uVar2 & 0x3ff) != 0) {
            boot_usb_read_pma((byte *)pcd->usb,pcd->out_ep[0].buffer,(uint)pcd->out_ep[0].pma,uVar9)
            ;
            pcd->out_ep[0].buffer = pcd->out_ep[0].buffer + pcd->out_ep[0].transferred;
          }
          boot_usb_out_callback(pcd,0);
          puVar4 = (ushort *)((int)&pcd->usb->EP0R + iVar6 + (uint)pcd->usb->BTABLE);
          uVar9 = pcd->out_ep[0].max_packet;
          if (uVar9 < 0x3f) {
            uVar5 = uVar9 >> 1;
            if ((int)(uVar9 << 0x1f) < 0) {
              uVar5 = uVar5 + 1;
            }
            *puVar4 = (ushort)(uVar5 << 10);
          }
          else {
            uVar5 = uVar9 >> 5;
            if ((uVar9 & 0x1f) == 0) {
              uVar5 = uVar5 - 1;
            }
            *puVar4 = (ushort)(uVar5 << 10) | 0x8000;
          }
          pcd->usb->EP0R = (ushort)DAT_08001010 | (ushort)DAT_0800100c & pcd->usb->EP0R ^ 0x3000;
        }
      }
      else {
        pLVar3->EP0R = (ushort)DAT_08000ffc & uVar1;
        uVar9 = *(ushort *)
                 ((int)&pcd->usb->EP0R +
                 DAT_08001000 + (uint)pcd->usb->BTABLE + (uint)pcd->in_ep[0].number * 8) & 0x3ff;
        pcd->in_ep[0].transferred = uVar9;
        pcd->in_ep[0].buffer = pcd->in_ep[0].buffer + uVar9;
        boot_usb_in_callback(pcd,0);
        if ((pcd->pending_address != 0) && (pcd->in_ep[0].remaining == 0)) {
          pcd->usb->DADDR = pcd->pending_address | 0x80;
          pcd->pending_address = 0;
        }
      }
    }
    else {
      puVar4 = &pLVar3->EP0R + uVar9 * 2;
      uVar2 = *puVar4;
      if ((uVar2 & 0x8000) != 0) {
        *puVar4 = (ushort)DAT_08001008 & *puVar4;
        pLVar8 = pcd->out_ep + uVar9;
        iVar6 = (uint)pLVar8->number * 8;
        pLVar3 = pcd->usb;
        if (pcd->out_ep[uVar9].double_buffer == 0) {
          uVar1 = *(ushort *)((int)&pLVar3->EP0R + DAT_08001004 + (uint)pLVar3->BTABLE + iVar6);
          uVar5 = uVar1 & 0x3ff;
          if ((uVar1 & 0x3ff) != 0) {
            boot_usb_read_pma((byte *)pLVar3,pcd->out_ep[uVar9].buffer,(uint)pcd->out_ep[uVar9].pma,
                              uVar5);
          }
        }
        else {
          if ((int)((uint)(&pLVar3->EP0R)[(uint)pLVar8->number * 2] << 0x11) < 0) {
            uVar1 = *(ushort *)((int)&pLVar3->EP0R + DAT_08001000 + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar1 & 0x3ff;
            if ((uVar1 & 0x3ff) != 0) {
              boot_usb_read_pma((byte *)pLVar3,pcd->out_ep[uVar9].buffer,
                                (uint)pcd->out_ep[uVar9].pma0,uVar5);
            }
          }
          else {
            uVar1 = *(ushort *)((int)&pLVar3->EP0R + DAT_08001004 + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar1 & 0x3ff;
            if ((uVar1 & 0x3ff) != 0) {
              boot_usb_read_pma((byte *)pLVar3,pcd->out_ep[uVar9].buffer,
                                (uint)pcd->out_ep[uVar9].pma1,uVar5);
            }
          }
          puVar4 = &pcd->usb->EP0R + (uint)pLVar8->number * 2;
          *puVar4 = (ushort)DAT_08001018 | (ushort)DAT_08001014 & *puVar4;
        }
        pcd->out_ep[uVar9].transferred = pcd->out_ep[uVar9].transferred + uVar5;
        pbVar7 = pcd->out_ep[uVar9].buffer + uVar5;
        pcd->out_ep[uVar9].buffer = pbVar7;
        size = pcd->out_ep[uVar9].remaining;
        if ((size == 0) || (uVar5 < pcd->out_ep[uVar9].max_packet)) {
          boot_usb_out_callback(pcd,(uint)pLVar8->number);
        }
        else {
          boot_usb_pcd_receive(pcd,(uint)pLVar8->number,pbVar7,size);
        }
      }
      if ((int)((uint)uVar2 << 0x18) < 0) {
        pLVar8 = pcd->in_ep + uVar9;
        puVar4 = &pcd->usb->EP0R + uVar9 * 2;
        *puVar4 = (ushort)DAT_08000ffc & *puVar4;
        iVar6 = (uint)pLVar8->number * 8;
        pLVar3 = pcd->usb;
        if (pcd->in_ep[uVar9].double_buffer == 0) {
          uVar2 = *(ushort *)((int)&pLVar3->EP0R + DAT_08001000 + (uint)pLVar3->BTABLE + iVar6);
          uVar5 = uVar2 & 0x3ff;
          pcd->in_ep[uVar9].transferred = uVar5;
          if ((uVar2 & 0x3ff) != 0) {
            boot_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar9].buffer,(uint)pcd->in_ep[uVar9].pma
                               ,uVar5);
          }
        }
        else {
          if ((int)((uint)(&pLVar3->EP0R)[(uint)pLVar8->number * 2] << 0x19) < 0) {
            uVar2 = *(ushort *)((int)&pLVar3->EP0R + DAT_08001000 + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar2 & 0x3ff;
            pcd->in_ep[uVar9].transferred = uVar5;
            if ((uVar2 & 0x3ff) != 0) {
              boot_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar9].buffer,
                                 (uint)pcd->in_ep[uVar9].pma0,uVar5);
            }
          }
          else {
            uVar2 = *(ushort *)((int)&pLVar3->EP0R + DAT_08001004 + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar2 & 0x3ff;
            pcd->in_ep[uVar9].transferred = uVar5;
            if ((uVar2 & 0x3ff) != 0) {
              boot_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar9].buffer,
                                 (uint)pcd->in_ep[uVar9].pma1,uVar5);
            }
          }
          puVar4 = &pcd->usb->EP0R + (uint)pLVar8->number * 2;
          *puVar4 = (ushort)DAT_0800101c | (ushort)DAT_08001014 & *puVar4;
        }
        uVar5 = *(ushort *)
                 ((int)&pcd->usb->EP0R +
                 DAT_08001000 + (uint)pcd->usb->BTABLE + (uint)pLVar8->number * 8) & 0x3ff;
        pcd->in_ep[uVar9].transferred = uVar5;
        pbVar7 = pcd->in_ep[uVar9].buffer + uVar5;
        pcd->in_ep[uVar9].buffer = pbVar7;
        uVar9 = pcd->in_ep[uVar9].remaining;
        if (uVar9 == 0) {
          boot_usb_in_callback(pcd,(uint)pLVar8->number);
        }
        else {
          boot_usb_pcd_transmit(pcd,(uint)pLVar8->number,pbVar7,uVar9);
        }
      }
    }
  }
  return;
}


/* @08001020 boot_usb_enable_clock_and_irq OK */

void __stdcall_softfp boot_usb_enable_clock_and_irq(L434_PCD *pcd)

{
  if (pcd->usb != DAT_08001180) {
    return;
  }
  *DAT_08001184 = *DAT_08001184 | 0x800000;
  boot_hal_set_priority(0x1f,2);
  boot_hal_enable_irq(0x1f);
  return;
}


/* @0800104a boot_usb_pcd_msp_deinit OK */

void __stdcall_softfp boot_usb_pcd_msp_deinit(L434_PCD *pcd)

{
  if (pcd->usb != DAT_08001180) {
    return;
  }
  *DAT_08001184 = DAT_08001328 & *DAT_08001184;
  boot_hal_disable_irq(0x1f);
  return;
}


/* @08001068 boot_usb_setup_callback OK */

void __stdcall_softfp boot_usb_setup_callback(L434_PCD *pcd)

{
  boot_usb_setup_stage((L434_USB_DevicePrefix *)pcd->device,pcd->setup_packet);
  return;
}


/* @0800107c boot_usb_out_callback OK */

void __stdcall_softfp boot_usb_out_callback(L434_PCD *pcd,uint ep)

{
  boot_usb_out_stage((L434_USB_DevicePrefix *)pcd->device,(byte)ep,pcd->out_ep[ep].buffer);
  return;
}


/* @08001098 boot_usb_in_callback OK */

void __stdcall_softfp boot_usb_in_callback(L434_PCD *pcd,uint ep)

{
  boot_usb_in_stage((L434_USB_DevicePrefix *)pcd->device,(byte)ep,pcd->in_ep[ep].buffer);
  return;
}


/* @080010b2 boot_usb_sof_callback OK */

void __stdcall_softfp boot_usb_sof_callback(L434_PCD *pcd)

{
  boot_usb_start_of_frame((L434_USB_DevicePrefix *)pcd->device);
  return;
}


/* @080010c0 boot_usb_reset_callback OK */

void __stdcall_softfp boot_usb_reset_callback(L434_PCD *pcd)

{
  boot_usb_set_speed((L434_USB_DevicePrefix *)pcd->device,1);
  boot_usb_bus_reset((L434_USB_DevicePrefix *)pcd->device);
  return;
}


/* @080010d8 boot_usb_suspend_callback OK */

void __stdcall_softfp boot_usb_suspend_callback(L434_PCD *pcd)

{
  boot_usb_suspend((L434_USB_DevicePrefix *)pcd->device);
  if (pcd->low_power != 0) {
    *DAT_0800132c = *DAT_0800132c | 6;
  }
  return;
}


/* @080010f8 boot_usb_resume_callback OK */

void __stdcall_softfp boot_usb_resume_callback(L434_PCD *pcd)

{
  if (pcd->low_power != 0) {
    *DAT_0800132c = *DAT_0800132c & 0xfffffff9;
    boot_usb_resume_hook_noop();
  }
  boot_usb_resume((L434_USB_DevicePrefix *)pcd->device);
  return;
}


/* @0800111c boot_usb_ll_init OK */

int __stdcall_softfp boot_usb_ll_init(L434_USB_DevicePrefix *dev)

{
  L434_PCD *pcd;
  L434_PCD **ppLVar1;
  
  pcd = PTR_DAT_08001330;
  PTR_DAT_08001330->device = &dev->id;
  ppLVar1 = &dev->pcd;
  *ppLVar1 = pcd;
  pcd->usb = DAT_08001180;
  pcd->endpoint_count = 8;
  *(undefined4 *)&pcd->field_0x8 = 2;
  *(undefined4 *)&pcd->field_0xc = 0;
  *(undefined4 *)&pcd->field_0x10 = 2;
  pcd->low_power = 0;
  pcd->enable_lpm = 0;
  pcd->enable_bcd = 0;
  boot_usb_pcd_init(pcd);
  boot_usb_pcd_config_pma(*ppLVar1,0,0,0x18);
  boot_usb_pcd_config_pma(*ppLVar1,0x80,0,0x58);
  boot_usb_pcd_config_pma(*ppLVar1,0x81,0,0x98);
  boot_usb_pcd_config_pma(*ppLVar1,1,0,0xd8);
  return 0;
}


/* @08001188 boot_usb_ll_deinit OK */

int __stdcall_softfp boot_usb_ll_deinit(L434_USB_DevicePrefix *dev)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_deinit(dev->pcd);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080011a8 boot_usb_ll_start OK */

int __stdcall_softfp boot_usb_ll_start(L434_USB_DevicePrefix *dev)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_start(dev->pcd);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080011c8 boot_usb_ll_stop OK */

int __stdcall_softfp boot_usb_ll_stop(L434_USB_DevicePrefix *dev)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_stop(dev->pcd);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080011e8 boot_usb_ll_open_ep OK */

int __stdcall_softfp
boot_usb_ll_open_ep(L434_USB_DevicePrefix *dev,uint ep,uint type,uint max_packet)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_open_ep(dev->pcd,ep,max_packet,type);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0800120e boot_usb_ll_close_ep OK */

int __stdcall_softfp boot_usb_ll_close_ep(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_close_ep(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0800122e boot_usb_ll_flush_ep OK */

int __stdcall_softfp boot_usb_ll_flush_ep(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_flush_stub(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0800124e boot_usb_ll_stall_ep OK */

int __stdcall_softfp boot_usb_ll_stall_ep(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_set_stall(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0800126e boot_usb_ll_clear_stall OK */

int __stdcall_softfp boot_usb_ll_clear_stall(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_clear_stall(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0800128e boot_usb_ll_is_stalled OK */

int __stdcall_softfp boot_usb_ll_is_stalled(L434_USB_DevicePrefix *dev,uint ep)

{
  if ((int)(ep << 0x18) < 0) {
    return (uint)dev->pcd->in_ep[ep & 0x7f].stalled;
  }
  return (uint)dev->pcd->out_ep[ep & 0x7f].stalled;
}


/* @080012b4 boot_usb_ll_set_address OK */

int __stdcall_softfp boot_usb_ll_set_address(L434_USB_DevicePrefix *dev,uint address)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_set_address(dev->pcd,address);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080012d4 boot_usb_ll_transmit OK */

int __stdcall_softfp boot_usb_ll_transmit(L434_USB_DevicePrefix *dev,uint ep,byte *buffer,uint size)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_transmit(dev->pcd,ep,buffer,size);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080012f4 boot_usb_ll_prepare_receive OK */

int __stdcall_softfp
boot_usb_ll_prepare_receive(L434_USB_DevicePrefix *dev,uint ep,byte *buffer,uint size)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = boot_usb_pcd_receive(dev->pcd,ep,buffer,size);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @08001314 boot_usb_ll_rx_count OK */

uint __stdcall_softfp boot_usb_ll_rx_count(L434_USB_DevicePrefix *dev,uint ep)

{
  uint uVar1;
  
  uVar1 = boot_usb_pcd_rx_count(dev->pcd,ep);
  return uVar1;
}


/* @08001322 boot_usb_static_class_buffer OK */

void * __stdcall_softfp boot_usb_static_class_buffer(void)

{
  return DAT_08001334;
}


/* @08001338 boot_usb_static_free_noop OK */

void __stdcall_softfp boot_usb_static_free_noop(void)

{
  return;
}


/* @0800133a boot_usb_resume_hook_noop OK */

void __stdcall_softfp boot_usb_resume_hook_noop(void)

{
  return;
}


/* @0800133c boot_usb_pcd_config_pma OK */

int __stdcall_softfp boot_usb_pcd_config_pma(L434_PCD *pcd,uint ep,int double_buffer,uint offset)

{
  L434_USB_Endpoint *pLVar1;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar1 = pcd->in_ep + (ep & 0x7f);
  }
  else {
    pLVar1 = pcd->out_ep + ep;
  }
  if (double_buffer == 0) {
    pLVar1->double_buffer = 0;
    pLVar1->pma = (ushort)offset;
  }
  else {
    pLVar1->double_buffer = 1;
    pLVar1->pma0 = (short)offset;
    pLVar1->pma1 = (short)(offset >> 0x10);
  }
  return 0;
}


/* @0800137e boot_usb_enable_battery_charging_detection OK */

int __stdcall_softfp boot_usb_enable_battery_charging_detection(L434_PCD *pcd)

{
  L434_USB_Regs *pLVar1;
  
  pLVar1 = pcd->usb;
  pcd->bcd_active = 1;
  pLVar1->BCDR = pLVar1->BCDR | 1;
  pLVar1->BCDR = pLVar1->BCDR | 2;
  return 0;
}


/* @080013a0 boot_usb_enable_lpm OK */

int __stdcall_softfp boot_usb_enable_lpm(L434_PCD *pcd)

{
  L434_USB_Regs *pLVar1;
  
  pLVar1 = pcd->usb;
  pcd->lpm_active = 1;
  pcd->lpm_state = 0;
  pLVar1->LPMCSR = pLVar1->LPMCSR | 1;
  pLVar1->LPMCSR = pLVar1->LPMCSR | 2;
  return 0;
}


/* @080013c8 boot_usb_lpm_hook_noop OK */

void __stdcall_softfp boot_usb_lpm_hook_noop(void)

{
  return;
}


/* @080013ca boot_append_byte_advance_cursor OK */

void __stdcall_softfp boot_append_byte_advance_cursor(uchar **cursor,uint value)

{
  uchar *puVar1;
  
  puVar1 = *cursor;
  *cursor = puVar1 + 1;
  *puVar1 = (uchar)value;
  return;
}


/* @080013d4 boot_nvic_enable OK */

void __stdcall_softfp boot_nvic_enable(int irq)

{
  *DAT_08001468 = 1 << (irq & 0x1fU);
  return;
}


/* @080013e2 boot_nvic_disable OK */

void __stdcall_softfp boot_nvic_disable(int irq)

{
  *DAT_0800146c = 1 << (irq & 0x1fU);
  return;
}


/* @080013f0 boot_nvic_set_priority OK */

void __stdcall_softfp boot_nvic_set_priority(int irq,uint priority)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = (irq & 3U) << 3;
  uVar3 = ~(0xff << iVar4);
  uVar2 = ((priority & 3) << 6) << iVar4;
  if (irq < 0) {
    puVar1 = (uint *)(DAT_08001470 + ((irq & 0xfU) - 8 & 0xfffffffc));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  else {
    puVar1 = (uint *)(DAT_08001474 + (irq & 0xfffffffcU));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  return;
}


/* @08001436 boot_system_reset_early WARN */

void __stdcall_softfp boot_system_reset_early(void)

{
  DataSynchronizationBarrier(0xf);
  *DAT_0800147c = DAT_08001478;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08001448 boot_hal_set_priority OK */

void __stdcall_softfp boot_hal_set_priority(int irq,uint priority)

{
  boot_nvic_set_priority(irq,priority);
  return;
}


/* @08001450 boot_hal_enable_irq OK */

void __stdcall_softfp boot_hal_enable_irq(int irq)

{
  boot_nvic_enable(irq);
  return;
}


/* @08001458 boot_hal_disable_irq OK */

void __stdcall_softfp boot_hal_disable_irq(int irq)

{
  boot_nvic_disable(irq);
  return;
}


/* @08001460 boot_request_reset_early WARN */

void __stdcall_softfp boot_request_reset_early(void)

{
                    /* WARNING: Subroutine does not return */
  boot_system_reset_early();
}


/* @08001480 boot_usb_device_init OK */

int __stdcall_softfp boot_usb_device_init(L434_USB_DevicePrefix *dev,byte *descriptors,byte id)

{
  if (dev == (L434_USB_DevicePrefix *)0x0) {
    return 2;
  }
  if (dev->class_ops != (byte *)0x0) {
    dev->class_ops = (byte *)0x0;
  }
  if (descriptors != (byte *)0x0) {
    dev->descriptors = descriptors;
  }
  dev->state = 1;
  dev->id = id;
  boot_usb_ll_init(dev);
  return 0;
}


/* @080014ae boot_usb_device_deinit OK */

int __stdcall_softfp boot_usb_device_deinit(L434_USB_DevicePrefix *dev)

{
  dev->state = 1;
  (**(code **)(dev->class_ops + 4))(dev,dev->configuration & 0xff);
  boot_usb_ll_stop(dev);
  boot_usb_ll_deinit(dev);
  return 0;
}


/* @080014d8 boot_usb_register_class OK */

int __stdcall_softfp boot_usb_register_class(L434_USB_DevicePrefix *dev,byte *ops)

{
  if (ops != (byte *)0x0) {
    dev->class_ops = ops;
    return 0;
  }
  return 2;
}


/* @080014ec boot_usb_device_start OK */

int __stdcall_softfp boot_usb_device_start(L434_USB_DevicePrefix *dev)

{
  boot_usb_ll_start(dev);
  return 0;
}


/* @080014f6 boot_usb_in_complete_stub OK */

int __stdcall_softfp boot_usb_in_complete_stub(void)

{
  return 0;
}


/* @080014fa boot_usb_set_class_config OK */

int __stdcall_softfp boot_usb_set_class_config(L434_USB_DevicePrefix *dev,byte config)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 2;
  if ((dev->class_ops != (byte *)0x0) && (iVar1 = (**(code **)dev->class_ops)(), iVar1 == 0)) {
    iVar2 = 0;
  }
  return iVar2;
}


/* @08001516 boot_usb_clear_class_config OK */

int __stdcall_softfp boot_usb_clear_class_config(L434_USB_DevicePrefix *dev,byte config)

{
  undefined3 in_register_00000025;
  
  (**(code **)(dev->class_ops + 4))(dev,CONCAT31(in_register_00000025,config));
  return 0;
}


/* @08001526 boot_usb_setup_stage OK */

int __stdcall_softfp boot_usb_setup_stage(L434_USB_DevicePrefix *dev,byte *packet)

{
  byte bVar1;
  uint uVar2;
  L434_USB_Request *req;
  
  req = &dev->request;
  boot_usb_parse_setup(req,packet);
  dev->ep0_state = 1;
  dev->ep0_length = (uint)(dev->request).wLength;
  bVar1 = (dev->request).bmRequest;
  uVar2 = bVar1 & 0x1f;
  if ((bVar1 & 0x1f) == 0) {
    boot_usb_device_request(dev,req);
  }
  else if (uVar2 == 2) {
    boot_usb_endpoint_request(dev,req);
  }
  else if (uVar2 < 2) {
    boot_usb_interface_request(dev,req);
  }
  else {
    boot_usb_ll_stall_ep(dev,bVar1 & 0x80);
  }
  return 0;
}


/* @08001580 boot_usb_out_stage OK */

int __stdcall_softfp boot_usb_out_stage(L434_USB_DevicePrefix *dev,byte ep,byte *data)

{
  undefined3 in_register_00000025;
  uint uVar1;
  
  if (CONCAT31(in_register_00000025,ep) == 0) {
    if (dev->ep0_state == 3) {
      uVar1 = dev->ep0_out_remaining;
      if (dev->ep0_out_max_packet < uVar1) {
        uVar1 = uVar1 - dev->ep0_out_max_packet;
        dev->ep0_out_remaining = uVar1;
        if (dev->ep0_out_max_packet <= uVar1) {
          uVar1 = dev->ep0_out_max_packet;
        }
        boot_usb_control_continue_out(dev,data,(ushort)uVar1);
      }
      else {
        if ((*(code **)(dev->class_ops + 0x10) != (code *)0x0) && (dev->state == 3)) {
          (**(code **)(dev->class_ops + 0x10))(dev);
        }
        boot_usb_control_send_status(dev);
      }
    }
  }
  else if ((*(code **)(dev->class_ops + 0x18) != (code *)0x0) && (dev->state == 3)) {
    (**(code **)(dev->class_ops + 0x18))(dev);
  }
  return 0;
}


/* @080015ec boot_usb_in_stage OK */

int __stdcall_softfp boot_usb_in_stage(L434_USB_DevicePrefix *dev,byte ep,byte *data)

{
  undefined3 in_register_00000025;
  uint uVar1;
  uint dividend;
  ulonglong uVar2;
  
  if (CONCAT31(in_register_00000025,ep) == 0) {
    if (dev->ep0_state == 2) {
      uVar1 = dev->ep0_in_max_packet;
      if (uVar1 < dev->ep0_in_remaining) {
        uVar1 = dev->ep0_in_remaining - uVar1;
        dev->ep0_in_remaining = uVar1;
        boot_usb_control_continue_in(dev,data,(ushort)uVar1);
        boot_usb_ll_prepare_receive(dev,0,(byte *)0x0,0);
      }
      else {
        dividend = dev->ep0_in_length;
        uVar2 = boot_unsigned_divmod(dividend,uVar1);
        if ((((int)(uVar2 >> 0x20) == 0) && (uVar1 <= dividend)) && (dividend < dev->ep0_length)) {
          boot_usb_control_continue_in(dev,(byte *)0x0,0);
          dev->ep0_length = 0;
          boot_usb_ll_prepare_receive(dev,0,(byte *)0x0,0);
        }
        else {
          if ((*(code **)(dev->class_ops + 0xc) != (code *)0x0) && (dev->state == 3)) {
            (**(code **)(dev->class_ops + 0xc))(dev);
          }
          boot_usb_control_receive_status(dev);
        }
      }
    }
    if (dev->field_0x200 == '\x01') {
      boot_usb_in_complete_stub();
      dev->field_0x200 = 0;
    }
  }
  else if ((*(code **)(dev->class_ops + 0x14) != (code *)0x0) && (dev->state == 3)) {
    (**(code **)(dev->class_ops + 0x14))(dev);
  }
  return 0;
}


/* @0800169a boot_usb_bus_reset OK */

int __stdcall_softfp boot_usb_bus_reset(L434_USB_DevicePrefix *dev)

{
  boot_usb_ll_open_ep(dev,0,0,0x40);
  dev->ep0_out_max_packet = 0x40;
  boot_usb_ll_open_ep(dev,0x80,0,0x40);
  dev->ep0_in_max_packet = 0x40;
  dev->state = 1;
  if (dev->class_data != (byte *)0x0) {
    (**(code **)(dev->class_ops + 4))(dev,dev->configuration & 0xff);
  }
  return 0;
}


/* @080016de boot_usb_set_speed OK */

int __stdcall_softfp boot_usb_set_speed(L434_USB_DevicePrefix *dev,int speed)

{
  dev->speed = speed;
  return 0;
}


/* @080016e4 boot_usb_suspend OK */

int __stdcall_softfp boot_usb_suspend(L434_USB_DevicePrefix *dev)

{
  dev->previous_state = dev->state;
  dev->state = 4;
  return 0;
}


/* @080016f6 boot_usb_resume OK */

int __stdcall_softfp boot_usb_resume(L434_USB_DevicePrefix *dev)

{
  dev->state = dev->previous_state;
  return 0;
}


/* @08001704 boot_usb_start_of_frame OK */

int __stdcall_softfp boot_usb_start_of_frame(L434_USB_DevicePrefix *dev)

{
  if ((dev->state == 3) && (*(code **)(dev->class_ops + 0x1c) != (code *)0x0)) {
    (**(code **)(dev->class_ops + 0x1c))();
  }
  return 0;
}


/* @08001720 boot_usb_device_request OK */

int __stdcall_softfp boot_usb_device_request(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  switch(req->bRequest) {
  case 0:
    boot_usb_get_status(dev);
    break;
  case 1:
    boot_usb_clear_feature(dev,req);
    break;
  default:
    boot_usb_stall_control_pipe(dev);
    break;
  case 3:
    boot_usb_set_feature(dev,req);
    break;
  case 5:
    boot_usb_set_address(dev,req);
    break;
  case 6:
    boot_usb_get_descriptor(dev,req);
    break;
  case 8:
    boot_usb_get_configuration(dev,req);
    break;
  case 9:
    boot_usb_set_configuration(dev,req);
  }
  return 0;
}


/* @0800176c boot_usb_interface_request OK */

int __stdcall_softfp boot_usb_interface_request(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if ((dev->state == 3) && ((byte)req->wIndex < 2)) {
    (**(code **)(dev->class_ops + 8))(dev);
    if (req->wLength == 0) {
      boot_usb_control_send_status(dev);
    }
  }
  else {
    boot_usb_stall_control_pipe(dev);
  }
  return 0;
}


/* @080017a6 boot_usb_endpoint_request OK */

int __stdcall_softfp boot_usb_endpoint_request(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  ushort uVar2;
  uint ep;
  int iVar3;
  uint *data;
  
  uVar2 = req->wIndex;
  ep = (uint)(byte)uVar2;
  if ((req->bmRequest & 0x60) == 0x20) {
    (**(code **)(dev->class_ops + 8))(dev,req);
    return 0;
  }
  bVar1 = req->bRequest;
  if (bVar1 == 0) {
    if (dev->state == 2) {
      if ((uVar2 & 0x7f) == 0) {
        return 0;
      }
      boot_usb_ll_stall_ep(dev,ep);
      return 0;
    }
    if (dev->state == 3) {
      if ((int)(ep << 0x18) < 0) {
        data = (uint *)(&dev->field_0x14 + (ep & 0x7f) * 0x10);
      }
      else {
        data = (uint *)(&dev->field_0x104 + (ep & 0x7f) * 0x10);
      }
      iVar3 = boot_usb_ll_is_stalled(dev,ep);
      *data = ~-(uint)(iVar3 == 0) >> 0x1f;
      boot_usb_control_send(dev,(byte *)data,2);
      return 0;
    }
  }
  else if (bVar1 == 1) {
    if (dev->state == 2) {
      if (ep == 0) {
        return 0;
      }
      if (ep == 0x80) {
        return 0;
      }
      boot_usb_ll_stall_ep(dev,ep);
      return 0;
    }
    if (dev->state == 3) {
      if (req->wValue != 0) {
        return 0;
      }
      if ((uVar2 & 0x7f) != 0) {
        boot_usb_ll_clear_stall(dev,ep);
        (**(code **)(dev->class_ops + 8))(dev,req);
      }
      boot_usb_control_send_status(dev);
      return 0;
    }
  }
  else {
    if (bVar1 != 3) {
      return 0;
    }
    if (dev->state == 2) {
      if (ep == 0) {
        return 0;
      }
      if (ep == 0x80) {
        return 0;
      }
      boot_usb_ll_stall_ep(dev,ep);
      return 0;
    }
    if (dev->state == 3) {
      if (((req->wValue == 0) && (ep != 0)) && (ep != 0x80)) {
        boot_usb_ll_stall_ep(dev,ep);
      }
      (**(code **)(dev->class_ops + 8))(dev,req);
      boot_usb_control_send_status(dev);
      return 0;
    }
  }
  boot_usb_stall_control_pipe(dev);
  return 0;
}


/* @080018d0 boot_usb_get_descriptor OK */

void __stdcall_softfp boot_usb_get_descriptor(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte *data;
  ushort uVar1;
  uint in_r2;
  uint local_18 [2];
  
  uVar1 = req->wValue >> 8;
  local_18[0] = in_r2;
  if (uVar1 == 1) {
    data = (byte *)(**(code **)dev->descriptors)(dev->speed,local_18);
  }
  else if (uVar1 == 2) {
    if (dev->speed == 0) {
      data = (byte *)(**(code **)(dev->class_ops + 0x28))();
      data[1] = 2;
    }
    else {
      data = (byte *)(**(code **)(dev->class_ops + 0x2c))(local_18);
      data[1] = 2;
    }
  }
  else if (uVar1 == 3) {
    switch((char)req->wValue) {
    case '\0':
      data = (byte *)(**(code **)(dev->descriptors + 4))(dev->speed,local_18);
      break;
    case '\x01':
      data = (byte *)(**(code **)(dev->descriptors + 8))(dev->speed,local_18);
      break;
    case '\x02':
      data = (byte *)(**(code **)(dev->descriptors + 0xc))(dev->speed,local_18);
      break;
    case '\x03':
      data = (byte *)(**(code **)(dev->descriptors + 0x10))(dev->speed,local_18);
      break;
    case '\x04':
      data = (byte *)(**(code **)(dev->descriptors + 0x14))(dev->speed,local_18);
      break;
    case '\x05':
      data = (byte *)(**(code **)(dev->descriptors + 0x18))(dev->speed,local_18);
      break;
    default:
      goto switchD_08001958_default;
    }
  }
  else if (uVar1 == 6) {
    if (dev->speed != 0) goto switchD_08001958_default;
    data = (byte *)(**(code **)(dev->class_ops + 0x34))(local_18);
  }
  else {
    if ((uVar1 != 7) || (dev->speed != 0)) {
switchD_08001958_default:
      boot_usb_stall_control_pipe(dev);
      return;
    }
    data = (byte *)(**(code **)(dev->class_ops + 0x30))(local_18);
    data[1] = 7;
  }
  if (((ushort)local_18[0] != 0) && (req->wLength != 0)) {
    uVar1 = (ushort)local_18[0];
    if ((uint)req->wLength < (local_18[0] & 0xffff)) {
      uVar1 = req->wLength;
    }
    local_18[0] = CONCAT22(local_18[0]._2_2_,uVar1);
    boot_usb_control_send(dev,data,uVar1);
  }
  return;
}


/* @080019fc boot_usb_set_address OK */

void __stdcall_softfp boot_usb_set_address(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  uint address;
  byte *pbVar2;
  
  if ((req->wIndex == 0) && (req->wLength == 0)) {
    bVar1 = (byte)req->wValue;
    address = bVar1 & 0x7f;
    pbVar2 = &dev->state;
    if (*pbVar2 != 3) {
      dev->address = (byte)address;
      boot_usb_ll_set_address(dev,address);
      boot_usb_control_send_status(dev);
      if ((bVar1 & 0x7f) != 0) {
        *pbVar2 = 2;
        return;
      }
      *pbVar2 = 1;
      return;
    }
  }
  boot_usb_stall_control_pipe(dev);
  return;
}


/* @08001a46 boot_usb_set_configuration OK */

void __stdcall_softfp boot_usb_set_configuration(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  
  pbVar2 = DAT_08001adc;
  *DAT_08001adc = (byte)req->wValue;
  bVar1 = *pbVar2;
  uVar5 = (uint)bVar1;
  if (1 < uVar5) {
LAB_08001ad0:
    boot_usb_stall_control_pipe(dev);
    return;
  }
  pbVar3 = &dev->state;
  if (*pbVar3 == 2) {
    if (uVar5 == 0) goto LAB_08001a82;
    dev->configuration = uVar5;
    *pbVar3 = 3;
    iVar4 = boot_usb_set_class_config(dev,bVar1);
  }
  else {
    if (*pbVar3 != 3) goto LAB_08001ad0;
    if (uVar5 == 0) {
      *pbVar3 = 2;
      dev->configuration = 0;
      boot_usb_clear_class_config(dev,0);
      boot_usb_control_send_status(dev);
      return;
    }
    if (uVar5 == dev->configuration) goto LAB_08001a82;
    boot_usb_clear_class_config(dev,(byte)dev->configuration);
    bVar1 = *pbVar2;
    dev->configuration = (uint)bVar1;
    iVar4 = boot_usb_set_class_config(dev,bVar1);
  }
  if (iVar4 == 2) {
    boot_usb_stall_control_pipe(dev);
    return;
  }
LAB_08001a82:
  boot_usb_control_send_status(dev);
  return;
}


/* @08001ae0 boot_usb_get_configuration OK */

void __stdcall_softfp boot_usb_get_configuration(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if (req->wLength == 1) {
    if (dev->state == 2) {
      dev->default_configuration = 0;
      boot_usb_control_send(dev,(byte *)&dev->default_configuration,1);
      return;
    }
    if (dev->state == 3) {
      boot_usb_control_send(dev,(byte *)&dev->configuration,1);
      return;
    }
  }
  boot_usb_stall_control_pipe(dev);
  return;
}


/* @08001b18 boot_usb_get_status OK */

void __stdcall_softfp boot_usb_get_status(L434_USB_DevicePrefix *dev)

{
  if (dev->state - 2 < 2) {
    dev->status = 0;
    if (dev->remote_wakeup != 0) {
      dev->status = 2;
    }
    boot_usb_control_send(dev,(byte *)&dev->status,2);
    return;
  }
  boot_usb_stall_control_pipe(dev);
  return;
}


/* @08001b48 boot_usb_set_feature OK */

void __stdcall_softfp boot_usb_set_feature(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if (req->wValue != 1) {
    return;
  }
  dev->remote_wakeup = 1;
  (**(code **)(dev->class_ops + 8))(dev);
  boot_usb_control_send_status(dev);
  return;
}


/* @08001b6e boot_usb_clear_feature OK */

void __stdcall_softfp boot_usb_clear_feature(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if (dev->state - 2 < 2) {
    if (req->wValue == 1) {
      dev->remote_wakeup = 0;
      (**(code **)(dev->class_ops + 8))(dev);
      boot_usb_control_send_status(dev);
      return;
    }
  }
  else {
    boot_usb_stall_control_pipe(dev);
  }
  return;
}


/* @08001ba2 boot_usb_parse_setup OK */

void __stdcall_softfp boot_usb_parse_setup(L434_USB_Request *req,byte *packet)

{
  req->bmRequest = *packet;
  req->bRequest = packet[1];
  req->wValue = (ushort)packet[2] + (ushort)packet[3] * 0x100;
  req->wIndex = (ushort)packet[4] + (ushort)packet[5] * 0x100;
  req->wLength = (ushort)packet[6] + (ushort)packet[7] * 0x100;
  return;
}


/* @08001bca boot_usb_stall_control_pipe OK */

void __stdcall_softfp boot_usb_stall_control_pipe(L434_USB_DevicePrefix *dev)

{
  boot_usb_ll_stall_ep(dev,0x80);
  boot_usb_ll_stall_ep(dev,0);
  return;
}


/* @08001bde boot_usb_make_string_descriptor OK */

void __stdcall_softfp boot_usb_make_string_descriptor(char *src,byte *dst,ushort *length)

{
  byte bVar1;
  
  if (src != (char *)0x0) {
    bVar1 = boot_usb_string_length8(src);
    *length = (ushort)bVar1 * 2 + 2;
    *dst = (byte)*length;
    dst[1] = 3;
    bVar1 = 2;
    for (; *src != 0; src = src + 1) {
      dst[bVar1] = *src;
      dst[(byte)(bVar1 + 1)] = 0;
      bVar1 = bVar1 + 2;
    }
  }
  return;
}


/* @08001c1a boot_usb_string_length8 OK */

byte __stdcall_softfp boot_usb_string_length8(char *src)

{
  byte bVar1;
  
  bVar1 = 0;
  for (; *src != '\0'; src = src + 1) {
    bVar1 = bVar1 + 1;
  }
  return bVar1;
}


/* @08001c2e boot_usb_control_send OK */

int __stdcall_softfp boot_usb_control_send(L434_USB_DevicePrefix *dev,byte *data,ushort size)

{
  undefined2 in_register_0000002a;
  uint size_00;
  
  size_00 = CONCAT22(in_register_0000002a,size);
  dev->ep0_state = 2;
  dev->ep0_in_length = size_00;
  dev->ep0_in_remaining = size_00;
  boot_usb_ll_transmit(dev,0,data,size_00);
  return 0;
}


/* @08001c4c boot_usb_control_continue_in OK */

int __stdcall_softfp boot_usb_control_continue_in(L434_USB_DevicePrefix *dev,byte *data,ushort size)

{
  undefined2 in_register_0000002a;
  
  boot_usb_ll_transmit(dev,0,data,CONCAT22(in_register_0000002a,size));
  return 0;
}


/* @08001c5c boot_usb_control_continue_out OK */

int __stdcall_softfp
boot_usb_control_continue_out(L434_USB_DevicePrefix *dev,byte *data,ushort size)

{
  undefined2 in_register_0000002a;
  
  boot_usb_ll_prepare_receive(dev,0,data,CONCAT22(in_register_0000002a,size));
  return 0;
}


/* @08001c6c boot_usb_control_send_status OK */

int __stdcall_softfp boot_usb_control_send_status(L434_USB_DevicePrefix *dev)

{
  dev->ep0_state = 4;
  boot_usb_ll_transmit(dev,0,(byte *)0x0,0);
  return 0;
}


/* @08001c84 boot_usb_control_receive_status OK */

int __stdcall_softfp boot_usb_control_receive_status(L434_USB_DevicePrefix *dev)

{
  dev->ep0_state = 5;
  boot_usb_ll_prepare_receive(dev,0,(byte *)0x0,0);
  return 0;
}


/* @08001cc8 boot_signed_divmod OK */

/* Return register pair: r0 quotient, r1 remainder. Packed in a 64-bit container for the decompiler.
    */

ulonglong __stdcall_softfp boot_signed_divmod(int dividend,int divisor)

{
  uint uVar1;
  uint uVar2;
  undefined4 extraout_r0;
  undefined4 extraout_r1;
  int iVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  ulonglong uVar10;
  
  if ((dividend | divisor) < 0) {
    if (-1 < dividend) {
      uVar10 = boot_unsigned_divmod(dividend,-divisor);
      return CONCAT44((int)(uVar10 >> 0x20),-(int)uVar10);
    }
    if (divisor < 0) {
      uVar10 = boot_unsigned_divmod(-dividend,-divisor);
      return CONCAT44(-(int)(uVar10 >> 0x20),(int)uVar10);
    }
    if (divisor != 0) {
      uVar10 = boot_unsigned_divmod(-dividend,divisor);
      return CONCAT44(-(int)(uVar10 >> 0x20),-(int)uVar10);
    }
LAB_08001d74:
    boot_div32_zero_hook();
    return CONCAT44(extraout_r1,extraout_r0);
  }
  iVar3 = 0;
  uVar4 = (uint)dividend >> 8;
  if (uVar4 < (uint)divisor) {
    if ((uint)divisor <= (uint)dividend >> 4) goto LAB_08001d10;
    if ((uint)dividend >> 1 < (uint)divisor) {
      iVar3 = dividend - divisor;
      if ((uint)divisor > (uint)dividend) {
        iVar3 = dividend;
      }
      return CONCAT44(iVar3,(uint)((uint)divisor <= (uint)dividend));
    }
  }
  else {
    uVar2 = divisor << 8;
    if (uVar2 == 0) goto LAB_08001d74;
    iVar3 = -0x1000000;
    if (uVar2 <= uVar4) {
      iVar3 = -0x10000;
      uVar2 = divisor << 0x10;
      if ((uint)(divisor << 0x10) <= uVar4) {
        iVar3 = -0x100;
        uVar2 = divisor << 0x18;
      }
    }
    divisor = uVar2;
    if ((uint)divisor <= (uint)dividend >> 4) goto LAB_08001d10;
  }
  while( true ) {
    bVar7 = (uint)divisor <= (uint)dividend >> 3;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -8;
    }
    bVar5 = (uint)(divisor * 8) <= (uint)dividend;
    bVar8 = (uint)divisor <= uVar4 >> 2;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -4;
    }
    bVar9 = (uint)divisor <= uVar2 >> 1;
    dividend = uVar2;
    if (bVar9) {
      dividend = uVar2 + divisor * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 +
            (uint)(bVar8 && (uint)(divisor * 4) <= uVar4)) * 2 +
            (uint)(bVar9 && (uint)(divisor * 2) <= uVar2);
    bVar7 = (uint)divisor <= (uint)dividend;
    if (bVar7) {
      dividend = dividend - divisor;
    }
    iVar3 = uVar4 * 2 + (uint)bVar7;
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)bVar7)) break;
    divisor = (uint)divisor >> 8;
LAB_08001d10:
    bVar7 = (uint)divisor <= (uint)dividend >> 7;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -0x80;
    }
    bVar5 = (uint)(divisor * 0x80) <= (uint)dividend;
    bVar8 = (uint)divisor <= uVar4 >> 6;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -0x40;
    }
    bVar9 = (uint)divisor <= uVar2 >> 5;
    uVar1 = uVar2;
    if (bVar9) {
      uVar1 = uVar2 + divisor * -0x20;
    }
    bVar6 = (uint)divisor <= uVar1 >> 4;
    dividend = uVar1;
    if (bVar6) {
      dividend = uVar1 + divisor * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 +
             (uint)(bVar8 && (uint)(divisor * 0x40) <= uVar4)) * 2 +
            (uint)(bVar9 && (uint)(divisor * 0x20) <= uVar2)) * 2 +
            (uint)(bVar6 && (uint)(divisor * 0x10) <= uVar1);
  }
  return CONCAT44(dividend,iVar3);
}


/* @08001cce boot_unsigned_divmod OK */

/* Return register pair: r0 quotient, r1 remainder. Packed in a 64-bit container for the decompiler.
    */

ulonglong __stdcall_softfp boot_unsigned_divmod(uint dividend,uint divisor)

{
  uint uVar1;
  uint uVar2;
  undefined4 extraout_r0;
  undefined4 extraout_r1;
  int iVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  
  iVar3 = 0;
  uVar4 = dividend >> 8;
  if (uVar4 < divisor) {
    if (divisor <= dividend >> 4) goto LAB_08001d10;
    if (dividend >> 1 < divisor) {
      uVar4 = dividend - divisor;
      if (divisor > dividend) {
        uVar4 = dividend;
      }
      return CONCAT44(uVar4,(uint)(divisor <= dividend));
    }
  }
  else {
    uVar2 = divisor << 8;
    if (uVar2 == 0) {
      boot_div32_zero_hook();
      return CONCAT44(extraout_r1,extraout_r0);
    }
    iVar3 = -0x1000000;
    if (uVar2 <= uVar4) {
      iVar3 = -0x10000;
      uVar2 = divisor << 0x10;
      if (divisor << 0x10 <= uVar4) {
        iVar3 = -0x100;
        uVar2 = divisor << 0x18;
      }
    }
    divisor = uVar2;
    if (divisor <= dividend >> 4) goto LAB_08001d10;
  }
  while( true ) {
    bVar7 = divisor <= dividend >> 3;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -8;
    }
    bVar5 = divisor * 8 <= dividend;
    bVar8 = divisor <= uVar4 >> 2;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -4;
    }
    bVar9 = divisor <= uVar2 >> 1;
    dividend = uVar2;
    if (bVar9) {
      dividend = uVar2 + divisor * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 + (uint)(bVar8 && divisor * 4 <= uVar4)) * 2 +
            (uint)(bVar9 && divisor * 2 <= uVar2);
    bVar7 = divisor <= dividend;
    if (bVar7) {
      dividend = dividend - divisor;
    }
    iVar3 = uVar4 * 2 + (uint)bVar7;
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)bVar7)) break;
    divisor = divisor >> 8;
LAB_08001d10:
    bVar7 = divisor <= dividend >> 7;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -0x80;
    }
    bVar5 = divisor * 0x80 <= dividend;
    bVar8 = divisor <= uVar4 >> 6;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -0x40;
    }
    bVar9 = divisor <= uVar2 >> 5;
    uVar1 = uVar2;
    if (bVar9) {
      uVar1 = uVar2 + divisor * -0x20;
    }
    bVar6 = divisor <= uVar1 >> 4;
    dividend = uVar1;
    if (bVar6) {
      dividend = uVar1 + divisor * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 + (uint)(bVar8 && divisor * 0x40 <= uVar4)) *
             2 + (uint)(bVar9 && divisor * 0x20 <= uVar2)) * 2 +
            (uint)(bVar6 && divisor * 0x10 <= uVar1);
  }
  return CONCAT44(dividend,iVar3);
}


/* @08001d7c boot_div32_zero_hook OK */

void __stdcall_softfp boot_div32_zero_hook(void)

{
  return;
}


/* @08001d7e boot_NonMaskableInt_trap WARN */

void __stdcall_softfp boot_NonMaskableInt_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08001d80 boot_format_engine WARN */

/* WARNING: Possible PIC construction at 0x080023ec: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0800284c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0800286c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x080029a6: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0800232c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08002268: Changing call to branch */
/* WARNING: Possible PIC construction at 0x080021e6: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x08002268) */
/* WARNING: Removing unreachable block (ram,0x0800232c) */
/* WARNING: Removing unreachable block (ram,0x080029a6) */
/* WARNING: Removing unreachable block (ram,0x0800286c) */
/* WARNING: Removing unreachable block (ram,0x0800284c) */
/* WARNING: Removing unreachable block (ram,0x080023ec) */
/* WARNING: Removing unreachable block (ram,0x080021e6) */

int __stdcall_softfp
boot_format_engine(void *emit,void *stream,char *format,void *arguments,int mode)

{
  code *pcVar1;
  char *pcVar2;
  byte *pbVar3;
  ushort uVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  int *piVar7;
  void *src;
  uint uVar8;
  undefined4 uVar9;
  uint uVar10;
  byte *pbVar11;
  double *pdVar12;
  int iVar13;
  byte bVar14;
  short sVar15;
  short sVar16;
  byte *pbVar17;
  int iVar18;
  uint *puVar19;
  short sVar20;
  int iVar21;
  int iVar22;
  double dVar23;
  double y;
  ulonglong uVar24;
  ulonglong uVar25;
  byte local_f0;
  byte bStack_ef;
  uint local_ec;
  uint uStack_e8;
  uint uStack_e4;
  void *local_e0;
  byte *local_dc;
  byte *local_d8;
  uint local_d4;
  uint local_d0;
  uint local_cc;
  int local_c8;
  int local_c4;
  uint local_c0;
  int local_bc;
  uint local_b8;
  int local_b4;
  ushort local_b0;
  byte bStack_ae;
  char cStack_ad;
  char cStack_a9;
  uint local_a8;
  int iStack_a4;
  undefined8 uStack_a0;
  byte local_98 [60];
  int iStack_5c;
  uint uStack_58;
  byte *local_54;
  byte bStack_50;
  byte abStack_4f [6];
  byte abStack_49 [33];
  uint uStack_28;
  uint uStack_24;
  code *local_20;
  byte *local_1c;
  int *local_18;
  
  cStack_ad = (char)mode;
  local_bc = 0;
  local_54 = abStack_4f;
  local_e0 = stream;
  pcVar1 = emit;
  local_1c = (byte *)format;
  local_18 = arguments;
  do {
    while( true ) {
      local_20 = pcVar1;
      if (*local_1c == 0) {
        return local_bc;
      }
      if (*local_1c == 0x25) break;
      local_e0 = (void *)(*local_20)(local_e0);
      if (local_e0 == (void *)0x0) {
        return -1;
      }
      local_bc = local_bc + 1;
      local_1c = local_1c + 1;
      pcVar1 = local_20;
    }
    local_d4 = 0;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0;
    local_c0 = 0;
    local_b0 = 0;
    local_a8 = 1;
    local_ec = 8;
    pbVar3 = local_1c;
LAB_08001dec:
    pbVar17 = pbVar3 + 1;
    bVar14 = *pbVar17;
    if (bVar14 == 0x20) {
      uVar4 = 1;
LAB_08001dea:
      local_b0 = uVar4 | local_b0;
      pbVar3 = pbVar17;
      goto LAB_08001dec;
    }
    if (bVar14 == 0x23) {
      uVar4 = 8;
      goto LAB_08001dea;
    }
    if (bVar14 == 0x2b) {
      local_b0 = local_b0 | 2;
      pbVar3 = pbVar17;
      goto LAB_08001dec;
    }
    if (bVar14 == 0x2d) {
      uVar4 = 4;
      goto LAB_08001dea;
    }
    if (bVar14 == 0x30) {
      uVar4 = 0x10;
      goto LAB_08001dea;
    }
    if (bVar14 == 0x2a) {
      local_b4 = *(int *)*local_18;
      *local_18 = (int)((int *)*local_18 + 1);
      if (local_b4 < 0) {
        local_b4 = -local_b4;
        local_b0 = local_b0 | 4;
      }
      pbVar17 = pbVar3 + 2;
    }
    else {
      local_b4 = 0;
      for (; *pbVar17 - 0x30 < 10; pbVar17 = pbVar17 + 1) {
        if (local_b4 < (int)DWORD_08001fd0) {
          local_b4 = local_b4 * 10 + (uint)*pbVar17 + -0x30;
        }
      }
    }
    if (*pbVar17 == 0x2e) {
      bVar14 = pbVar17[1];
      if (bVar14 == 0x2a) {
        local_b8 = *(uint *)*local_18;
        *local_18 = (int)((uint *)*local_18 + 1);
        pbVar17 = pbVar17 + 2;
      }
      else {
        if (bVar14 == 0x2d) {
          iVar18 = 0x2d;
          pbVar17 = pbVar17 + 2;
        }
        else {
          iVar18 = 0;
          pbVar17 = pbVar17 + 1;
        }
        local_b8 = 0;
        for (; *pbVar17 - 0x30 < 10; pbVar17 = pbVar17 + 1) {
          if ((iVar18 == 0) && ((int)local_b8 < (int)DWORD_08001fd0)) {
            local_b8 = (local_b8 * 10 + (uint)*pbVar17) - 0x30;
          }
        }
      }
    }
    else {
      local_b8 = 0xffffffff;
    }
    bVar14 = *pbVar17;
    pcVar2 = boot_string_find_char((char *)((int)&DWORD_08001fc8 + DWORD_08001fc8),(uint)bVar14);
    uVar8 = local_b8;
    if (pcVar2 == (char *)0x0) {
      bVar14 = 0;
    }
    else {
      pbVar17 = pbVar17 + 1;
    }
    bStack_ae = bVar14;
    if (bVar14 == 0x68) {
      if (*pbVar17 == 0x68) {
        bStack_ae = 0x62;
LAB_08001f04:
        pbVar17 = pbVar17 + 1;
      }
    }
    else if ((bVar14 == 0x6c) && (*pbVar17 == 0x6c)) {
      bStack_ae = 0x71;
      goto LAB_08001f04;
    }
    local_d8 = local_98;
    local_f0 = *pbVar17;
    local_1c = pbVar17 + 1;
    uVar10 = (uint)local_f0;
    if (uVar10 == 0x25) {
      local_98[0] = 0x25;
      local_d4 = local_a8;
      goto SUB_080029d4;
    }
    if (uVar10 - 0x45 < 3) {
LAB_0800232e:
      pdVar12 = (double *)(*local_18 + 7U & 0xfffffff8);
      *local_18 = (int)pdVar12;
      uStack_e8 = *(uint *)pdVar12;
      uStack_e4 = *(uint *)((int)pdVar12 + 4);
      uStack_a0 = *pdVar12;
      *local_18 = (int)(pdVar12 + 1);
      if ((int)uStack_e4 < 0) {
        bVar14 = 0x2d;
LAB_08002366:
        local_98[local_d4] = bVar14;
        local_d4 = local_d4 + 1;
      }
      else {
        if ((local_b0 & 2) != 0) {
          bVar14 = 0x2b;
          goto LAB_08002366;
        }
        if ((int)((uint)local_b0 << 0x1f) < 0) {
          bVar14 = 0x20;
          goto LAB_08002366;
        }
      }
      local_dc = local_98 + local_d4;
      if ((int)local_b8 < 0) {
        uVar8 = 6;
LAB_0800239a:
        local_b8 = uVar8;
      }
      else if ((local_b8 == 0) && (uVar8 = local_a8, (local_f0 | 0x20) == 0x67)) goto LAB_0800239a;
      iVar18 = (int)(uStack_e4 << 1) >> 0x15;
      if ((iVar18 == -1) && ((uStack_e4 & 0xfffff) != 0)) {
        if (uVar10 - 0x61 < 0x1a) {
          src = (void *)((int)&DWORD_080024a4 + DWORD_080024a4);
        }
        else {
          src = (void *)((int)&DWORD_080024a8 + DWORD_080024a8);
        }
      }
      else {
        if ((iVar18 != -1) || ((uStack_e4 & 0xfffff) != 0)) {
          uVar8 = DAT_08002610 & uStack_e4;
          iVar18 = 0;
          if (uVar8 < 0x100000) {
            uStack_28 = 0;
            uStack_24 = uVar8 ^ uStack_e4;
          }
          else {
            uStack_24 = DWORD_080025f8 | DWORD_080025f4 & uStack_e4;
            uStack_28 = uStack_e8;
            uVar25 = boot_signed_divmod(DWORD_08002604 * (DAT_080025fc + (uVar8 >> 0x14)),
                                        DWORD_08002608);
            iVar18 = (int)uVar25;
          }
          dVar23 = uStack_a0;
          uStack_e8 = uStack_28;
          uStack_e4 = uStack_24;
          if (((DAT_08002610 & uStack_24) == 0) && ((DAT_0800260c & uStack_28) == 0)) {
            iVar18 = 0;
            pbVar17 = &bStack_50;
            iVar22 = 0;
          }
          else {
            uVar8 = 7 - iVar18;
            iStack_5c = iVar18;
            if (uVar8 == 0 || 7 < iVar18) {
              y = boot_f64_scale_pow10((double)((ulonglong)DWORD_08002614 << 0x20),-uVar8);
              dVar23 = boot_f64_div(ABS(dVar23),y);
            }
            else {
              dVar23 = boot_f64_scale_pow10(ABS(uStack_a0),uVar8);
            }
            bStack_ef = local_f0 | 0x20;
            if (bStack_ef == 0x66) {
              iVar18 = iStack_5c + 10;
            }
            else {
              iVar18 = 6;
            }
            iVar18 = local_b8 + iVar18;
            if (0x14 < iVar18) {
              iVar18 = 0x14;
            }
            bStack_50 = 0x30;
            pbVar3 = abStack_4f;
            while (0 < iVar18) {
              while( true ) {
                uStack_a0 = dVar23;
                iStack_a4 = iVar18;
                uVar8 = boot_f64_trunc_u32_sat(uStack_a0);
                iVar18 = 4;
                pbVar17 = pbVar3 + 8;
                uStack_58 = uVar8;
                do {
                  pbVar3 = pbVar17;
                  uVar25 = boot_unsigned_divmod(uVar8,10);
                  uVar24 = boot_unsigned_divmod(uVar8,10);
                  pbVar3[-1] = (char)(uVar25 >> 0x20) + 0x30;
                  uVar25 = boot_unsigned_divmod((uint)uVar24,10);
                  uVar24 = boot_unsigned_divmod((uint)uVar24,10);
                  uVar8 = (uint)uVar24;
                  pbVar3[-2] = (char)(uVar25 >> 0x20) + 0x30;
                  iVar18 = iVar18 + -1;
                  pbVar17 = pbVar3 + -2;
                } while (iVar18 != 0);
                pbVar3 = pbVar3 + 6;
                iVar18 = iStack_a4 + -8;
                iStack_a4 = iVar18;
                dVar23 = uStack_a0;
                if (iVar18 < 1) break;
                dVar23 = boot_u32_to_f64(uStack_58);
                dVar23 = boot_f64_sub(uStack_a0,dVar23);
                dVar23 = boot_f64_mul(dVar23,(double)((ulonglong)DWORD_08002618 << 0x20));
                iVar18 = iStack_a4;
              }
            }
            iVar13 = (int)pbVar3 - (int)local_54;
            iVar18 = iStack_5c;
            pbVar3 = &bStack_50;
            while (pbVar17 = pbVar3 + 1, *pbVar17 == 0x30) {
              iVar13 = iVar13 + -1;
              iVar18 = iVar18 + -1;
              pbVar3 = pbVar17;
            }
            if (bStack_ef == 0x66) {
              uVar8 = iVar18 + 1;
            }
            else {
              uVar8 = local_a8;
              if (bStack_ef != 0x65) {
                uVar8 = 0;
              }
            }
            iVar21 = local_b8 + uVar8;
            if (iVar13 < iVar21) {
              iVar21 = iVar13 + -1;
            }
            iVar22 = iVar21;
            if (-1 < iVar21) {
              if ((iVar21 < iVar13) && (0x34 < pbVar17[iVar21])) {
                bVar14 = 0x39;
              }
              else {
                bVar14 = 0x30;
              }
              for (pbVar11 = pbVar3 + iVar21; iVar21 = iVar21 + -1, *pbVar11 == bVar14;
                  pbVar11 = pbVar11 + -1) {
                iVar22 = iVar22 + -1;
              }
              if (bVar14 == 0x39) {
                pbVar17[iVar21] = pbVar17[iVar21] + 1;
              }
              if (iVar21 < 0) {
                iVar22 = iVar22 + 1;
                iVar18 = iVar18 + 1;
                pbVar17 = pbVar3;
              }
            }
          }
          bStack_ef = local_f0;
          sVar20 = (short)iVar22;
          if (sVar20 < 1) {
            sVar20 = (short)local_a8;
            pbVar17 = (byte *)((int)&DWORD_080025f0 + DWORD_080025f0);
          }
          bVar14 = (byte)local_b0;
          sVar15 = (short)iVar18;
          uVar8 = local_b8;
          if ((local_f0 | 0x20) == 0x66) {
LAB_0800264c:
            sVar15 = sVar15 + 1;
            if (sVar15 < 1) {
              local_dc[local_d0] = 0x30;
              if ((0 < (int)uVar8) || (uVar10 = local_d0 + 1, (bVar14 & local_ec) != 0)) {
                local_dc[local_d0 + 1] = 0x2e;
                uVar10 = local_d0 + 2;
              }
              local_d0 = uVar10;
              if ((int)uVar8 < -(int)sVar15) {
                sVar15 = -(short)uVar8;
              }
              local_c4 = -(int)sVar15;
              iVar18 = uVar8 + (int)sVar15;
              if (iVar18 < sVar20) {
                sVar20 = (short)iVar18;
              }
              uVar8 = (uint)sVar20;
              local_cc = uVar8;
              boot_mem_copy_bytes(local_dc + local_d0,pbVar17,uVar8);
              local_c0 = iVar18 - uVar8;
            }
            else if (sVar20 < sVar15) {
              boot_mem_copy_bytes(local_dc + local_d0,pbVar17,(int)sVar20);
              local_d0 = local_d0 + (int)sVar20;
              local_c4 = (int)sVar15 - (int)sVar20;
              local_c0 = uVar8;
              if ((0 < (int)uVar8) || (((byte)local_b0 & local_ec) != 0)) {
                local_dc[local_d0] = 0x2e;
                local_cc = local_cc + 1;
              }
            }
            else {
              boot_mem_copy_bytes(local_dc + local_d0,pbVar17,(int)sVar15);
              iVar18 = local_d0 + (int)sVar15;
              if ((0 < (int)uVar8) || (local_d0 = iVar18, ((byte)local_b0 & local_ec) != 0)) {
                local_d0 = iVar18 + 1;
                local_dc[iVar18] = 0x2e;
              }
              sVar16 = sVar20 - sVar15;
              if ((int)uVar8 < (int)(short)(sVar20 - sVar15)) {
                sVar16 = (short)uVar8;
              }
              boot_mem_copy_bytes(local_dc + local_d0,pbVar17 + sVar15,(int)sVar16);
              local_d0 = local_d0 + (int)sVar16;
              local_c4 = uVar8 - (int)sVar16;
            }
          }
          else {
            if ((local_f0 | 0x20) == 0x67) {
              if ((-5 < sVar15) && ((int)sVar15 < (int)local_b8)) {
                if (((bVar14 & local_ec) == 0) && ((int)sVar20 < (int)local_b8)) {
                  uVar8 = (int)sVar20;
                }
                uVar8 = uVar8 - (int)(short)(sVar15 + 1);
                if ((int)uVar8 < 0) {
                  uVar8 = 0;
                }
                goto LAB_0800264c;
              }
              if (((int)sVar20 < (int)local_b8) && ((bVar14 & local_ec) == 0)) {
                uVar8 = (int)sVar20;
              }
              uVar8 = uVar8 - 1;
              if ((int)uVar8 < 0) {
                uVar8 = 0;
              }
              if (local_f0 == 0x67) {
                bStack_ef = 0x65;
              }
              else {
                bStack_ef = 0x45;
              }
            }
            uVar10 = local_d0 + 1;
            local_dc[local_d0] = *pbVar17;
            if ((0 < (int)uVar8) || ((bVar14 & local_ec) != 0)) {
              local_d0 = local_d0 + 2;
              local_dc[uVar10] = 0x2e;
              uVar10 = local_d0;
              if (0 < (int)uVar8) {
                sVar20 = sVar20 + -1;
                if ((int)uVar8 < (int)sVar20) {
                  sVar20 = (short)uVar8;
                }
                boot_mem_copy_bytes(local_dc + local_d0,pbVar17 + 1,(int)sVar20);
                local_c4 = uVar8 - (int)sVar20;
                uVar10 = local_d0 + (int)sVar20;
              }
            }
            local_d0 = uVar10;
            pbVar3 = local_dc + local_d0;
            *pbVar3 = bStack_ef;
            if (sVar15 < 0) {
              pbVar3[1] = 0x2d;
              iVar18 = -(int)sVar15;
            }
            else {
              pbVar3[1] = 0x2b;
            }
            pbVar17 = pbVar3 + 2;
            iVar13 = 0;
            puVar19 = &local_a8;
            while (0 < (short)iVar18) {
              uVar25 = boot_signed_divmod((int)(short)iVar18,10);
              *(char *)puVar19 = (char)(uVar25 >> 0x20);
              iVar13 = iVar13 + 1;
              puVar19 = (uint *)((int)puVar19 + 1);
              iVar18 = (int)uVar25;
            }
            if ((iVar13 < 2) && ((bStack_ef | 0x20) == 0x65)) {
              *pbVar17 = 0x30;
              pbVar17 = pbVar3 + 3;
            }
            if (iVar13 == 0) {
              *pbVar17 = 0x30;
              pbVar17 = pbVar17 + 1;
            }
            else {
              for (; 0 < iVar13; iVar13 = iVar13 + -1) {
                *pbVar17 = (&cStack_a9)[iVar13] + 0x30;
                pbVar17 = pbVar17 + 1;
              }
            }
            local_cc = (int)pbVar17 - (int)(local_dc + local_d0);
          }
          if (((byte)local_b0 & 0x14) == 0x10) {
            iVar18 = local_d4 + local_d0 + local_c4 + local_cc + local_c0;
            if (local_b4 <= iVar18) {
              iVar18 = func_0x080029d4();
              return iVar18;
            }
            iVar18 = local_b4 - iVar18;
            goto LAB_0800286a;
          }
          goto SUB_080029d4;
        }
        if (uVar10 - 0x61 < 0x1a) {
          src = (void *)((int)&DWORD_080024b0 + DWORD_080024b0);
        }
        else {
          src = (void *)((int)&DWORD_080024ac + DWORD_080024ac);
        }
      }
      local_d0 = 3;
      boot_mem_copy_bytes(local_dc,src,3);
    }
    else {
      if (uVar10 == 0x58) goto LAB_0800286e;
      if (uVar10 == 99) {
        local_d4 = local_a8;
        uVar9 = *(undefined4 *)*local_18;
        *local_18 = (int)((undefined4 *)*local_18 + 1);
        local_98[0] = (byte)uVar9;
        iVar18 = func_0x080029d4();
        return iVar18;
      }
      if (uVar10 == 100) {
LAB_0800290a:
        if (bStack_ae == 0x62) {
          uVar9 = *(undefined4 *)*local_18;
          *local_18 = (int)((undefined4 *)*local_18 + 1);
          uStack_e8 = (uint)(char)uVar9;
LAB_08002968:
          uStack_e4 = (int)uStack_e8 >> 0x1f;
        }
        else {
          if (bStack_ae == 0x68) {
            uVar9 = *(undefined4 *)*local_18;
            *local_18 = (int)((undefined4 *)*local_18 + 1);
            uStack_e8 = (uint)(short)uVar9;
            goto LAB_08002968;
          }
          if ((bStack_ae != 0x6a) && ((bStack_ae == 0x6c || (bStack_ae != 0x71)))) {
            uStack_e8 = *(uint *)*local_18;
            *local_18 = (int)((uint *)*local_18 + 1);
            goto LAB_08002968;
          }
          puVar19 = (uint *)(*local_18 + 7U & 0xfffffff8);
          *local_18 = (int)puVar19;
          uStack_e8 = *puVar19;
          uStack_e4 = puVar19[1];
          *local_18 = (int)(puVar19 + 2);
        }
        if ((int)uStack_e4 < 0) {
          bVar14 = 0x2d;
LAB_0800298c:
          local_98[local_d4] = bVar14;
          local_d4 = local_d4 + 1;
        }
        else {
          if ((local_b0 & 2) != 0) {
            bVar14 = 0x2b;
            goto LAB_0800298c;
          }
          if ((int)((uint)local_b0 << 0x1f) < 0) {
            bVar14 = 0x20;
            goto LAB_0800298c;
          }
        }
LAB_08002994:
        local_dc = local_98 + local_d4;
        boot_format_integer((int *)&uStack_e8,(uint)local_f0);
      }
      else {
        if (uVar10 - 0x65 < 3) goto LAB_0800232e;
        if (uVar10 == 0x69) goto LAB_0800290a;
        if (uVar10 == 0x6e) {
          if (cStack_ad == '\0') {
            if (bStack_ae == 0x62) {
              puVar6 = *(undefined1 **)*local_18;
              *local_18 = (int)((undefined4 *)*local_18 + 1);
              if (puVar6 != (undefined1 *)0x0) {
                *puVar6 = (char)local_bc;
                iVar18 = func_0x080029d4();
                return iVar18;
              }
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
            else if (bStack_ae == 0x68) {
              puVar5 = *(undefined2 **)*local_18;
              *local_18 = (int)((undefined4 *)*local_18 + 1);
              if (puVar5 != (undefined2 *)0x0) {
                *puVar5 = (short)local_bc;
                goto SUB_080029d4;
              }
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
            else if (bStack_ae == 0x6a) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) {
LAB_080022da:
                *piVar7 = local_bc;
                piVar7[1] = local_bc >> 0x1f;
                iVar18 = func_0x080029d4(local_bc,local_bc >> 0x1f,piVar7 + 2);
                return iVar18;
              }
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
            else if (bStack_ae == 0x6c) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_08002328;
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
            else if (bStack_ae == 0x71) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_080022da;
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
            else if (bStack_ae == 0x74) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_08002328;
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
            else if (bStack_ae == 0x7a) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_08002328;
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
            else {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) {
LAB_08002328:
                *piVar7 = local_bc;
                goto SUB_080029d4;
              }
              pcVar2 = (char *)((int)&DWORD_08002324 + DWORD_08002324);
            }
          }
          else {
            pcVar2 = (char *)((int)&DWORD_08002320 + DWORD_08002320);
          }
LAB_08001fb8:
          iVar18 = boot_constraint_report_range(pcVar2);
          if (iVar18 != -1) {
            return -1;
          }
          goto SUB_080029d4;
        }
        if (uVar10 == 0x6f) {
LAB_0800286e:
          if (bStack_ae == 0x62) {
            uStack_e8 = *(uint *)*local_18;
            *local_18 = (int)((uint *)*local_18 + 1);
            uStack_e8 = uStack_e8 & 0xff;
LAB_080028cc:
            uStack_e4 = 0;
          }
          else {
            if (bStack_ae == 0x68) {
              uStack_e8 = *(uint *)*local_18;
              *local_18 = (int)((uint *)*local_18 + 1);
              uStack_e8 = uStack_e8 & 0xffff;
              goto LAB_080028cc;
            }
            if ((bStack_ae != 0x6a) && ((bStack_ae == 0x6c || (bStack_ae != 0x71)))) {
              uStack_e8 = *(uint *)*local_18;
              *local_18 = (int)((uint *)*local_18 + 1);
              goto LAB_080028cc;
            }
            puVar19 = (uint *)(*local_18 + 7U & 0xfffffff8);
            *local_18 = (int)puVar19;
            uStack_e8 = *puVar19;
            uStack_e4 = puVar19[1];
            *local_18 = (int)(puVar19 + 2);
          }
          if ((((byte)local_b0 & local_ec) != 0) &&
             (((uStack_e4 != 0 || (uStack_e8 != 0)) && ((local_f0 | 0x20) == 0x78)))) {
            local_98[local_d4] = 0x30;
            local_98[local_d4 + 1] = local_f0;
            local_d4 = local_d4 + 2;
          }
          goto LAB_08002994;
        }
        if (uVar10 != 0x70) {
          if (uVar10 == 0x73) {
            pbVar3 = *(byte **)*local_18;
            *local_18 = (int)((undefined4 *)*local_18 + 1);
            local_dc = pbVar3;
            if (pbVar3 == (byte *)0x0) {
              if (cStack_ad != '\0') {
                pcVar2 = (char *)((int)&DWORD_08001fcc + DWORD_08001fcc);
                goto LAB_08001fb8;
              }
              local_dc = (byte *)((int)&DWORD_08002204 + DWORD_08002204);
            }
            else if ((int)local_b8 < 0) {
              local_d0 = boot_string_length((char *)pbVar3);
            }
            else {
              pbVar17 = boot_memchr(pbVar3,0,local_b8);
              local_d0 = uVar8;
              if (pbVar17 != (byte *)0x0) {
                local_d0 = (int)pbVar17 - (int)pbVar3;
              }
            }
          }
          else {
            if ((uVar10 == 0x75) || (uVar10 == 0x78)) goto LAB_0800286e;
            local_98[0] = 0x25;
            local_d4 = local_a8;
            if (local_f0 != 0) {
              local_98[1] = local_f0;
              local_d4 = 2;
            }
          }
          goto SUB_080029d4;
        }
        uStack_e8 = *(uint *)*local_18;
        *local_18 = (int)((uint *)*local_18 + 1);
        uStack_e4 = 0;
        iVar18 = 0x3c;
        uVar8 = uStack_e8;
        if ((uStack_e8 != 0) || (local_b8 != 0)) {
          do {
            iVar18 = iVar18 + -1;
            uVar10 = (uVar8 & 0xf) + 0x30;
            bVar14 = (byte)uVar10;
            if (0x39 < uVar10) {
              bVar14 = (char)(uVar8 & 0xf) + 0x57;
            }
            local_d8[iVar18] = bVar14;
            uVar8 = uVar8 >> 4;
          } while ((uVar8 != 0) && (local_98 < local_d8 + iVar18));
        }
        local_d0 = 0x3c - iVar18;
        local_dc = local_d8 + iVar18;
        if ((int)local_d0 < (int)local_b8) {
          local_c8 = local_b8 - local_d0;
          local_b0 = (ushort)DWORD_080024a0 & local_b0;
          goto SUB_080029d4;
        }
        if (((-1 < (int)local_b8) || (((byte)local_b0 & 0x14) != 0x10)) ||
           (iVar18 = ((local_b4 - local_d4) - local_c8) - local_d0, iVar18 < 1)) goto SUB_080029d4;
LAB_0800286a:
        local_c8 = iVar18;
      }
    }
SUB_080029d4:
    pcVar1 = local_20;
    iVar18 = (((((local_b4 - local_d4) - local_c8) - local_d0) - local_c4) - local_cc) - local_c0;
    local_ec = iVar18;
    if ((-1 < (int)((uint)(byte)local_b0 << 0x1d)) && (local_f0 = 0x20, 0 < iVar18)) {
      do {
        iVar13 = boot_format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar13 != 0) {
          return -1;
        }
        iVar18 = iVar18 + -1;
      } while (iVar18 != 0);
      local_20 = pcVar1;
    }
    pcVar1 = local_20;
    pbVar3 = local_98;
    uVar8 = local_d4;
    if (local_d4 != 0) {
      do {
        iVar18 = boot_format_emit_char(pcVar1,&uStack_e8,(uint)*pbVar3);
        if (iVar18 < 0) break;
        pbVar3 = pbVar3 + 1;
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
      if (iVar18 != 0) {
        return -1;
      }
    }
    local_f0 = 0x30;
    iVar18 = local_c8;
    local_20 = pcVar1;
    if (0 < local_c8) {
      do {
        iVar13 = boot_format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar13 != 0) {
          return -1;
        }
        iVar18 = iVar18 + -1;
      } while (iVar18 != 0);
    }
    pbVar3 = local_dc;
    uVar8 = local_d0;
    local_20 = pcVar1;
    if (local_d0 != 0) {
      do {
        iVar18 = boot_format_emit_char(pcVar1,&uStack_e8,(uint)*pbVar3);
        if (iVar18 < 0) break;
        uVar8 = uVar8 - 1;
        pbVar3 = pbVar3 + 1;
      } while (uVar8 != 0);
      if (iVar18 != 0) {
        return -1;
      }
    }
    local_f0 = 0x30;
    iVar18 = local_c4;
    local_20 = pcVar1;
    if (0 < local_c4) {
      do {
        iVar13 = boot_format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar13 != 0) {
          return -1;
        }
        iVar18 = iVar18 + -1;
      } while (iVar18 != 0);
    }
    pbVar3 = local_dc + local_d0;
    uVar8 = local_cc;
    local_20 = pcVar1;
    if (local_cc != 0) {
      do {
        iVar18 = boot_format_emit_char(pcVar1,&uStack_e8,(uint)*pbVar3);
        if (iVar18 < 0) break;
        pbVar3 = pbVar3 + 1;
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
      if (iVar18 != 0) {
        return -1;
      }
    }
    local_f0 = 0x30;
    uVar8 = local_c0;
    local_20 = pcVar1;
    if (0 < (int)local_c0) {
      do {
        iVar18 = boot_format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar18 != 0) {
          return -1;
        }
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
    }
    if (((int)((uint)(byte)local_b0 << 0x1d) < 0) &&
       (local_f0 = 0x20, uVar8 = local_ec, local_20 = pcVar1, 0 < (int)local_ec)) {
      do {
        iVar18 = boot_format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar18 != 0) {
          return -1;
        }
        uVar8 = uVar8 + -1;
      } while (uVar8 != 0);
    }
  } while( true );
}


/* @08002a2e boot_format_integer OK */

void __stdcall_softfp boot_format_integer(int *state,int spec)

{
  char cVar1;
  int extraout_r2;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  ulonglong dividend;
  int local_20;
  int iStack_1c;
  char local_18;
  
  iVar2 = state[4];
  if (spec == 0x6f) {
    iVar5 = 8;
  }
  else if ((spec | 0x20U) == 0x78) {
    iVar5 = 0x10;
  }
  else {
    iVar5 = 10;
  }
  iVar3 = 0x3c;
  local_20 = *state;
  iStack_1c = state[1];
  local_18 = (char)spec;
  if (((local_18 == 'd') || (local_18 == 'i')) && (iStack_1c < 0)) {
    bVar6 = local_20 != 0;
    local_20 = -local_20;
    iStack_1c = -(uint)bVar6 - iStack_1c;
  }
  if (((iStack_1c == 0) && (local_20 == 0)) && (state[0xc] == 0)) {
    if ((iVar5 != 8) || (-1 < (int)((uint)*(byte *)(state + 0xe) << 0x1c))) goto LAB_08002b0a;
    iVar3 = 0x3b;
  }
  else {
    dividend = CONCAT44(iStack_1c,local_20);
    do {
      iVar4 = iVar3;
      iVar3 = iVar4 + -1;
      boot_u64_divmod(dividend,(longlong)iVar5);
      cVar1 = (char)(extraout_r2 + 0x30U);
      if (0x39 < (extraout_r2 + 0x30U & 0xff)) {
        cVar1 = cVar1 + local_18 + -0x51;
      }
      *(char *)(iVar2 + iVar3) = cVar1;
      dividend = boot_u64_divmod(dividend,(longlong)iVar5);
    } while ((dividend != 0) && ((uint)state[3] < (uint)(iVar2 + iVar3)));
    if ((iVar5 != 8) ||
       ((-1 < (int)((uint)*(byte *)(state + 0xe) << 0x1c) || (*(char *)(iVar2 + iVar3) == '0'))))
    goto LAB_08002b0a;
    iVar3 = iVar4 + -2;
  }
  *(undefined1 *)(iVar2 + iVar3) = 0x30;
LAB_08002b0a:
  iVar5 = 0x3c - iVar3;
  state[6] = iVar5;
  state[3] = iVar2 + iVar3;
  iVar2 = state[0xc];
  if (iVar5 < iVar2) {
    state[8] = iVar2 - iVar5;
    *(ushort *)(state + 0xe) = (ushort)DAT_08002b94 & *(ushort *)(state + 0xe);
  }
  else if (((iVar2 < 0) && ((*(byte *)(state + 0xe) & 0x14) == 0x10)) &&
          (iVar5 = ((state[0xd] - state[5]) - state[8]) - iVar5, 0 < iVar5)) {
    state[8] = iVar5;
  }
  return;
}


/* @08002b4e boot_f64_scale_pow10 OK */

double __stdcall_softfp boot_f64_scale_pow10(double value,uint exponent)

{
  double y;
  undefined4 local_18;
  
  y = (double)((ulonglong)DAT_08002b98 << 0x20);
  local_18 = exponent;
  while (local_18 != 0) {
    if ((int)(local_18 << 0x1f) < 0) {
      value = boot_f64_mul(value,y);
    }
    local_18 = (int)local_18 >> 1;
    y = boot_f64_mul(y,y);
  }
  return value;
}


/* @08002b9c boot_format_emit_char OK */

int __stdcall_softfp boot_format_emit_char(void *callback,void *state,int ch)

{
  int iVar1;
  
  iVar1 = (*callback)(*(undefined4 *)((int)state + 8),ch);
  *(int *)((int)state + 8) = iVar1;
  if (iVar1 != 0) {
    *(int *)((int)state + 0x2c) = *(int *)((int)state + 0x2c) + 1;
    return 0;
  }
  return -1;
}


/* @08002bbe boot_format_emit_span OK */

int __stdcall_softfp boot_format_emit_span(void *callback,void *state,char *src,uint length)

{
  int iVar1;
  
  while( true ) {
    if (length == 0) {
      return 0;
    }
    iVar1 = (*callback)(*(undefined4 *)((int)state + 8),*src);
    *(int *)((int)state + 8) = iVar1;
    if (iVar1 == 0) break;
    *(int *)((int)state + 0x2c) = *(int *)((int)state + 0x2c) + 1;
    src = src + 1;
    length = length - 1;
  }
  return -1;
}


/* @08002bf4 boot_string_find_char OK */

char * __stdcall_softfp boot_string_find_char(char *s,int ch)

{
  byte bVar1;
  
  do {
    bVar1 = *s;
    if ((uint)bVar1 == (ch & 0xffU)) {
      return (char *)(byte *)s;
    }
    s = s + 1;
  } while (bVar1 != 0);
  return (char *)0x0;
}


/* @08002c06 boot_SVCall_trap WARN */

void __stdcall_softfp boot_SVCall_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08002c08 boot_constraint_report_range OK */

int __stdcall_softfp boot_constraint_report_range(char *message)

{
  if (message == (char *)0x0) {
    message = s_constraint_handler__bad_message_08002c30;
  }
  if (*(code **)DWORD_08002c2c == (code *)0x0) {
    boot_constraint_abort();
  }
  else {
    (**(code **)DWORD_08002c2c)(message,0,0x22);
  }
  return 0x22;
}


/* @08002c50 boot_string_length OK */

uint __stdcall_softfp boot_string_length(char *s)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = s + 1;
  do {
    cVar1 = *s;
    s = s + 1;
  } while (cVar1 != '\0');
  return (int)s - (int)pcVar2;
}


/* @08002c5e boot_PendSV_trap WARN */

void __stdcall_softfp boot_PendSV_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08002c60 boot_memchr OK */

byte * __stdcall_softfp boot_memchr(byte *src,byte target,uint n)

{
  byte *pbVar1;
  bool bVar2;
  
  do {
    pbVar1 = src;
    bVar2 = n == 0;
    n = n - 1;
    if (bVar2) {
      return (byte *)0x0;
    }
    src = pbVar1 + 1;
  } while (*pbVar1 != target);
  return pbVar1;
}


/* @08002c76 boot_WWDG_trap WARN */

void __stdcall_softfp boot_WWDG_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08002cac boot_mem_copy_bytes OK */

void __stdcall_softfp boot_mem_copy_bytes(void *dst,void *src,uint count)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  
  if ((((uint)src & 3) == 0) && (((uint)dst & 3) == 0)) {
    while (uVar2 = count - 0x10, 0xf < count) {
      uVar3 = *(undefined4 *)src;
      uVar4 = *(undefined4 *)((int)src + 4);
      uVar5 = *(undefined4 *)((int)src + 8);
      uVar6 = *(undefined4 *)((int)src + 0xc);
      src = (void *)((int)src + 0x10);
      *(undefined4 *)dst = uVar3;
      *(undefined4 *)((int)dst + 4) = uVar4;
      *(undefined4 *)((int)dst + 8) = uVar5;
      *(undefined4 *)((int)dst + 0xc) = uVar6;
      dst = (void *)((int)dst + 0x10);
      count = uVar2;
    }
    if ((uVar2 & 8) != 0) {
      uVar3 = *(undefined4 *)src;
      uVar4 = *(undefined4 *)((int)src + 4);
      src = (void *)((int)src + 8);
      *(undefined4 *)dst = uVar3;
      *(undefined4 *)((int)dst + 4) = uVar4;
      dst = (void *)((int)dst + 8);
    }
    if ((int)(count << 0x1d) < 0) {
      uVar3 = *(undefined4 *)src;
      src = (void *)((int)src + 4);
      *(undefined4 *)dst = uVar3;
      dst = (void *)((int)dst + 4);
    }
    bVar7 = (int)(count * -0x80000000) < 0;
    if ((uVar2 & 2) != 0) {
      *(undefined2 *)dst = *(undefined2 *)src;
      src = (void *)((int)src + 2);
      dst = (void *)((int)dst + 2);
      bVar7 = count * -0x80000000 != 0;
    }
    if (bVar7) {
      *(undefined1 *)dst = *(undefined1 *)src;
    }
    return;
  }
  for (; count != 0; count = count - 1) {
    uVar1 = *(undefined1 *)src;
    src = (void *)((int)src + 1);
    *(undefined1 *)dst = uVar1;
    dst = (void *)((int)dst + 1);
  }
  return;
}


/* @08002cc6 boot_f64_div OK */

double __stdcall_softfp boot_f64_div(double x,double y)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  
  uVar2 = (uint)((ulonglong)y >> 0x20);
  uVar3 = SUB84(y,0);
  uVar7 = (uint)((ulonglong)x >> 0x20);
  uVar1 = SUB84(x,0);
  uVar6 = (uVar7 ^ uVar2) & 0x80000000;
  uVar4 = uVar2 * 2;
  if (uVar7 * 2 < 0xffe00000) {
    if (0xffdfffff < uVar4) {
      if (uVar4 != 0xffe00000) {
        return -NAN;
      }
LAB_08002d72:
      return (double)((ulonglong)uVar6 << 0x20);
    }
    uVar4 = (uVar7 & 0x7fffffff) >> 0x14;
    if (uVar4 == 0) {
      if ((uVar2 & 0x7fffffff) >> 0x14 == 0) {
        return -NAN;
      }
      goto LAB_08002d72;
    }
    uVar8 = (uVar2 & 0x7fffffff) >> 0x14;
    if (uVar8 != 0) {
      iVar5 = uVar4 - uVar8;
      uVar8 = (uVar7 << 0xb | 0x80000000) >> 0xb;
      uVar4 = (uVar2 << 0xb | 0x80000000) >> 0xb;
      uVar7 = uVar1 - uVar3;
      iVar9 = (uVar8 - uVar4) - (uint)(uVar3 > uVar1);
      if (uVar8 <= uVar4 && (uint)(uVar3 <= uVar1) <= uVar8 - uVar4) {
        iVar5 = iVar5 + -1;
        bVar11 = CARRY4(uVar7,uVar7);
        uVar1 = uVar7 * 2;
        uVar7 = uVar1 + uVar3;
        iVar9 = iVar9 * 2 + (uint)bVar11 + uVar4 + (uint)CARRY4(uVar1,uVar3);
      }
      iVar5 = iVar5 + 0x3ff;
      if (iVar5 < 0x7fe) {
        uVar1 = 0x1000;
        uVar2 = 0;
        do {
          uVar8 = uVar7 * 2;
          uVar10 = iVar9 * 2 + (uint)CARRY4(uVar7,uVar7);
          uVar7 = uVar8 - uVar3;
          bVar11 = uVar10 - uVar4 < (uint)(uVar3 <= uVar8);
          bVar12 = uVar4 < uVar10 || bVar11;
          iVar9 = (uVar10 - uVar4) - (uint)(uVar3 > uVar8);
          if (uVar4 >= uVar10 && !bVar11) {
            bVar11 = CARRY4(uVar7,uVar3);
            uVar7 = uVar7 + uVar3;
            iVar9 = iVar9 + uVar4 + (uint)bVar11;
          }
          bVar13 = CARRY4(uVar1,uVar1) || CARRY4(uVar1 * 2,(uint)bVar12);
          uVar1 = uVar1 * 2 + (uint)bVar12;
          uVar8 = uVar2 * 2;
          bVar11 = CARRY4(uVar2,uVar2);
          uVar2 = uVar2 * 2 + (uint)bVar13;
        } while (!bVar11 && !CARRY4(uVar8,(uint)bVar13));
        if (iVar5 < 1) {
          if ((iVar5 != 0) || (uVar2 = uVar2 + (0xfffffffe < uVar1), (uVar2 & 0x100000) == 0))
          goto LAB_08002d72;
          uVar1 = 0;
        }
        else {
          uVar8 = uVar7 * 2;
          uVar7 = iVar9 * 2 + (uint)CARRY4(uVar7,uVar7);
          bVar12 = uVar7 - uVar4 < (uint)(uVar3 <= uVar8);
          bVar11 = uVar4 < uVar7 || bVar12;
          if (uVar4 < uVar7 || bVar12) {
            bVar12 = (uVar7 - uVar4 != (uint)(uVar3 > uVar8) || uVar8 - uVar3 != 0) ||
                     (uVar1 & 1) != 0;
            bVar11 = CARRY4(uVar1,(uint)bVar12);
            uVar1 = uVar1 + bVar12;
          }
          uVar2 = uVar2 + iVar5 * 0x100000 + (uint)bVar11;
        }
        goto LAB_08002d4e;
      }
    }
  }
  else {
    if (uVar7 * 2 != 0xffe00000) {
      return x;
    }
    if (0xffdfffff < uVar4) {
      return -NAN;
    }
  }
  uVar1 = 0;
  uVar2 = 0x7ff00000;
LAB_08002d4e:
  return (double)CONCAT44(uVar2 | uVar6,uVar1);
}


/* @08002d88 boot_f64_trunc_u32_sat OK */

uint __stdcall_softfp boot_f64_trunc_u32_sat(double x)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = (uint)((ulonglong)x >> 0x20);
  if (!CARRY4(uVar3,uVar3)) {
    uVar1 = SUB84(x,0) >> 0x15 | uVar3 << 0xb | 0x80000000;
    iVar2 = ((uVar3 & 0x7fffffff) >> 0x14) - 0x3ff;
    if (-1 < iVar2) {
      uVar3 = 0x1f - iVar2;
      if (-1 < (int)uVar3) {
        return uVar1 >> (uVar3 & 0xff);
      }
      return (int)uVar1 >> 0x1f;
    }
  }
  return 0;
}


/* @08002db6 boot_FLASH_trap WARN */

void __stdcall_softfp boot_FLASH_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08002db8 boot_u32_to_f64 OK */

double __stdcall_softfp boot_u32_to_f64(uint x)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0x41d;
  iVar1 = 0;
  iVar2 = 0;
  if (x != 0) {
    for (; -1 < (int)x; x = x * 2) {
      iVar3 = iVar3 + -1;
    }
    iVar1 = x << 0x15;
    iVar2 = (x >> 0xb) + iVar3 * 0x100000;
  }
  return (double)CONCAT44(iVar2,iVar1);
}


/* @08002e92 boot_f64_sub OK */

double __stdcall_softfp boot_f64_sub(double x,double y)

{
  double dVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  bool bVar15;
  
  uVar4 = (uint)((ulonglong)y >> 0x20);
  uVar5 = SUB84(y,0);
  uVar6 = (uint)((ulonglong)x >> 0x20);
  uVar3 = SUB84(x,0);
  if (-1 < (int)(uVar6 ^ uVar4)) {
    lVar2 = CONCAT44((uVar6 - uVar4) - (uint)(uVar5 > uVar3),uVar3 - uVar5);
    if (uVar6 <= uVar4 && (uint)(uVar5 <= uVar3) <= uVar6 - uVar4) {
      y = (double)((longlong)y + lVar2);
      x = -(double)((longlong)x - lVar2);
    }
    uVar6 = (uint)((ulonglong)x >> 0x20);
    uVar3 = SUB84(x,0);
    uVar4 = (uint)((ulonglong)y >> 0x20);
    uVar5 = SUB84(y,0);
    if (0xffdfffff < uVar6 * 2) {
      if ((uVar4 & 0x7fffffff) != 0x7ff00000) {
        return x;
      }
      return (double)CONCAT44(0x7fffffff,uVar3);
    }
    uVar9 = (uVar6 & 0x7fffffff) >> 0x14;
    uVar12 = (uVar4 & 0x7fffffff) >> 0x14;
    if (uVar12 == 0) {
      if (uVar9 != 0) {
        return x;
      }
      return 0.0;
    }
    uVar12 = uVar9 - uVar12;
    if (0x36 < (int)uVar12) {
      return x;
    }
    uVar7 = uVar4 << 0xb | 0x80000000;
    uVar8 = uVar7 >> 0xb;
    uVar10 = uVar6 >> 0x14;
    uVar4 = (uVar6 << 0xb | 0x80000000) >> 0xb;
    if ((int)uVar12 < 2) {
      if (uVar12 == 1) {
        uVar12 = uVar5 << 0x1f;
        uVar5 = uVar5 >> 1 | uVar8 << 0x1f;
        uVar8 = uVar7 >> 0xc;
      }
      uVar11 = -uVar12;
      uVar7 = (uVar3 - uVar5) - (uint)(uVar12 != 0);
      uVar4 = (uVar4 - uVar8) - (uint)(uVar3 <= uVar5 && (uint)(uVar12 == 0) <= uVar3 - uVar5);
      if (uVar4 == 0) {
        if ((uVar7 == 0) && (uVar11 == 0)) {
          return (double)CONCAT44(uVar4,uVar7);
        }
      }
      else if ((uVar4 & 0x100000) != 0) goto LAB_08002f6e;
      uVar12 = uVar12 * -2;
      uVar3 = uVar7 * 2 + (uint)CARRY4(uVar11,uVar11);
      for (uVar5 = uVar4 * 2 +
                   (uint)(CARRY4(uVar7,uVar7) || CARRY4(uVar7 * 2,(uint)CARRY4(uVar11,uVar11)));
          uVar12 = uVar12 + 1, (uVar5 & 0x100000) == 0; uVar5 = uVar5 * 2 + (uint)bVar14) {
        bVar14 = CARRY4(uVar3,uVar3);
        uVar3 = uVar3 * 2;
      }
      if (uVar12 < uVar9) {
        return (double)CONCAT44(uVar5 & 0xffefffff | (uVar10 - uVar12) * 0x100000,uVar3);
      }
      return (double)((ulonglong)(uVar6 & 0x80000000) << 0x20);
    }
    if ((int)uVar12 < 0x21) {
      uVar9 = uVar5 >> (uVar12 & 0xff);
      uVar13 = (uVar5 >> (uVar12 & 0x1f) | uVar5 << 0x20 - (uVar12 & 0x1f)) ^ uVar9;
      uVar6 = uVar8 >> (uVar12 & 0x1f) | uVar8 << 0x20 - (uVar12 & 0x1f);
      uVar5 = (uVar6 << (uVar12 & 0xff)) >> (uVar12 & 0xff);
      uVar6 = uVar9 ^ uVar6 ^ uVar5;
      uVar7 = (uVar3 - uVar6) - (uint)(uVar13 != 0);
      uVar4 = (uVar4 - uVar5) - (uint)(uVar3 <= uVar6 && (uint)(uVar13 == 0) <= uVar3 - uVar6);
    }
    else {
      uVar9 = uVar8 >> (uVar12 - 0x20 & 0xff);
      uVar6 = uVar12 - 0x20 & 0x1f;
      uVar13 = ((uVar8 >> uVar6 | uVar8 << 0x20 - uVar6) ^ uVar9) + (uint)(uVar5 != 0);
      uVar7 = (uVar3 - uVar9) - (uint)(uVar13 != 0);
      uVar4 = uVar4 - (uVar3 <= uVar9 && (uint)(uVar13 == 0) <= uVar3 - uVar9);
    }
    uVar11 = -uVar13;
    if ((uVar4 & 0x100000) == 0) {
      uVar10 = uVar10 - 1;
      bVar15 = CARRY4(uVar11,uVar11);
      uVar11 = uVar13 * -2;
      uVar3 = uVar7 * 2;
      bVar14 = CARRY4(uVar7,uVar7);
      uVar7 = uVar7 * 2 + (uint)bVar15;
      uVar4 = uVar4 * 2 + (uint)(bVar14 || CARRY4(uVar3,(uint)bVar15));
    }
LAB_08002f6e:
    bVar14 = 0x80000000 < uVar11 || uVar11 + 0x80000000 < (uint)((uVar7 & 1) != 0);
    return (double)CONCAT44(uVar4 + (uVar10 - 1) * 0x100000 + (uint)CARRY4(uVar7,(uint)bVar14),
                            uVar7 + bVar14);
  }
  bVar14 = uVar6 <= (uVar4 ^ 0x80000000);
  if ((uVar4 ^ 0x80000000) == uVar6) {
    bVar14 = uVar3 <= uVar5;
  }
  dVar1 = x;
  if (bVar14 && x != -y) {
    dVar1 = -y;
    y = x;
  }
  uVar4 = (uint)((ulonglong)y >> 0x20);
  uVar5 = SUB84(y,0);
  uVar6 = (uint)((ulonglong)dVar1 >> 0x20);
  uVar3 = SUB84(dVar1,0);
  uVar12 = (uVar6 & 0x7fffffff) >> 0x14;
  uVar9 = (uVar4 & 0x7fffffff) >> 0x14;
  if (uVar9 == 0) {
    return dVar1;
  }
  if ((uVar12 + 1 & 0x7ff) == 0) {
    return dVar1;
  }
  uVar12 = uVar12 - uVar9;
  if (0x35 < (int)uVar12) {
    return dVar1;
  }
  uVar4 = (uVar4 << 0xb | 0x80000000) >> 0xb;
  uVar9 = uVar6 >> 0x14;
  uVar6 = (int)(uVar6 << 0xb | 0x80000000) >> 0xb;
  if ((int)uVar12 < 0x20) {
    uVar7 = uVar5 >> (uVar12 & 0xff);
    uVar5 = (uVar5 >> (uVar12 & 0x1f) | uVar5 << 0x20 - (uVar12 & 0x1f)) ^ uVar7;
    uVar4 = uVar4 >> (uVar12 & 0x1f) | uVar4 << 0x20 - (uVar12 & 0x1f);
    uVar8 = (uVar4 << (uVar12 & 0xff)) >> (uVar12 & 0xff);
    uVar4 = uVar7 ^ uVar4 ^ uVar8;
    uVar12 = uVar3 + uVar4;
    uVar7 = uVar6 + uVar8 + (uint)CARRY4(uVar3,uVar4);
    if (!CARRY4(uVar6,uVar8) && !CARRY4(uVar6 + uVar8,(uint)CARRY4(uVar3,uVar4))) goto LAB_08002e60;
  }
  else {
    uVar12 = uVar12 - 0x20;
    if (uVar12 != 0) {
      uVar7 = uVar4 >> (uVar12 & 0x1f);
      uVar8 = uVar4 << 0x20 - (uVar12 & 0x1f);
      uVar4 = uVar4 >> (uVar12 & 0xff);
      uVar5 = ((uVar7 | uVar8) ^ uVar4) + (uint)(uVar5 != 0);
    }
    uVar12 = uVar3 + uVar4;
    uVar7 = uVar6 + CARRY4(uVar3,uVar4);
    if (!CARRY4(uVar6,(uint)CARRY4(uVar3,uVar4))) goto LAB_08002e60;
  }
  if ((uVar9 + 2 & 0x7ff) == 0) {
    return (double)((ulonglong)((uVar9 + 1) * 0x100000) << 0x20);
  }
  uVar5 = uVar12 * -0x80000000 + (uint)(uVar5 != 0);
  uVar12 = uVar12 >> 1 | uVar7 << 0x1f;
  uVar7 = uVar7 >> 1;
LAB_08002e60:
  bVar14 = 0x80000000 < uVar5 || uVar5 + 0x80000000 < (uint)((uVar12 & 1) != 0);
  return (double)CONCAT44(uVar7 + (uVar9 + 1) * 0x100000 + (uint)CARRY4(uVar12,(uint)bVar14),
                          uVar12 + bVar14);
}


/* @08002f80 boot_f64_mul OK */

double __stdcall_softfp boot_f64_mul(double x,double y)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  bool bVar16;
  bool bVar17;
  
  uVar4 = (uint)((ulonglong)y >> 0x20);
  uVar3 = SUB84(y,0);
  uVar2 = (uint)((ulonglong)x >> 0x20);
  uVar11 = SUB84(x,0);
  uVar10 = (uVar2 ^ uVar4) & 0x80000000;
  uVar6 = uVar4 * 2;
  if (uVar2 * 2 < 0xffe00000) {
    if (0xffdfffff < uVar6) {
      if (uVar6 != 0xffe00000) {
        return -NAN;
      }
      goto joined_r0x08002fb2;
    }
    uVar6 = (uVar2 & 0x7fffffff) >> 0x14;
    if ((uVar6 == 0) || (uVar12 = (uVar4 & 0x7fffffff) >> 0x14, uVar12 == 0)) {
LAB_08002fa4:
      return (double)((ulonglong)uVar10 << 0x20);
    }
    iVar7 = uVar6 + uVar12;
    uVar4 = uVar4 << 0xb;
    uVar5 = uVar4 | 0x80000000;
    iVar13 = (uVar11 & 0x1f) * 0x800;
    uVar1 = SUB82(y,0);
    uVar8 = iVar13 * (uVar3 >> 0x10) + (iVar13 * (uint)uVar1 >> 0x10);
    uVar9 = iVar13 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar8 >> 0x10);
    uVar12 = iVar13 * (uVar5 >> 0x1b) + (uVar9 >> 0x10);
    uVar6 = (uVar11 & 0x1fffff) >> 5;
    uVar8 = uVar6 * uVar1 + (uVar8 & 0xffff);
    uVar9 = uVar6 * (uVar3 >> 0x10) + (uVar8 >> 0x10) + (uVar9 & 0xffff);
    uVar14 = uVar6 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar9 >> 0x10) + (uVar12 & 0xffff);
    uVar12 = uVar6 * (uVar5 >> 0x1b) + (uVar12 >> 0x10) + (uVar14 >> 0x10);
    uVar6 = uVar2 << 0xb & 0xffff | uVar11 >> 0x15;
    uVar11 = uVar6 * (uVar3 & 0xffff) + (uVar9 & 0xffff);
    uVar9 = uVar6 * (uVar3 >> 0x10) + (uVar11 >> 0x10) + (uVar14 & 0xffff);
    uVar14 = uVar6 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar9 >> 0x10) + (uVar12 & 0xffff);
    uVar12 = uVar6 * (uVar5 >> 0x1b) + (uVar12 >> 0x10) + (uVar14 >> 0x10);
    uVar15 = (uVar2 << 0xb | 0x80000000) >> 0x10;
    uVar2 = uVar15 * uVar1 + (uVar9 & 0xffff);
    uVar6 = uVar2 * 0x10000 | iVar13 * (uint)uVar1 & 0xffff | uVar8 & 0xffff | uVar11 & 0xffff;
    uVar2 = uVar15 * (uVar3 >> 0x10) + (uVar2 >> 0x10) + (uVar14 & 0xffff);
    uVar11 = uVar15 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar12 & 0xffff) + (uVar2 >> 0x10);
    uVar2 = uVar2 & 0xffff | uVar11 * 0x10000;
    uVar11 = (uVar12 >> 0x10) + (uVar11 >> 0x10) + uVar15 * (uVar5 >> 0x1b);
    if ((uVar11 & 0x100000) == 0) {
      bVar16 = CARRY4(uVar6,uVar6);
      uVar6 = uVar6 * 2;
      uVar3 = uVar2 * 2;
      bVar17 = CARRY4(uVar2,uVar2);
      uVar2 = uVar2 * 2 + (uint)bVar16;
      uVar11 = uVar11 * 2 + (uint)(bVar17 || CARRY4(uVar3,(uint)bVar16));
      iVar7 = iVar7 + -1;
    }
    iVar13 = iVar7 + -0x3ff;
    if (iVar7 < 0x3ff) {
      if (iVar13 == -1) {
        iVar7 = uVar2 + 1;
        uVar11 = uVar11 + (0xfffffffe < uVar2);
        if ((uVar11 & 0x200000) != 0) {
          uVar11 = uVar11 >> 1;
          goto LAB_080030ea;
        }
      }
      goto LAB_08002fa4;
    }
    if (iVar13 < 0x7fe) {
      bVar17 = 0x80000000 < uVar6 || uVar6 + 0x80000000 < (uint)((uVar2 & 1) != 0);
      iVar7 = uVar2 + bVar17;
      uVar11 = uVar11 + iVar13 * 0x100000 + (uint)CARRY4(uVar2,(uint)bVar17);
      goto LAB_080030ea;
    }
  }
  else {
    if (uVar2 * 2 != 0xffe00000) {
      return x;
    }
    uVar2 = uVar4;
    if (0xffe00000 < uVar6) {
      return -NAN;
    }
joined_r0x08002fb2:
    if ((uVar2 & 0x7fffffff) >> 0x14 == 0) {
      return -NAN;
    }
  }
  iVar7 = 0;
  uVar11 = 0x7ff00000;
LAB_080030ea:
  return (double)CONCAT44(uVar11 | uVar10,iVar7);
}


/* @08003104 boot_i64_divmod WARN */

/* WARNING: Removing unreachable block (ram,0x0800319e) */
/* Quotient in r1:r0. Also returns remainder in r3:r2; not expressible by this ordinary C prototype.
    */

longlong __stdcall_softfp boot_i64_divmod(longlong dividend,longlong divisor)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined4 extraout_r0;
  uint uVar4;
  undefined4 extraout_r1;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  bool bVar12;
  ulonglong uVar13;
  
  iVar7 = (int)((ulonglong)divisor >> 0x20);
  iVar5 = (int)divisor;
  uVar11 = (uint)((ulonglong)dividend >> 0x20);
  uVar3 = (uint)dividend;
  uVar9 = -(iVar7 >> 0x1f);
  if (uVar9 != 0) {
    iVar7 = -iVar7;
    iVar2 = -iVar5;
    divisor = CONCAT44(iVar7,iVar2);
    if (iVar5 != 0) {
      divisor = CONCAT44(iVar7 + -1,iVar2);
    }
  }
  uVar8 = (uint)((ulonglong)divisor >> 0x20);
  uVar6 = (uint)divisor;
  uVar9 = uVar9 ^ (int)uVar11 >> 0x20;
  if (uVar9 != 0) {
    if (((int)uVar11 >> 0x1f & 1U) != 0) {
      dividend = CONCAT44(-(uint)(uVar3 != 0) - uVar11,-uVar3);
    }
    uVar13 = boot_u64_divmod(dividend,divisor);
    if ((int)(uVar9 << 0x1f) < 0) {
      uVar13 = CONCAT44(-(uint)((int)uVar13 != 0) - (int)(uVar13 >> 0x20),-(int)uVar13);
    }
    return uVar13;
  }
  if (divisor == 0) {
    boot_div64_zero_hook();
    return CONCAT44(extraout_r1,extraout_r0);
  }
  if ((ulonglong)dividend < (ulonglong)divisor) {
    return 0;
  }
  if (uVar8 == 0) {
    uVar9 = 0;
    uVar4 = 1;
    do {
      bVar12 = CARRY4(uVar11,uVar11);
      uVar11 = uVar11 * 2;
      uVar9 = uVar9 * 2 + (uint)bVar12;
      bVar12 = uVar6 <= uVar9;
      if (bVar12) {
        uVar9 = uVar9 - uVar6;
      }
      uVar10 = uVar4 * 2;
      bVar1 = CARRY4(uVar4,uVar4);
      uVar4 = uVar4 * 2 + (uint)bVar12;
    } while (!bVar1 && !CARRY4(uVar10,(uint)bVar12));
  }
  else {
    uVar4 = 0;
    uVar9 = uVar11;
  }
  uVar13 = (ulonglong)uVar9;
  uVar11 = 1;
  do {
    while( true ) {
      uVar9 = (uint)uVar13;
      bVar12 = CARRY4(uVar3,uVar3);
      uVar3 = uVar3 * 2;
      uVar10 = uVar9 * 2 + (uint)bVar12;
      uVar9 = (int)(uVar13 >> 0x20) * 2 +
              (uint)(CARRY4(uVar9,uVar9) || CARRY4(uVar9 * 2,(uint)bVar12));
      uVar13 = CONCAT44((uVar9 - uVar8) - (uint)(uVar6 > uVar10),uVar10 - uVar6);
      if (uVar8 < uVar9 || uVar9 - uVar8 < (uint)(uVar6 <= uVar10)) break;
      uVar13 = divisor + uVar13;
      bVar12 = CARRY4(uVar11,uVar11);
      uVar11 = uVar11 * 2;
      if (bVar12) goto LAB_08003188;
    }
    iVar7 = uVar11 * 2;
    bVar12 = CARRY4(uVar11,uVar11);
    uVar11 = uVar11 * 2 + 1;
  } while (!bVar12 && iVar7 != -1);
LAB_08003188:
  return CONCAT44(uVar4,uVar11);
}


/* @08003142 boot_u64_divmod WARN */

/* WARNING: Removing unreachable block (ram,0x0800319e) */
/* Quotient in r1:r0. Also returns remainder in r3:r2; not expressible by this ordinary C prototype.
    */

ulonglong __stdcall_softfp boot_u64_divmod(ulonglong dividend,ulonglong divisor)

{
  bool bVar1;
  int iVar2;
  ulonglong uVar3;
  uint uVar4;
  undefined4 extraout_r0;
  uint uVar5;
  undefined4 extraout_r1;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  
  uVar7 = (uint)(divisor >> 0x20);
  uVar6 = (uint)divisor;
  uVar10 = (uint)(dividend >> 0x20);
  uVar4 = (uint)dividend;
  if (divisor == 0) {
    boot_div64_zero_hook();
    return CONCAT44(extraout_r1,extraout_r0);
  }
  if (dividend < divisor) {
    return 0;
  }
  if (uVar7 == 0) {
    uVar9 = 0;
    uVar5 = 1;
    do {
      bVar11 = CARRY4(uVar10,uVar10);
      uVar10 = uVar10 * 2;
      uVar9 = uVar9 * 2 + (uint)bVar11;
      bVar11 = uVar6 <= uVar9;
      if (bVar11) {
        uVar9 = uVar9 - uVar6;
      }
      uVar8 = uVar5 * 2;
      bVar1 = CARRY4(uVar5,uVar5);
      uVar5 = uVar5 * 2 + (uint)bVar11;
    } while (!bVar1 && !CARRY4(uVar8,(uint)bVar11));
  }
  else {
    uVar5 = 0;
    uVar9 = uVar10;
  }
  uVar3 = (ulonglong)uVar9;
  uVar10 = 1;
  do {
    while( true ) {
      uVar9 = (uint)uVar3;
      bVar11 = CARRY4(uVar4,uVar4);
      uVar4 = uVar4 * 2;
      uVar8 = uVar9 * 2 + (uint)bVar11;
      uVar9 = (int)(uVar3 >> 0x20) * 2 +
              (uint)(CARRY4(uVar9,uVar9) || CARRY4(uVar9 * 2,(uint)bVar11));
      uVar3 = CONCAT44((uVar9 - uVar7) - (uint)(uVar6 > uVar8),uVar8 - uVar6);
      if (uVar7 < uVar9 || uVar9 - uVar7 < (uint)(uVar6 <= uVar8)) break;
      uVar3 = divisor + uVar3;
      bVar11 = CARRY4(uVar10,uVar10);
      uVar10 = uVar10 * 2;
      if (bVar11) goto LAB_08003188;
    }
    iVar2 = uVar10 * 2;
    bVar11 = CARRY4(uVar10,uVar10);
    uVar10 = uVar10 * 2 + 1;
  } while (!bVar11 && iVar2 != -1);
LAB_08003188:
  return CONCAT44(uVar5,uVar10);
}


/* @080031ac boot_constraint_abort OK */

void __stdcall_softfp boot_constraint_abort(void)

{
  boot_semihost_exit();
  return;
}


/* @080031b6 boot_RCC_CRS_trap WARN */

void __stdcall_softfp boot_RCC_CRS_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080031b8 boot_div64_zero_hook OK */

void __stdcall_softfp boot_div64_zero_hook(void)

{
  return;
}


/* @080031ba boot_EXTI2_3_trap WARN */

void __stdcall_softfp boot_EXTI2_3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080031bc boot_semihost_exit OK */

void __stdcall_softfp boot_semihost_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}


/* @080031c8 boot_rcc_config_oscillators OK */

int __stdcall_softfp boot_rcc_config_oscillators(L434_Osc *cfg)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  
  puVar1 = DAT_08003460;
  if ((int)((uint)(byte)cfg->mask << 0x1f) < 0) {
    if (((DAT_08003460[3] & 0xc) == 8) ||
       (((DAT_08003460[3] & 0xc) == 0xc && ((DAT_08003460[3] & 0x10000) != 0)))) {
      if (((int)(*DAT_08003460 << 0xe) < 0) && (cfg->hse == 0)) {
        return 1;
      }
    }
    else {
      if (cfg->hse == 0x10000) {
        *DAT_08003460 = *DAT_08003460 | 0x10000;
      }
      else if (cfg->hse == 0x50000) {
        *DAT_08003460 = *DAT_08003460 | 0x40000;
        *puVar1 = *puVar1 | 0x10000;
      }
      else {
        *DAT_08003460 = DAT_080034f4 & *DAT_08003460;
        *puVar1 = DAT_080034f8 & *puVar1;
      }
      if (cfg->hse == 0) {
        uVar4 = boot_get_ticks();
        while ((*puVar1 & 0x20000) != 0) {
          uVar5 = boot_get_ticks();
          if (100 < uVar5 - uVar4) {
            return 3;
          }
        }
      }
      else {
        uVar4 = boot_get_ticks();
        while ((*puVar1 & 0x20000) == 0) {
          uVar5 = boot_get_ticks();
          if (100 < uVar5 - uVar4) {
            return 3;
          }
        }
      }
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1e) < 0) {
    if (((puVar1[3] & 0xc) == 4) || (((puVar1[3] & 0xc) == 0xc && (-1 < (int)(puVar1[3] << 0xf)))))
    {
      if (((int)(*puVar1 << 0x1d) < 0) && (cfg->hsi != 1)) {
        return 1;
      }
      puVar1[1] = cfg->hsi_trim << 8 | DAT_080035b0 & puVar1[1];
    }
    else if (cfg->hsi == 0) {
      *puVar1 = *puVar1 & 0xfffffffe;
      uVar4 = boot_get_ticks();
      while ((*puVar1 & 4) != 0) {
        uVar5 = boot_get_ticks();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
    }
    else {
      *puVar1 = cfg->hsi | *puVar1 & 0xfffffff6;
      uVar4 = boot_get_ticks();
      while ((*puVar1 & 4) == 0) {
        uVar5 = boot_get_ticks();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
      puVar1[1] = cfg->hsi_trim << 8 | DAT_080035b0 & puVar1[1];
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1b) < 0) {
    uVar4 = (uint)puVar1 >> 0x15;
    if ((puVar1[3] & 0xc) == 0) {
      if (((uVar4 & *puVar1) != 0) && (cfg->msi == 0)) {
        return 1;
      }
      uVar4 = cfg->msi_range;
      if ((puVar1[1] & 0xe000) < uVar4) {
        iVar3 = boot_set_msi_flash_latency(uVar4);
        if (iVar3 != 0) {
          return 1;
        }
        puVar1[1] = cfg->msi_range | DAT_080035b4 & puVar1[1];
        puVar1[1] = cfg->msi_trim << 0x18 | puVar1[1] & 0xffffff;
      }
      else {
        puVar1[1] = uVar4 | DAT_080035b4 & puVar1[1];
        puVar1[1] = cfg->msi_trim << 0x18 | puVar1[1] & 0xffffff;
        iVar3 = boot_set_msi_flash_latency(cfg->msi_range);
        if (iVar3 != 0) {
          return 1;
        }
      }
      *DAT_08003678 =
           (uint)((1 << ((cfg->msi_range >> 0xd) + 1 & 0xff)) << 0xf) >>
           *(sbyte *)(DAT_08003674 + (puVar1[3] >> 4 & 0xf));
      boot_systick_init_1ms(0);
    }
    else if (cfg->msi == 0) {
      *puVar1 = DAT_0800367c & *puVar1;
      uVar5 = boot_get_ticks();
      while ((*puVar1 & uVar4) != 0) {
        uVar6 = boot_get_ticks();
        if (2 < uVar6 - uVar5) {
          return 3;
        }
      }
    }
    else {
      *puVar1 = (uint)puVar1 >> 0x16 | *puVar1;
      uVar5 = boot_get_ticks();
      while ((*puVar1 & uVar4) == 0) {
        uVar6 = boot_get_ticks();
        if (2 < uVar6 - uVar5) {
          return 3;
        }
      }
      puVar1[1] = cfg->msi_range | DAT_080035b4 & puVar1[1];
      puVar1[1] = cfg->msi_trim << 0x18 | puVar1[1] & 0xffffff;
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1c) < 0) {
    if (cfg->lsi == 0) {
      puVar1[0x14] = puVar1[0x14] & 0xfffffffe;
      uVar4 = boot_get_ticks();
      while ((puVar1[0x14] & 2) != 0) {
        uVar5 = boot_get_ticks();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
    }
    else {
      puVar1[0x14] = puVar1[0x14] | 1;
      uVar4 = boot_get_ticks();
      while ((puVar1[0x14] & 2) == 0) {
        uVar5 = boot_get_ticks();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1d) < 0) {
    bVar7 = (puVar1[0xe] & 0x10000000) == 0;
    if (bVar7) {
      puVar1[0xe] = puVar1[0xe] | 0x10000000;
    }
    puVar2 = DAT_08003680;
    uVar4 = (uint)puVar1 >> 0x16;
    if ((*DAT_08003680 & uVar4) == 0) {
      *DAT_08003680 = *DAT_08003680 | uVar4;
      uVar5 = boot_get_ticks();
      while ((*puVar2 & uVar4) == 0) {
        uVar6 = boot_get_ticks();
        if (100 < uVar6 - uVar5) {
          return 3;
        }
      }
    }
    uVar5 = cfg->lse;
    if (uVar5 == uVar4) {
      puVar1[0x14] = uVar4 | puVar1[0x14];
    }
    else if (uVar5 == 0) {
      puVar1[0x14] = DAT_0800367c & puVar1[0x14];
      puVar1[0x14] = DAT_08003684 & puVar1[0x14];
    }
    else if (uVar5 == 0x500) {
      puVar1[0x14] = (uint)puVar1 >> 0x14 | puVar1[0x14];
      puVar1[0x14] = uVar4 | puVar1[0x14];
    }
    else {
      puVar1[0x14] = DAT_0800367c & puVar1[0x14];
      puVar1[0x14] = DAT_08003684 & puVar1[0x14];
    }
    if (cfg->lse == 0) {
      uVar4 = boot_get_ticks();
      while ((puVar1[0x14] & (uint)puVar1 >> 0x15) != 0) {
        uVar5 = boot_get_ticks();
        if (DAT_080037f0 <= uVar5 - uVar4) {
          return 3;
        }
      }
    }
    else {
      uVar4 = boot_get_ticks();
      while ((puVar1[0x14] & (uint)puVar1 >> 0x15) == 0) {
        uVar5 = boot_get_ticks();
        if (DAT_080037f0 <= uVar5 - uVar4) {
          return 3;
        }
      }
    }
    if (bVar7) {
      puVar1[0xe] = DAT_080037f4 & puVar1[0xe];
    }
  }
  puVar2 = DAT_080037f8;
  if ((int)((uint)(byte)cfg->mask << 0x1a) < 0) {
    if (cfg->hsi48 == 0) {
      puVar1[2] = puVar1[2] & 0xfffffffe;
      *puVar2 = DAT_080037fc & *puVar2;
      uVar4 = boot_get_ticks();
      do {
        if ((puVar1[2] & 2) == 0) goto LAB_080035e0;
        uVar5 = boot_get_ticks();
      } while (uVar5 - uVar4 < 3);
    }
    else {
      puVar1[2] = puVar1[2] | 1;
      puVar1[0xd] = puVar1[0xd] | 1;
      *puVar2 = (uint)puVar2 >> 0x11 | *puVar2;
      uVar4 = boot_get_ticks();
      do {
        if ((puVar1[2] & 2) != 0) goto LAB_080035e0;
        uVar5 = boot_get_ticks();
      } while (uVar5 - uVar4 < 3);
    }
  }
  else {
LAB_080035e0:
    if (cfg->pll_state == 0) {
      return 0;
    }
    if ((puVar1[3] & 0xc) == 0xc) {
      return 1;
    }
    if (cfg->pll_state == 2) {
      *puVar1 = DAT_08003800 & *puVar1;
      uVar4 = boot_get_ticks();
      do {
        if ((*puVar1 & 0x2000000) == 0) {
          puVar1[3] = cfg->pll_div | cfg->pll_mul | cfg->pll_source | DAT_0800387c & puVar1[3];
          *puVar1 = *puVar1 | 0x1000000;
          uVar4 = boot_get_ticks();
          do {
            if ((*puVar1 & 0x2000000) != 0) {
              return 0;
            }
            uVar5 = boot_get_ticks();
          } while (uVar5 - uVar4 < 3);
          return 3;
        }
        uVar5 = boot_get_ticks();
      } while (uVar5 - uVar4 < 3);
    }
    else {
      *puVar1 = DAT_08003800 & *puVar1;
      uVar4 = boot_get_ticks();
      do {
        if ((*puVar1 & 0x2000000) == 0) {
          return 0;
        }
        uVar5 = boot_get_ticks();
      } while (uVar5 - uVar4 < 3);
    }
  }
  return 3;
}


/* @08003688 boot_rcc_config_clocks OK */

int __stdcall_softfp boot_rcc_config_clocks(L434_Clock *cfg,uint latency)

{
  uint *puVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  puVar1 = DAT_08003880;
  if ((latency <= (*DAT_08003880 & 1)) ||
     (*DAT_08003880 = latency | *DAT_08003880 & 0xfffffffe, (*puVar1 & 1) == latency)) {
    piVar2 = DAT_08003884;
    if ((int)((uint)(byte)cfg->mask << 0x1e) < 0) {
      DAT_08003884[3] = cfg->ahb_div | DAT_08003884[3] & 0xffffff0fU;
    }
    if ((cfg->mask & 1) == 0) {
LAB_0800377c:
      if (((*puVar1 & 1) <= latency) ||
         (*puVar1 = latency | *puVar1 & 0xfffffffe, (*puVar1 & 1) == latency)) {
        if ((int)((uint)(byte)cfg->mask << 0x1d) < 0) {
          piVar2[3] = cfg->apb1_div | DAT_08003888 & piVar2[3];
        }
        if ((int)((uint)(byte)cfg->mask << 0x1c) < 0) {
          piVar2[3] = cfg->apb2_div << 3 | DAT_0800388c & piVar2[3];
        }
        uVar3 = boot_rcc_sysclk_hz();
        *DAT_080038f8 = uVar3 >> *(sbyte *)(DAT_08003890 + ((uint)piVar2[3] >> 4 & 0xf));
        boot_systick_init_1ms(0);
        return 0;
      }
    }
    else {
      uVar3 = cfg->sysclk_source;
      if (uVar3 == 2) {
        iVar5 = *piVar2 << 0xe;
      }
      else if (uVar3 == 3) {
        iVar5 = *piVar2 << 6;
      }
      else if (uVar3 == 1) {
        iVar5 = *piVar2 << 0x1d;
      }
      else {
        iVar5 = *piVar2 << 0x16;
      }
      if (iVar5 < 0) {
        piVar2[3] = uVar3 | piVar2[3] & 0xfffffffcU;
        uVar3 = boot_get_ticks();
        uVar4 = cfg->sysclk_source;
        if (uVar4 == 2) {
          do {
            if ((piVar2[3] & 0xcU) == 8) goto LAB_0800377c;
            uVar4 = boot_get_ticks();
          } while (uVar4 - uVar3 < DAT_080037f0);
        }
        else if (uVar4 == 3) {
          do {
            if ((piVar2[3] & 0xcU) == 0xc) goto LAB_0800377c;
            uVar4 = boot_get_ticks();
          } while (uVar4 - uVar3 < DAT_080037f0);
        }
        else if (uVar4 == 1) {
          do {
            if ((piVar2[3] & 0xcU) == 4) goto LAB_0800377c;
            uVar4 = boot_get_ticks();
          } while (uVar4 - uVar3 < DAT_080037f0);
        }
        else {
          do {
            if ((piVar2[3] & 0xcU) == 0) goto LAB_0800377c;
            uVar4 = boot_get_ticks();
          } while (uVar4 - uVar3 < DAT_080037f0);
        }
        return 3;
      }
    }
  }
  return 1;
}


/* @08003804 boot_rcc_sysclk_hz OK */

uint __stdcall_softfp boot_rcc_sysclk_hz(void)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  
  uVar2 = DAT_08003884[3];
  uVar1 = uVar2 & 0xc;
  if (uVar1 == 4) {
    if (*DAT_08003884 << 0x1b < 0) {
      return DAT_08003900;
    }
    return DAT_08003904;
  }
  if (uVar1 == 8) {
    return DAT_08003908;
  }
  if (uVar1 != 0xc) {
    return (1 << ((uint)DAT_08003884[1] >> 0xd & 7) + 1) << 0xf;
  }
  uVar1 = (uint)*(byte *)(DAT_0800390c + (uVar2 >> 0x12 & 0xf));
  uVar2 = (uVar2 >> 0x16 & 3) + 1;
  if (DAT_08003884[3] << 0xf < 0) {
    uVar3 = boot_unsigned_divmod(DAT_08003908 * uVar1,uVar2);
    return (uint)uVar3;
  }
  if (*DAT_08003884 << 0x1b < 0) {
    uVar3 = boot_unsigned_divmod(DAT_08003900 * uVar1,uVar2);
    return (uint)uVar3;
  }
  uVar3 = boot_unsigned_divmod(DAT_08003904 * uVar1,uVar2);
  return (uint)uVar3;
}


/* @08003894 boot_set_msi_flash_latency OK */

int __stdcall_softfp boot_set_msi_flash_latency(uint range)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = DAT_08003914;
  puVar1 = DAT_080038fc;
  uVar3 = 0;
  if ((*DAT_080038fc & 0xf0) == 0) {
    if ((DAT_080038fc[0xb] & 0x10000000) == 0) {
      DAT_080038fc[0xb] = DAT_080038fc[0xb] | 0x10000000;
      uVar4 = *puVar2;
      puVar1[0xb] = DAT_08003918 & puVar1[0xb];
    }
    else {
      uVar4 = *DAT_08003914;
    }
    if (((uVar4 & 0x1800) == 0x1800) && (range == 0xc000)) {
      uVar3 = 1;
    }
  }
  puVar1 = DAT_08003910;
  *DAT_08003910 = *DAT_08003910 & 0xfffffffe | uVar3;
  return (uint)((*puVar1 & 1) != uVar3);
}


/* @0800391c boot_get_ticks OK */

uint __stdcall_softfp boot_get_ticks(void)

{
  return *DAT_08003924;
}


/* @08003928 boot_core_set_exception_priority OK */

void __stdcall_softfp boot_core_set_exception_priority(int irq,uint priority)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = (irq & 3U) << 3;
  uVar3 = ~(0xff << iVar4);
  uVar2 = ((priority & 3) << 6) << iVar4;
  if (irq < 0) {
    puVar1 = (uint *)(DAT_08003c1c + ((irq & 0xfU) - 8 & 0xfffffffc));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  else {
    puVar1 = (uint *)(DAT_08003c20 + (irq & 0xfffffffcU));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  return;
}


/* @0800396e boot_init_connection_events OK */

void __stdcall_softfp boot_init_connection_events(void)

{
  undefined1 *puVar1;
  uint *puVar2;
  uint uVar3;
  uint *puVar4;
  undefined4 *puVar5;
  
  puVar1 = DAT_08003c24;
  *DAT_08003c24 = 0;
  puVar1[1] = 0;
  *(undefined4 *)(puVar1 + 4) = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  *DAT_08003c28 = *DAT_08003c28 & 0xffffff1f | 0x20;
  uVar3 = DAT_08003c30;
  puVar2 = DAT_08003c2c;
  DAT_08003c2c[1] = DAT_08003c2c[1] & DAT_08003c30;
  puVar2[3] = uVar3 & puVar2[3];
  puVar2[2] = puVar2[2] | 0x10000;
  puVar2[5] = 0x10000;
  *puVar2 = *puVar2 | 0x10000;
  boot_power_enable_voltage_detector();
  boot_hal_set_priority(1,3);
  boot_hal_enable_irq(1);
  uVar3 = DAT_08003c34;
  puVar2[1] = puVar2[1] & DAT_08003c34;
  puVar2[3] = uVar3 & puVar2[3];
  puVar2[2] = puVar2[2] | 0x20000;
  puVar2[5] = 0x20000;
  *puVar2 = *puVar2 | 0x20000;
  uVar3 = DAT_08003c38;
  puVar2[1] = puVar2[1] & DAT_08003c38;
  puVar2[3] = uVar3 & puVar2[3];
  puVar2[2] = puVar2[2] | 0x100000;
  puVar2[5] = 0x100000;
  *puVar2 = *puVar2 | 0x100000;
  boot_hal_set_priority(2,3);
  boot_hal_enable_irq(2);
  puVar4 = DAT_08003cfc;
  *DAT_08003cfc = *DAT_08003cfc & 0xfffffff0;
  *puVar4 = *puVar4 | 5;
  *puVar2 = *puVar2 & 0xfffffffe;
  puVar2[1] = puVar2[1] & 0xfffffffe;
  puVar2[3] = puVar2[3] & 0xfffffffe;
  puVar2[2] = puVar2[2] | 1;
  puVar2[5] = 1;
  boot_hal_set_priority(5,3);
  boot_hal_enable_irq(5);
  *DAT_08003d00 = *DAT_08003d00 | 0x80000000;
  puVar5 = DAT_08003d04;
  DAT_08003d04[3] = 0;
  puVar5[1] = 2;
  puVar5[2] = 0xe00;
  boot_hal_set_priority(0xd,3);
  boot_hal_enable_irq(0xd);
  *puVar5 = 2;
  puVar4[4] = DAT_08003d80;
  puVar4[5] = DAT_08003d84;
  uVar3 = DAT_08003ddc;
  *puVar2 = *puVar2 & DAT_08003ddc;
  puVar2[1] = uVar3 & puVar2[1];
  puVar2[3] = puVar2[3] | 0x200000;
  puVar2[2] = puVar2[2] | 0x200000;
  puVar2[5] = 0x200000;
  boot_hal_set_priority(0xc,1);
  boot_hal_enable_irq(0xc);
  return;
}


/* @08003ab6 boot_power_enable_backup_access OK */

int __stdcall_softfp boot_power_enable_backup_access(void)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = DAT_08003c28;
  if ((*DAT_08003c28 & 0x100) == 0) {
    *DAT_08003c28 = *DAT_08003c28 | 0x100;
    uVar2 = boot_get_ticks();
    while ((*puVar1 & 0x100) == 0) {
      uVar3 = boot_get_ticks();
      if (100 < uVar3 - uVar2) {
        boot_lcd_set_symbol(7);
        return 0;
      }
    }
  }
  return 1;
}


/* @08003aee boot_systick_init_1ms OK */

int __stdcall_softfp boot_systick_init_1ms(uint priority)

{
  undefined4 *puVar1;
  uint uVar2;
  ulonglong uVar3;
  
  uVar3 = boot_unsigned_divmod(*DAT_08003de0,1000);
  puVar1 = DAT_08003de4;
  uVar2 = (int)uVar3 - 1;
  if (0xffffff < uVar2) {
    return 1;
  }
  DAT_08003de4[1] = uVar2;
  boot_core_set_exception_priority(-1,priority);
  puVar1[2] = 0;
  *puVar1 = 7;
  return 0;
}


/* @08003b26 boot_clock_setup OK */

void __stdcall_softfp boot_clock_setup(void)

{
  undefined4 *puVar1;
  int iVar2;
  L434_Clock local_88;
  L434_PeriphClock local_74;
  L434_Osc local_4c;
  
  boot_mem_fill_aligned(&local_4c,0x38,0);
  boot_mem_fill_aligned(&local_74,0x28,0);
  boot_mem_fill_aligned(&local_88,0x14,0);
  puVar1 = DAT_08003de8;
  DAT_08003de8[8] = DAT_08003de8[8] | 0x10000000;
  puVar1[7] = puVar1[7] | 1;
  iVar2 = boot_power_enable_backup_access();
  if (iVar2 == 1) {
    if ((int)(puVar1[0xe] << 0x11) < 0) {
      puVar1[0xe] = DAT_08003dec & puVar1[0xe];
      puVar1[0xe] = DAT_08003df0 & puVar1[0xe];
      boot_rcc_disable_lse_css_and_irq();
      *puVar1 = 0x80;
      puVar1[0xe] = puVar1[0xe] | 0x80000;
      puVar1[0xe] = DAT_08003e94 & puVar1[0xe];
    }
    puVar1[0xe] = puVar1[0xe] | 0x1800;
    local_4c.mask = 0x1c;
    local_4c.msi = 1;
    local_4c.msi_trim = 0;
    local_4c.msi_range = 0x8000;
    local_4c.pll_state = 1;
    local_4c.lse = 0x100;
    local_4c.lsi = 1;
    boot_rcc_config_oscillators(&local_4c);
    local_88.mask = 1;
    local_88.sysclk_source = 0;
    local_88.ahb_div = 0;
    local_88.apb1_div = 0;
    local_88.apb2_div = 0;
    boot_rcc_config_clocks(&local_88,0);
    *DAT_08003c28 = *DAT_08003c28 | 0x1800;
    local_74.mask = 0x8e0;
    local_74.usb = 0x4000000;
    if ((int)(puVar1[0xe] << 0x16) < 0) {
      local_74.rtc = 0x10000;
      local_74.lcd = 0x10000;
      local_74.lptim1 = 0xc0000;
    }
    else {
      local_74.rtc = 0x20000;
      local_74.lcd = 0x20000;
      local_74.lptim1 = 0x40000;
    }
    boot_rcc_config_peripheral_clocks(&local_74);
  }
  else {
    boot_lcd_set_symbol(7);
  }
  return;
}


/* @08003c0c boot_read_connection_flag OK */

int __stdcall_softfp boot_read_connection_flag(void)

{
  return (uint)(*DAT_08003f20 << 1 < 0);
}


/* @08003c3c boot_usb_start_session_if_connected OK */

void __stdcall_softfp boot_usb_start_session_if_connected(void)

{
  int iVar1;
  int iVar2;
  L434_CrsConfig local_78;
  L434_Clock local_60;
  L434_Osc local_4c;
  
  boot_mem_fill_aligned(&local_4c,0x38,0);
  boot_mem_fill_aligned(&local_60,0x14,0);
  boot_mem_fill_aligned(&local_78,0x18,0);
  iVar1 = DAT_08003f24;
  if ((*(int *)(DAT_08003f24 + 4) == 0) && (iVar2 = boot_read_connection_flag(), iVar2 == 1)) {
    disableIRQinterrupts();
    boot_usb_drive_ph1_low();
    *DAT_08003d00 = *DAT_08003d00 | 0x10000000;
    *DAT_08003f28 = (uint)DAT_08003f28 >> 0x13 | DAT_08003f2c & *DAT_08003f28;
    local_4c.mask = 0x22;
    local_4c.hsi = 1;
    local_4c.hsi_trim = 0x10;
    local_4c.hsi48 = 1;
    local_4c.pll_state = 2;
    local_4c.pll_source = 0;
    local_4c.pll_mul = 0x40000;
    local_4c.pll_div = 0x400000;
    boot_rcc_config_oscillators(&local_4c);
    local_60.mask = 1;
    local_60.sysclk_source = 3;
    local_60.ahb_div = 0;
    local_60.apb1_div = 0;
    local_60.apb2_div = 0;
    boot_rcc_config_clocks(&local_60,1);
    *DAT_08003d00 = *DAT_08003d00 | 0x8000000;
    local_78.prescaler = 0;
    local_78.source = 0x20000000;
    local_78.polarity = 0;
    local_78.reload = DAT_08003f30;
    local_78.error_limit = 0x22;
    local_78.calibration = 0x20;
    boot_crs_config_sync(&local_78);
    enableIRQinterrupts();
    disableIRQinterrupts();
    boot_usb_start_device_stack();
    *(undefined4 *)(iVar1 + 4) = 1;
    enableIRQinterrupts();
  }
  return;
}


/* @08003d08 boot_usb_shutdown_active_session OK */

void __stdcall_softfp boot_usb_shutdown_active_session(void)

{
  int iVar1;
  uint *puVar2;
  L434_Clock local_60;
  L434_Osc local_4c;
  
  boot_mem_fill_aligned(&local_4c,0x38,0);
  boot_mem_fill_aligned(&local_60,0x14,0);
  iVar1 = DAT_08003f24;
  if (*(int *)(DAT_08003f24 + 4) == 1) {
    boot_usb_mark_disconnected();
    boot_usb_deinit_and_reset();
    local_60.mask = 1;
    local_60.sysclk_source = 0;
    local_60.ahb_div = 0;
    local_60.apb1_div = 0;
    local_60.apb2_div = 0;
    boot_rcc_config_clocks(&local_60,0);
    puVar2 = DAT_08003f34;
    *DAT_08003f34 = *DAT_08003f34 | 0x10000000;
    *DAT_08003f28 = *DAT_08003f28 | 0x1800;
    boot_usb_drive_ph1_high();
    local_4c.mask = 0x22;
    local_4c.hsi = 0;
    local_4c.hsi48 = 0;
    local_4c.pll_state = 1;
    boot_rcc_config_oscillators(&local_4c);
    *puVar2 = DAT_08003f38 & *puVar2;
    *(undefined4 *)(iVar1 + 4) = 0;
  }
  return;
}


/* @08003d88 boot_handle_connection_change OK */

void __stdcall_softfp boot_handle_connection_change(void)

{
  byte *pbVar1;
  int iVar2;
  
  pbVar1 = DAT_08003f24;
  if ((*(int *)(DAT_08003f24 + 8) == 0) && (iVar2 = boot_read_connection_flag(), iVar2 == 1)) {
    *pbVar1 = pbVar1[1] & 0x10 | *pbVar1;
    return;
  }
  pbVar1[8] = 0;
  pbVar1[9] = 0;
  pbVar1[10] = 0;
  pbVar1[0xb] = 0;
  *pbVar1 = pbVar1[1] & 0x20 | *pbVar1;
  boot_usb_shutdown_active_session();
  return;
}


/* @08003dbe boot_usb_shutdown_if_disconnected OK */

void __stdcall_softfp boot_usb_shutdown_if_disconnected(void)

{
  int iVar1;
  
  disableIRQinterrupts();
  if (((*DAT_08003f24 & 0x20) != 0) || (iVar1 = boot_read_connection_flag(), iVar1 == 0)) {
    boot_usb_shutdown_active_session();
  }
  enableIRQinterrupts();
  return;
}


/* @08003df4 boot_event_configure_mask OK */

void __stdcall_softfp boot_event_configure_mask(uint mask)

{
  byte *pbVar1;
  uint *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  
  puVar2 = DAT_08003f3c;
  pbVar1 = DAT_08003f24;
  disableIRQinterrupts();
  uVar6 = DAT_08003f24[1] ^ mask;
  if ((uVar6 & 3) != 0) {
    if ((mask & 3) == 0) {
      *DAT_08003f3c = *DAT_08003f3c & 0xfffffffe;
      puVar2[5] = 1;
      puVar3 = DAT_08003f40;
      *DAT_08003f40 = 2;
      puVar3[3] = 0;
    }
    if ((pbVar1[1] & 3) == 0) {
      puVar2[5] = 1;
      puVar2[3] = puVar2[3] & 0xfffffffe;
      puVar2[2] = puVar2[2] | 1;
      *puVar2 = *puVar2 | 1;
    }
  }
  if ((uVar6 & 0x30) != 0) {
    if ((mask & 0x30) == 0) {
      *puVar2 = DAT_08003f44 & *puVar2;
      puVar2[5] = 0x200000;
    }
    else {
      puVar2[5] = 0x200000;
      *puVar2 = *puVar2 | 0x200000;
    }
  }
  puVar5 = DAT_08003f4c;
  uVar4 = DAT_08003f48;
  if (((uVar6 & 8) != 0) && ((mask & 8) != 0)) {
    *DAT_08003f4c = *DAT_08003f4c & DAT_08003f48;
    puVar5[1] = uVar4 & puVar5[1];
    puVar2[5] = 0x20000;
  }
  *pbVar1 = *pbVar1 & (byte)mask;
  pbVar1[1] = (byte)mask;
  enableIRQinterrupts();
  return;
}


/* @08003e98 boot_event_test_and_clear OK */

int __stdcall_softfp boot_event_test_and_clear(uint mask)

{
  bool bVar1;
  
  disableIRQinterrupts();
  bVar1 = (*DAT_08003f24 & mask) != 0;
  if (bVar1) {
    *DAT_08003f24 = *DAT_08003f24 & ~(byte)mask;
  }
  enableIRQinterrupts();
  return (uint)bVar1;
}


/* @08003eb2 boot_irq_guard_enter OK */

void __stdcall_softfp boot_irq_guard_enter(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08003f50;
  disableIRQinterrupts();
  if (DAT_08003f50[1] == 0) {
    *DAT_08003f50 = *DAT_08003f54;
    *DAT_08003f5c = DAT_08003f58;
  }
  puVar1[1] = puVar1[1] + 1;
  enableIRQinterrupts();
  return;
}


/* @08003ed2 boot_irq_guard_leave OK */

void __stdcall_softfp boot_irq_guard_leave(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08003f50;
  disableIRQinterrupts();
  DAT_08003f50[1] = DAT_08003f50[1] + -1;
  if (puVar1[1] == 0) {
    *DAT_08003f54 = *puVar1;
  }
  enableIRQinterrupts();
  if ((int)puVar1[1] < 0) {
    puVar1[1] = 0;
    boot_lcd_set_symbol(7);
  }
  return;
}


/* @08003efe boot_fatal_loop OK */

void __stdcall_softfp boot_fatal_loop(void)

{
  undefined4 *puVar1;
  
  boot_lcd_request_update();
  puVar1 = DAT_08003f3c;
  disableIRQinterrupts();
  *DAT_08003f3c = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[5] = DAT_08003f60;
  do {
    boot_enter_deep_sleep(1,1);
  } while( true );
}


/* @08003f64 boot_power_enable_voltage_detector OK */

void __stdcall_softfp boot_power_enable_voltage_detector(void)

{
  *DAT_08003fa4 = *DAT_08003fa4 | 0x10;
  return;
}


/* @08003f70 boot_enter_deep_sleep OK */

void __stdcall_softfp boot_enter_deep_sleep(uint mode,int use_wfi)

{
  uint *puVar1;
  
  *DAT_08003fa4 = mode | *DAT_08003fa4 & 0xfffffffc;
  puVar1 = DAT_08003fa8;
  *DAT_08003fa8 = *DAT_08003fa8 | 4;
  if (use_wfi == 1) {
    WaitForInterrupt();
  }
  else {
    WaitForEvent();
    WaitForEvent();
  }
  *puVar1 = *puVar1 & 0xfffffffb;
  return;
}


/* @08003fac boot_lcd_init OK */

void __stdcall_softfp boot_lcd_init(void)

{
  bool bVar1;
  uint *puVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  
  *DAT_08004064 = (uint)DAT_08004064 >> 0x15 | *DAT_08004064;
  puVar2 = DAT_08004068;
  *DAT_08004068 = *DAT_08004068 & 0xfffffffe;
  bVar1 = false;
  for (bVar3 = 0; bVar3 < 0x10; bVar3 = bVar3 + 1) {
    *(undefined4 *)(DAT_0800406c + (uint)bVar3 * 4) = 0;
  }
  puVar2[2] = puVar2[2] | 4;
  puVar2[1] = DAT_08004070;
  *puVar2 = 0x4c;
  *puVar2 = *puVar2 | 1;
  uVar4 = boot_get_ticks();
  while (((puVar2[2] & 0x31) != 0x31 && (!bVar1))) {
    uVar5 = boot_get_ticks();
    if (DAT_08004074 <= uVar5 - uVar4) {
      bVar1 = true;
    }
  }
  return;
}


/* @0800401a boot_lcd_blank OK */

void __stdcall_softfp boot_lcd_blank(void)

{
  undefined4 *puVar1;
  
  boot_lcd_wait_update_idle();
  puVar1 = DAT_0800406c;
  *DAT_0800406c = 0;
  puVar1[2] = 0;
  puVar1[4] = 0;
  puVar1[6] = 0;
  *DAT_08004078 = 1;
  return;
}


/* @08004034 boot_lcd_clear_digits OK */

void __stdcall_softfp boot_lcd_clear_digits(void)

{
  uint *puVar1;
  uint uVar2;
  
  boot_lcd_wait_update_idle();
  uVar2 = DAT_0800407c;
  puVar1 = DAT_0800406c;
  *DAT_0800406c = *DAT_0800406c & DAT_0800407c;
  puVar1[2] = puVar1[2] & uVar2;
  puVar1[4] = uVar2 & puVar1[4];
  puVar1[6] = DAT_08004080 & puVar1[6];
  *DAT_08004078 = 1;
  return;
}


/* @08004084 boot_lcd_draw_character OK */

void __stdcall_softfp boot_lcd_draw_character(uchar ascii,uint position)

{
  uint *puVar1;
  undefined3 in_register_00000021;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0;
  boot_lcd_wait_update_idle();
  puVar1 = DAT_08004488;
  if (position == 0) {
    uVar2 = 0x2000;
    uVar3 = 0x4000;
  }
  else if (position == 2) {
    uVar2 = 0x40;
    uVar3 = 0x400;
  }
  else if (position < 2) {
    uVar2 = 0x800;
    uVar3 = 0x1000;
  }
  else if (position == 3) {
    uVar2 = 2;
    uVar3 = 0x20;
  }
  switch(CONCAT31(in_register_00000021,ascii)) {
  case 0x2d:
    DAT_08004488[2] = uVar3 | DAT_08004488[2];
    break;
  case 0x30:
    *DAT_08004488 = *DAT_08004488 | uVar3 | uVar2;
    puVar1[2] = puVar1[2] | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x31:
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x32:
    *DAT_08004488 = uVar3 | uVar2 | *DAT_08004488;
    puVar1[2] = uVar3 | puVar1[2];
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x33:
    *DAT_08004488 = uVar3 | uVar2 | *DAT_08004488;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x34:
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[2] = uVar2 | uVar3 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x35:
    *DAT_08004488 = *DAT_08004488 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x36:
    *DAT_08004488 = *DAT_08004488 | uVar2;
    puVar1[2] = puVar1[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x37:
    *DAT_08004488 = uVar2 | uVar3 | *DAT_08004488;
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x38:
    uVar3 = uVar3 | uVar2;
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x39:
    *DAT_08004488 = *DAT_08004488 | uVar3 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x41:
  case 0x61:
    uVar3 = uVar3 | uVar2;
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x42:
  case 0x62:
    DAT_08004488[2] = DAT_08004488[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x43:
  case 99:
    *DAT_08004488 = *DAT_08004488 | uVar2;
    puVar1[2] = puVar1[2] | uVar2;
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x44:
  case 100:
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x45:
  case 0x65:
    *DAT_08004488 = *DAT_08004488 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x46:
  case 0x66:
    *DAT_08004488 = *DAT_08004488 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x47:
  case 0x67:
    *DAT_08004488 = *DAT_08004488 | uVar2;
    puVar1[2] = puVar1[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x48:
  case 0x68:
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[2] = puVar1[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    break;
  case 0x49:
  case 0x69:
    DAT_08004488[2] = DAT_08004488[2] | uVar2;
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x4a:
  case 0x6a:
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x4c:
  case 0x6c:
    DAT_08004488[2] = DAT_08004488[2] | uVar2;
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x4e:
  case 0x6e:
    DAT_08004488[2] = DAT_08004488[2] | uVar3;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    break;
  case 0x4f:
  case 0x6f:
    DAT_08004488[2] = DAT_08004488[2] | uVar3;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x50:
  case 0x70:
    *DAT_08004488 = *DAT_08004488 | uVar3 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x51:
  case 0x71:
    *DAT_08004488 = *DAT_08004488 | uVar2 | uVar3;
    puVar1[2] = uVar2 | uVar3 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x52:
  case 0x72:
    DAT_08004488[2] = uVar3 | DAT_08004488[2];
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x53:
  case 0x73:
    *DAT_08004488 = *DAT_08004488 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x54:
  case 0x74:
    DAT_08004488[2] = uVar3 | uVar2 | DAT_08004488[2];
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x55:
  case 0x75:
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[2] = puVar1[2] | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x59:
  case 0x79:
    *DAT_08004488 = *DAT_08004488 | uVar3;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x5f:
    DAT_08004488[6] = uVar2 | DAT_08004488[6];
  }
  *DAT_0800458c = 1;
  return;
}


/* @0800448c boot_lcd_show_text4 OK */

void __stdcall_softfp boot_lcd_show_text4(char *text4)

{
  uint uVar1;
  
  uVar1 = 0;
  boot_lcd_clear_digits();
  do {
    boot_lcd_draw_character(text4[uVar1],3 - uVar1 & 0xff);
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      return;
    }
  } while (text4[uVar1] != '\0');
  return;
}


/* @080044b4 boot_lcd_set_symbol OK */

void __stdcall_softfp boot_lcd_set_symbol(uint symbol)

{
  uint *puVar1;
  
  boot_lcd_wait_update_idle();
  puVar1 = DAT_08004688;
  switch(symbol) {
  case 0:
    DAT_08004688[4] = (uint)DAT_08004688 >> 0xf | DAT_08004688[4];
    break;
  case 1:
    DAT_08004688[6] = (uint)DAT_08004688 >> 0xf | DAT_08004688[6];
    break;
  case 2:
    DAT_08004688[6] = (uint)DAT_08004688 >> 0x10 | DAT_08004688[6];
    break;
  case 3:
    *DAT_08004688 = *DAT_08004688 | 1;
    break;
  case 4:
    *DAT_08004688 = (uint)DAT_08004688 >> 0xf | *DAT_08004688;
    break;
  case 5:
    DAT_08004688[2] = (uint)DAT_08004688 >> 0xf | DAT_08004688[2];
    break;
  case 6:
    DAT_08004688[2] = DAT_08004688[2] & 0xfffffffe;
    puVar1[4] = puVar1[4] | 1;
    puVar1[6] = puVar1[6] | 1;
    break;
  case 7:
    DAT_08004688[2] = DAT_08004688[2] | 1;
    puVar1[4] = puVar1[4] & 0xfffffffe;
    puVar1[6] = puVar1[6] | 1;
    break;
  case 8:
    DAT_08004688[6] = (uint)DAT_08004688 >> 0x14 | DAT_08004688[6];
    break;
  case 9:
    DAT_08004688[6] = (uint)DAT_08004688 >> 0x12 | DAT_08004688[6];
  }
  *DAT_0800458c = 1;
  return;
}


/* @0800456c boot_lcd_request_update OK */

void __stdcall_softfp boot_lcd_request_update(void)

{
  int *piVar1;
  
  piVar1 = DAT_0800458c;
  if ((*DAT_0800468c << 0x1f < 0) && (*DAT_0800458c == 1)) {
    DAT_0800468c[2] = DAT_0800468c[2] | 4;
    *piVar1 = 0;
  }
  return;
}


/* @08004590 boot_lcd_show_fault_pc_bits OK */

void __stdcall_softfp boot_lcd_show_fault_pc_bits(uint stacked_pc)

{
  uint *puVar1;
  uint uVar2;
  uint dividend;
  uint uVar3;
  ulonglong uVar4;
  uint local_18;
  
  puVar1 = DAT_08004690;
  dividend = 0;
  for (uVar2 = 0; ((int)(*DAT_08004690 << 0x1d) < 0 && (uVar2 < DAT_08004694)); uVar2 = uVar2 + 1) {
  }
  DAT_08004690[3] = DAT_08004698 & DAT_08004690[3];
  puVar1[5] = puVar1[5] & 1;
  puVar1[7] = puVar1[7] & 1;
  puVar1[9] = puVar1[9] & 1;
  puVar1[9] = (uint)puVar1 >> 0x10 | puVar1[9];
  local_18 = stacked_pc;
  for (; dividend < 0x1c; dividend = dividend + 1) {
    if (dividend < 0x15) {
      if (dividend < 0xe) {
        if (dividend < 7) {
          uVar3 = (uint)puVar1 >> 0x11;
          uVar2 = (uint)puVar1 >> 0x10;
        }
        else {
          uVar3 = (uint)puVar1 >> 0x13;
          uVar2 = (uint)puVar1 >> 0x12;
        }
      }
      else {
        uVar3 = 0x40;
        uVar2 = (uint)puVar1 >> 0x14;
      }
    }
    else {
      uVar3 = 2;
      uVar2 = 0x20;
    }
    if ((int)(local_18 << 0x1f) < 0) {
      uVar4 = boot_unsigned_divmod(dividend,7);
      switch((int)(uVar4 >> 0x20)) {
      case 0:
        puVar1[5] = uVar2 | puVar1[5];
        break;
      case 1:
        puVar1[7] = uVar2 | puVar1[7];
        break;
      case 2:
        puVar1[9] = uVar3 | puVar1[9];
        break;
      case 3:
        puVar1[7] = uVar3 | puVar1[7];
        break;
      case 4:
        puVar1[5] = uVar3 | puVar1[5];
        break;
      case 5:
        puVar1[3] = uVar3 | puVar1[3];
        break;
      case 6:
        puVar1[3] = uVar2 | puVar1[3];
      }
    }
    local_18 = local_18 >> 1;
  }
  *puVar1 = *puVar1 | 4;
  return;
}


/* @0800466a boot_lcd_wait_update_idle OK */

void __stdcall_softfp boot_lcd_wait_update_idle(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = boot_get_ticks();
  do {
    if (-1 < *DAT_08004690 << 0x1d) {
      return;
    }
    uVar2 = boot_get_ticks();
  } while (uVar2 - uVar1 < DAT_0800469c);
  return;
}


/* @080046a0 boot_mem_fill_bytes OK */

void __stdcall_softfp boot_mem_fill_bytes(void *dst,uint count,int value)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar1 = value << 0x18 | (value & 0xffU) << 0x10;
  uVar2 = uVar1 | uVar1 >> 0x10;
  while( true ) {
    if (count == 0) {
      return;
    }
    if (((uint)dst & 3) == 0) break;
    *(char *)dst = (char)value;
    dst = (void *)((int)dst + 1);
    count = count - 1;
  }
  while (0xf < count) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    *(uint *)((int)dst + 8) = uVar2;
    *(uint *)((int)dst + 0xc) = uVar2;
    dst = (void *)((int)dst + 0x10);
    count = count - 0x10;
  }
  if ((count - 0x10 & 8) != 0) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    dst = (void *)((int)dst + 8);
  }
  if ((int)(count << 0x1d) < 0) {
    *(uint *)dst = uVar2;
    dst = (void *)((int)dst + 4);
  }
  bVar3 = (int)(count * -0x80000000) < 0;
  if ((count << 0x1d & 0x40000000) != 0) {
    *(short *)dst = (short)(uVar1 >> 0x10);
    dst = (void *)((int)dst + 2);
    bVar3 = count * -0x80000000 != 0;
  }
  if (bVar3) {
    *(char *)dst = (char)value;
  }
  return;
}


/* @080046c0 boot_mem_fill_aligned OK */

void __stdcall_softfp boot_mem_fill_aligned(void *dst,uint count,int value)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar1 = value << 0x18 | (value & 0xffU) << 0x10;
  uVar2 = uVar1 | uVar1 >> 0x10;
  while (0xf < count) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    *(uint *)((int)dst + 8) = uVar2;
    *(uint *)((int)dst + 0xc) = uVar2;
    dst = (void *)((int)dst + 0x10);
    count = count - 0x10;
  }
  if ((count - 0x10 & 8) != 0) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    dst = (void *)((int)dst + 8);
  }
  if ((int)(count << 0x1d) < 0) {
    *(uint *)dst = uVar2;
    dst = (void *)((int)dst + 4);
  }
  bVar3 = (int)(count * -0x80000000) < 0;
  if ((count << 0x1d & 0x40000000) != 0) {
    *(short *)dst = (short)(uVar1 >> 0x10);
    dst = (void *)((int)dst + 2);
    bVar3 = count * -0x80000000 != 0;
  }
  if (bVar3) {
    *(char *)dst = (char)value;
  }
  return;
}


/* @080046fa boot_EXTI4_15_trap WARN */

void __stdcall_softfp boot_EXTI4_15_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080046fc boot_rcc_config_peripheral_clocks OK */

int __stdcall_softfp boot_rcc_config_peripheral_clocks(L434_PeriphClock *cfg)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  
  puVar1 = DAT_080048a4;
  if ((cfg->mask & 0x820) != 0) {
    bVar6 = (DAT_080048a4[0xe] & 0x10000000) == 0;
    if (bVar6) {
      DAT_080048a4[0xe] = DAT_080048a4[0xe] | 0x10000000;
    }
    puVar2 = DAT_080048a8;
    uVar5 = (uint)puVar1 >> 0x16;
    if ((*DAT_080048a8 & uVar5) == 0) {
      *DAT_080048a8 = *DAT_080048a8 | uVar5;
      uVar3 = boot_get_ticks();
      while ((*puVar2 & uVar5) == 0) {
        uVar4 = boot_get_ticks();
        if (100 < uVar4 - uVar3) {
          return 3;
        }
      }
    }
    uVar3 = cfg->rtc;
    if (((((*puVar1 & 0x300000) != (uVar3 & 0x300000)) ||
         ((*puVar1 & 0x300000) != (cfg->lcd & 0x300000))) && ((uVar3 & 0x30000) == 0x30000)) &&
       ((int)(*puVar1 << 0xe) < 0)) {
      return 1;
    }
    uVar4 = puVar1[0x14] & 0x30000;
    if ((uVar4 != 0) &&
       (((uVar4 != (uVar3 & 0x30000) && ((int)((uint)(byte)cfg->mask << 0x1a) < 0)) ||
        ((uVar4 != (cfg->lcd & 0x30000) && ((int)(cfg->mask << 0x14) < 0)))))) {
      uVar3 = DAT_080048ac & puVar1[0x14];
      puVar1[0x14] = uVar5 << 0xb | puVar1[0x14];
      puVar1[0x14] = DAT_080048b0 & puVar1[0x14];
      puVar1[0x14] = uVar3;
      if ((uVar5 & uVar3) != 0) {
        uVar5 = boot_get_ticks();
        while (-1 < (int)(puVar1[0x14] << 0x16)) {
          uVar3 = boot_get_ticks();
          if (DAT_080048b4 <= uVar3 - uVar5) {
            return 3;
          }
        }
      }
    }
    if ((cfg->rtc & 0x30000) == 0x30000) {
      *puVar1 = cfg->rtc & 0x300000 | DAT_080048b8 & *puVar1;
    }
    puVar1[0x14] = cfg->rtc & 0x30000 | puVar1[0x14];
    if (bVar6) {
      puVar1[0xe] = DAT_080048bc & puVar1[0xe];
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1f) < 0) {
    puVar1[0x13] = cfg->usart1 | puVar1[0x13] & 0xfffffffc;
  }
  if ((int)((uint)(byte)cfg->mask << 0x1e) < 0) {
    puVar1[0x13] = cfg->usart2 | puVar1[0x13] & 0xfffffff3;
  }
  if ((int)((uint)(byte)cfg->mask << 0x1d) < 0) {
    puVar1[0x13] = cfg->lpuart1 | DAT_080048c0 & puVar1[0x13];
  }
  if ((int)((uint)(byte)cfg->mask << 0x1c) < 0) {
    puVar1[0x13] = cfg->i2c1 | DAT_080048c4 & puVar1[0x13];
  }
  if ((int)(cfg->mask << 0x17) < 0) {
    puVar1[0x13] = cfg->i2c3 | DAT_080048ac & puVar1[0x13];
  }
  if ((int)((uint)(byte)cfg->mask << 0x19) < 0) {
    puVar1[0x13] = cfg->usb | DAT_080048c8 & puVar1[0x13];
  }
  if ((int)((uint)(byte)cfg->mask << 0x18) < 0) {
    puVar1[0x13] = cfg->lptim1 | DAT_080048e4 & puVar1[0x13];
  }
  return 0;
}


/* @080048cc boot_rcc_disable_lse_css_and_irq OK */

void __stdcall_softfp boot_rcc_disable_lse_css_and_irq(void)

{
  uint *puVar1;
  
  puVar1 = DAT_0800492c;
  DAT_0800492c[0x10] = DAT_08004930 & DAT_0800492c[0x10];
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @080048e8 boot_crs_config_sync OK */

void __stdcall_softfp boot_crs_config_sync(L434_CrsConfig *cfg)

{
  uint *puVar1;
  
  puVar1 = DAT_08004934;
  *DAT_08004934 = *DAT_08004934 | 0x8000000;
  *puVar1 = DAT_08004938 & *puVar1;
  puVar1 = DAT_0800493c;
  DAT_0800493c[1] =
       cfg->error_limit << 0x10 | cfg->reload | cfg->polarity | cfg->source | cfg->prescaler;
  *puVar1 = cfg->calibration << 8 | DAT_08004940 & *puVar1;
  *puVar1 = *puVar1 | 0x60;
  return;
}


/* @08004944 boot_gpio_setup OK */

void __stdcall_softfp boot_gpio_setup(void)

{
  uint *puVar1;
  L434_GpioConfig local_30;
  uint local_1c;
  
  boot_mem_fill_aligned(&local_30,0x14,0);
  puVar1 = DAT_08004b6c;
  *DAT_08004b6c = *DAT_08004b6c | 1;
  *puVar1 = *puVar1 | 2;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 | 0x80;
  local_1c = *puVar1 & 0x80;
  local_30.pins = DAT_08004b70;
  local_30.mode = 3;
  local_30.pull = 0;
  boot_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  local_30.pins = 0xac;
  local_30.mode = 3;
  local_30.pull = 0;
  boot_gpio_init(DAT_08004b74,&local_30);
  local_30.pins = 0xe000;
  local_30.mode = 3;
  local_30.pull = 0;
  boot_gpio_init(DAT_08004b78,&local_30);
  local_30.pins = 1;
  local_30.mode = 0;
  local_30.pull = 0;
  boot_gpio_init(DAT_08004b7c,&local_30);
  local_30.pins = 0x20;
  local_30.mode = 3;
  local_30.pull = 0;
  boot_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  local_30.pins = 0x10;
  local_30.mode = 3;
  local_30.pull = 0;
  boot_gpio_init(DAT_08004b74,&local_30);
  boot_gpio_write_mask((L434_GpioPort *)0x50000000,8,1);
  local_30.pins = 8;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  boot_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  boot_gpio_write_mask(DAT_08004b7c,2,1);
  local_30.pins = 2;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  boot_gpio_init(DAT_08004b7c,&local_30);
  boot_gpio_write_mask((L434_GpioPort *)0x50000000,0x10,0);
  local_30.pins = 0x10;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  boot_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  boot_gpio_write_mask((L434_GpioPort *)0x50000000,0x40,0);
  local_30.pins = 0x40;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  boot_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  boot_gpio_write_mask((L434_GpioPort *)0x50000000,0x80,0);
  local_30.pins = 0x80;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  boot_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  boot_gpio_write_mask(DAT_08004b74,0x40,0);
  local_30.pins = 0x40;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  boot_gpio_init(DAT_08004b74,&local_30);
  boot_gpio_write_mask(DAT_08004b74,(uint)puVar1 >> 0x16,0);
  local_30.pins = (uint)puVar1 >> 0x16;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  boot_gpio_init(DAT_08004b74,&local_30);
  local_30.pins = DAT_08004b80;
  local_30.mode = 2;
  local_30.pull = 0;
  local_30.speed = 0;
  local_30.alternate = 1;
  boot_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  local_30.pins = DAT_08004b84;
  local_30.mode = 2;
  local_30.pull = 0;
  local_30.speed = 0;
  local_30.alternate = 1;
  boot_gpio_init(DAT_08004b74,&local_30);
  *puVar1 = *puVar1 & 0xfffffffe;
  *puVar1 = *puVar1 & 0xfffffffd;
  *puVar1 = *puVar1 & 0xfffffffb;
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @08004b1c boot_usb_drive_ph1_low OK */

void __stdcall_softfp boot_usb_drive_ph1_low(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08004b6c;
  *DAT_08004b6c = *DAT_08004b6c | 0x80;
  boot_gpio_write_mask(DAT_08004b7c,2,0);
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @08004b44 boot_usb_drive_ph1_high OK */

void __stdcall_softfp boot_usb_drive_ph1_high(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08004b6c;
  *DAT_08004b6c = *DAT_08004b6c | 0x80;
  boot_gpio_write_mask(DAT_08004b7c,2,1);
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @08004b88 boot_usb_start_device_stack OK */

void __stdcall_softfp boot_usb_start_device_stack(void)

{
  L434_USB_DevicePrefix *dev;
  
  dev = DAT_08004bd8;
  boot_usb_device_init(DAT_08004bd8,DAT_08004bdc,0);
  boot_usb_register_class(dev,DAT_08004be0);
  boot_usb_register_storage(dev,DAT_08004be4);
  boot_usb_device_start(dev);
  return;
}


/* @08004bae boot_usb_deinit_and_reset OK */

void __stdcall_softfp boot_usb_deinit_and_reset(void)

{
  uint *puVar1;
  
  if (DAT_08004bd8->class_ops == (byte *)0x0) {
    return;
  }
  boot_usb_device_deinit(DAT_08004bd8);
  puVar1 = DAT_08004be8;
  *DAT_08004be8 = *DAT_08004be8 | 0x800000;
  *puVar1 = DAT_08004bec & *puVar1;
  return;
}


/* @08004bf0 boot_usb_init_media OK */

void __stdcall_softfp boot_usb_init_media(void)

{
  longlong *plVar1;
  longlong lVar2;
  
  plVar1 = DAT_08004ee4;
  *(undefined4 *)((int)DAT_08004ee4 + 0x1c) = 0;
  lVar2 = boot_time_invalid_sentinel((longlong *)0x0);
  *plVar1 = lVar2;
  *(undefined4 *)(plVar1 + 3) = 0;
  *(undefined4 *)((int)plVar1 + 0x14) = 0;
  *(undefined4 *)(plVar1 + 1) = 0x200;
  *(undefined4 *)((int)plVar1 + 0xc) = 0x100;
  *(undefined4 *)(plVar1 + 2) = 0x14;
  boot_usb_reset_transfer_context();
  *(undefined4 *)(plVar1 + 4) = 1;
  return;
}


/* @08004c1e boot_usb_mark_disconnected OK */

void __stdcall_softfp boot_usb_mark_disconnected(void)

{
  *(undefined4 *)(DAT_08004ee4 + 0x1c) = 1;
  return;
}


/* @08004c26 boot_usb_read_blocks OK */

void __stdcall_softfp boot_usb_read_blocks(byte *data,uint block,ushort count)

{
  undefined2 in_register_0000002a;
  uint uVar1;
  
  for (uVar1 = 0; (int)uVar1 < CONCAT22(in_register_0000002a,count); uVar1 = uVar1 + 1 & 0xffff) {
    boot_usb_read_fat_sector(data + uVar1 * 0x200,block + uVar1);
  }
  return;
}


/* @08004c48 boot_usb_write_blocks OK */

void __stdcall_softfp boot_usb_write_blocks(byte *data,uint block,ushort count)

{
  undefined2 in_register_0000002a;
  uint uVar1;
  
  if ((*(int *)(DAT_08004ee4 + 0x18) != 1) && (*(int *)(DAT_08004ee4 + 0x14) == 0)) {
    for (uVar1 = 0; (int)uVar1 < CONCAT22(in_register_0000002a,count); uVar1 = uVar1 + 1 & 0xffff) {
      boot_usb_dispatch_data_sector(data + uVar1 * 0x200,block + uVar1);
    }
  }
  return;
}


/* @08004c7c boot_usb_read_fat_sector OK */

void __stdcall_softfp boot_usb_read_fat_sector(byte *dst,uint sector)

{
  boot_mem_fill_bytes(dst,0x200,0);
  if (sector == 0) {
    boot_format_to_string(DAT_08004f58,s_Ready_08004f74);
    boot_fat_build_mbr(dst);
    return;
  }
  if (sector != 2) {
    if (sector < 2) {
      boot_fat_build_boot_sector(dst);
      return;
    }
    if (sector == 4) {
      boot_fat_build_root_directory(dst);
      return;
    }
    if (3 < sector) {
      if ((0x23 < sector) && (*(int *)(DAT_08004ee4 + 0x20) == 1)) {
        if (sector - 0x24 < 0xc) {
          boot_fat_render_device_info(sector,(char *)dst);
        }
        if (sector - 0x30 < 0xc1) {
          boot_fat_read_response_sector(sector,dst);
        }
      }
      return;
    }
  }
  boot_fat_copy_allocation_table(dst);
  return;
}


/* @08004cf6 boot_usb_dispatch_data_sector OK */

void __stdcall_softfp boot_usb_dispatch_data_sector(byte *src,uint sector)

{
  if (0xc0 < sector - 0x30) {
    return;
  }
  boot_process_usb_stream(src,0x200);
  return;
}


/* @08004d0a boot_fat_build_mbr OK */

void __stdcall_softfp boot_fat_build_mbr(byte *sector)

{
  sector[0x1c0] = 1;
  sector[0x1c2] = 1;
  sector[0x1c4] = 4;
  sector[0x1c5] = 4;
  sector[0x1c6] = 1;
  sector[0x1ca] = 0;
  sector[0x1cb] = 1;
  sector[0x1fe] = 0x55;
  sector[0x1ff] = 0xaa;
  return;
}


/* @08004d34 boot_fat_build_boot_sector OK */

void __stdcall_softfp boot_fat_build_boot_sector(byte *sector)

{
  int iVar1;
  
  iVar1 = *DAT_08004f5c + DAT_08004f5c[5];
  boot_mem_copy_bytes(sector,DAT_08004f60,0x3e);
  sector[0x13] = 0;
  sector[0x14] = 1;
  sector[0x27] = (byte)iVar1;
  sector[0x28] = (byte)((uint)iVar1 >> 8);
  sector[0x29] = (byte)((uint)iVar1 >> 0x10);
  sector[0x2a] = (byte)((uint)iVar1 >> 0x18);
  sector[0x1fe] = 0x55;
  sector[0x1ff] = 0xaa;
  return;
}


/* @08004d7c boot_fat_render_device_info OK */

void __stdcall_softfp boot_fat_render_device_info(uint sector,char *dst)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  if (sector != 0x24) {
    return;
  }
  iVar1 = boot_format_to_string(dst,s_Bootloader_s_08004f7c,BYTE_ARRAY_08004f64);
  iVar2 = boot_format_to_string
                    (dst + iVar1,s_UID___08X_08X_08X_s_08004f8c,DAT_08004f5c[5],DAT_08004f5c[1],
                     *DAT_08004f5c,BYTE_ARRAY_08004f64);
  uVar3 = boot_chip_revision_id();
  iVar4 = boot_format_to_string
                    (dst + iVar1 + iVar2,s_REVID___04X_s_08004fa0,uVar3,BYTE_ARRAY_08004f64);
  iVar4 = iVar1 + iVar2 + iVar4;
  iVar1 = boot_format_to_string
                    (dst + iVar4,s_Firmware___s_compiled__s__s_s_08004fb0,s_V0_20_08004fd0,
                     s_Jan_6_2022_08004fd8,s_16_23_53_08004fe4,BYTE_ARRAY_08004f64);
  iVar4 = iVar4 + iVar1;
  iVar1 = boot_format_to_string
                    (dst + iVar4,s_Compiler___d_s_08004ff0,DAT_08004f68,BYTE_ARRAY_08004f64);
  boot_format_to_string
            (dst + iVar4 + iVar1,s__s>__s_s_08005000,BYTE_ARRAY_08004f64,DAT_08004f58,
             BYTE_ARRAY_08004f64);
  return;
}


/* @08004dfa boot_fat_read_response_sector OK */

void __stdcall_softfp boot_fat_read_response_sector(uint sector,byte *dst)

{
  byte bVar1;
  uint uVar2;
  byte *data;
  uint uVar3;
  uint index;
  
  for (uVar3 = 0; uVar3 < 0x200; uVar3 = uVar3 + 1) {
    index = (sector - 0x30) * 0x200 + uVar3;
    uVar2 = boot_usb_response_size();
    if (index < uVar2) {
      data = boot_usb_response_data();
      bVar1 = boot_read_byte_at_index(data,index);
      dst[uVar3] = bVar1;
    }
  }
  return;
}


/* @08004e28 boot_fat_copy_allocation_table OK */

void __stdcall_softfp boot_fat_copy_allocation_table(byte *dst)

{
  if (*(int *)(DAT_08004ee4 + 0x20) != 1) {
    return;
  }
  boot_mem_copy_bytes(dst,DAT_08004f6c,0x137);
  return;
}


/* @08004e40 boot_fat_build_root_directory OK */

void __stdcall_softfp boot_fat_build_root_directory(byte *dst)

{
  int iVar1;
  
  boot_mem_copy_bytes(dst,&L434_FatEntry_0800500c,0x20);
  iVar1 = DAT_08004ee4;
  if (*(int *)(DAT_08004ee4 + 0x20) == 1) {
    dst[6] = 0x5f;
    dst[7] = 0x4c;
    dst[8] = 0x44;
    dst[9] = 0x52;
  }
  boot_fat_stamp_entry(dst,1);
  if (*(int *)(iVar1 + 0x20) == 1) {
    boot_mem_copy_bytes(dst + 0x20,&L434_FatEntry_0800502c,0x20);
    dst[0x3a] = 2;
    dst[0x3b] = 0;
    boot_fat_stamp_entry(dst + 0x20,0);
    dst[0x3c] = 0;
    dst[0x3d] = 0x18;
    dst[0x3e] = 0;
    dst[0x3f] = 0;
    boot_mem_copy_bytes(dst + 0x40,&L434_FatEntry_0800504c,0x20);
    dst[0x5a] = 0xe;
    dst[0x5b] = 0;
    boot_fat_stamp_entry(dst + 0x40,0);
    dst[0x5c] = 0;
    dst[0x5d] = 0x82;
    dst[0x5e] = 1;
    dst[0x5f] = 0;
  }
  return;
}


/* @08004ee8 boot_fat_stamp_entry OK */

void __stdcall_softfp boot_fat_stamp_entry(byte *entry,int mode)

{
  byte bVar1;
  byte bVar3;
  L434_TM *pLVar4;
  byte bVar6;
  int iVar5;
  uint uVar7;
  byte bVar2;
  
  pLVar4 = boot_time_breakdown_utc((longlong *)DWORD_08004f70);
  iVar5 = (pLVar4->min & 0x3fU) << 5;
  bVar2 = (byte)((uint)iVar5 >> 8) | (byte)(((pLVar4->hour & 0x1fU) << 0xb) >> 8);
  bVar1 = (byte)((uint)pLVar4->sec >> 1) & 0x1f | (byte)iVar5;
  if (pLVar4->year < 0x50) {
    bVar6 = 0;
  }
  else {
    bVar6 = (byte)((uint)((pLVar4->year + -0x50) * 0x200) >> 8);
  }
  uVar7 = (pLVar4->mon + 1) * 0x20 & 0x1e0;
  bVar6 = (byte)(uVar7 >> 8) | bVar6;
  bVar3 = (byte)pLVar4->mday & 0x1f | (byte)uVar7;
  entry[0x16] = bVar1;
  entry[0x17] = bVar2;
  entry[0x18] = bVar3;
  entry[0x19] = bVar6;
  if (mode == 0) {
    entry[0xe] = bVar1;
    entry[0xf] = bVar2;
    entry[0x10] = bVar3;
    entry[0x11] = bVar6;
  }
  return;
}


/* @0800506c boot_gpio_init OK */

void __stdcall_softfp boot_gpio_init(L434_GpioPort *port,L434_GpioConfig *cfg)

{
  sbyte sVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  int iVar8;
  
  for (uVar2 = 0; cfg->pins >> (uVar2 & 0xff) != 0; uVar2 = uVar2 + 1) {
    iVar3 = 1;
    uVar5 = 1 << (uVar2 & 0xff);
    uVar6 = uVar5 & cfg->pins;
    if (uVar6 != 0) {
      if ((cfg->mode == 2) || (cfg->mode == 0x12)) {
        iVar8 = (uVar2 & 7) << 2;
        (&port->AFRL)[uVar2 >> 3] =
             cfg->alternate << iVar8 | (&port->AFRL)[uVar2 >> 3] & ~(0xf << iVar8);
      }
      uVar4 = cfg->mode;
      if ((((uVar4 == 1) || (uVar4 == 2)) || (uVar4 == 0x11)) || (uVar4 == 0x12)) {
        port->OSPEEDR =
             cfg->speed << (uVar2 << 1 & 0xff) | port->OSPEEDR & ~(3 << (uVar2 << 1 & 0xff));
        port->OTYPER = (cfg->mode >> 4 & 1) << (uVar2 & 0xff) | port->OTYPER & ~uVar5;
      }
      sVar1 = (sbyte)(uVar2 << 1);
      port->MODER = (cfg->mode & 3) << sVar1 | port->MODER & ~(3 << sVar1);
      port->PUPDR = cfg->pull << sVar1 | ~(3 << sVar1) & port->PUPDR;
      if ((int)(cfg->mode << 3) < 0) {
        *DAT_08005214 = *DAT_08005214 | 1;
        puVar7 = (uint *)(DAT_08005218 + (uVar2 & 0xfffffffc));
        iVar8 = (uVar2 & 3) << 2;
        if (port == (L434_GpioPort *)0x50000000) {
          iVar3 = 0;
        }
        else if (port != DAT_0800521c) {
          if (port == DAT_08005220) {
            iVar3 = 2;
          }
          else {
            iVar3 = 3;
            if (port != DAT_08005224) {
              if (port == DAT_08005228) {
                iVar3 = 4;
              }
              else if (port == DAT_080051f0) {
                iVar3 = 5;
              }
              else {
                iVar3 = 6;
              }
            }
          }
        }
        *puVar7 = iVar3 << iVar8 | *puVar7 & ~(0xf << iVar8);
        puVar7 = DAT_08005210;
        uVar5 = ~uVar6;
        uVar4 = *DAT_08005210 & uVar5;
        if ((int)(cfg->mode << 0xf) < 0) {
          uVar4 = uVar6 | uVar4;
        }
        *DAT_08005210 = uVar4;
        uVar4 = puVar7[1] & uVar5;
        if ((int)(cfg->mode << 0xe) < 0) {
          uVar4 = uVar6 | uVar4;
        }
        puVar7[1] = uVar4;
        uVar4 = puVar7[2] & uVar5;
        if ((int)(cfg->mode << 0xb) < 0) {
          uVar4 = uVar6 | uVar4;
        }
        puVar7[2] = uVar4;
        uVar5 = uVar5 & puVar7[3];
        if ((int)(cfg->mode << 10) < 0) {
          uVar5 = uVar6 | uVar5;
        }
        puVar7[3] = uVar5;
      }
    }
  }
  return;
}


/* @080051f4 boot_gpio_read_mask OK */

int __stdcall_softfp boot_gpio_read_mask(L434_GpioPort *port,uint pins)

{
  return ~-(uint)((port->IDR & pins) == 0) >> 0x1f;
}


/* @08005202 boot_gpio_write_mask OK */

void __stdcall_softfp boot_gpio_write_mask(L434_GpioPort *port,uint pins,int high)

{
  if (high != 0) {
    port->BSRR = pins;
    return;
  }
  port->BRR = pins;
  return;
}


/* @0800522c boot_usb_msc_init OK */

int __stdcall_softfp boot_usb_msc_init(L434_USB_DevicePrefix *dev,byte config)

{
  byte *pbVar1;
  
  if (dev->speed == 0) {
    boot_usb_ll_open_ep(dev,1,2,0x200);
    boot_usb_ll_open_ep(dev,0x81,2,0x200);
  }
  else {
    boot_usb_ll_open_ep(dev,1,2,0x40);
    boot_usb_ll_open_ep(dev,0x81,2,0x40);
  }
  pbVar1 = boot_usb_static_class_buffer();
  dev->class_data = pbVar1;
  if (pbVar1 == (byte *)0x0) {
    return 1;
  }
  boot_bot_init((L434_BootMSC *)dev);
  return 0;
}


/* @0800528c boot_usb_msc_deinit OK */

int __stdcall_softfp boot_usb_msc_deinit(L434_USB_DevicePrefix *dev,byte config)

{
  boot_usb_ll_close_ep(dev,1);
  boot_usb_ll_close_ep(dev,0x81);
  boot_bot_deinit((L434_BootMSC *)dev);
  if (dev->class_data != (byte *)0x0) {
    boot_usb_static_free_noop();
    dev->class_data = (byte *)0x0;
  }
  return 0;
}


/* @080052bc boot_usb_msc_setup OK */

int __stdcall_softfp boot_usb_msc_setup(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  undefined4 uVar2;
  byte *data;
  
  data = dev->class_data;
  bVar1 = req->bmRequest;
  if ((bVar1 & 0x60) == 0) {
    bVar1 = req->bRequest;
    if (bVar1 == 1) {
      boot_usb_ll_flush_ep(dev,(uint)(byte)req->wIndex);
      boot_usb_ll_close_ep(dev,(uint)(byte)req->wIndex);
      if ((int)((uint)(byte)req->wIndex << 0x18) < 0) {
        if (dev->speed == 0) {
          boot_usb_ll_open_ep(dev,0x81,2,0x200);
        }
        else {
          boot_usb_ll_open_ep(dev,0x81,2,0x40);
        }
      }
      else if (dev->speed == 0) {
        boot_usb_ll_open_ep(dev,1,2,0x200);
      }
      else {
        boot_usb_ll_open_ep(dev,1,2,0x40);
      }
      boot_bot_clear_feature_complete((L434_BootMSC *)dev,(byte)req->wIndex);
    }
    else if (bVar1 == 10) {
      boot_usb_control_send(dev,data + 4,1);
    }
    else if (bVar1 == 0xb) {
      *(uint *)(data + 4) = (uint)(byte)req->wValue;
    }
  }
  else if ((bVar1 & 0x60) == 0x20) {
    if (req->bRequest == 0xfe) {
      if (((req->wValue != 0) || (req->wLength != 1)) || (-1 < (int)((uint)bVar1 << 0x18)))
      goto LAB_0800531e;
      uVar2 = (**(code **)(dev->storage_ops + 0x18))();
      *(undefined4 *)data = uVar2;
      boot_usb_control_send(dev,data,1);
    }
    else {
      if (((req->bRequest != 0xff) || (req->wValue != 0)) ||
         ((req->wLength != 0 || ((int)((uint)bVar1 << 0x18) < 0)))) {
LAB_0800531e:
        boot_usb_stall_control_pipe(dev);
        return 2;
      }
      boot_bot_reset((L434_BootMSC *)dev);
    }
  }
  return 0;
}


/* @080053ba boot_usb_msc_in OK */

int __stdcall_softfp boot_usb_msc_in(L434_USB_DevicePrefix *dev,byte ep)

{
  boot_bot_data_in((L434_BootMSC *)dev,ep);
  return 0;
}


/* @080053c4 boot_usb_msc_out OK */

int __stdcall_softfp boot_usb_msc_out(L434_USB_DevicePrefix *dev,byte ep)

{
  boot_bot_data_out((L434_BootMSC *)dev,ep);
  return 0;
}


/* @080053ce boot_usb_msc_high_speed_config OK */

byte * __stdcall_softfp boot_usb_msc_high_speed_config(ushort *length)

{
  *length = 0x20;
  return DAT_080053f4;
}


/* @080053d6 boot_usb_msc_full_speed_config OK */

byte * __stdcall_softfp boot_usb_msc_full_speed_config(ushort *length)

{
  byte *pbVar1;
  
  *length = 0x20;
  pbVar1 = DAT_080053f8;
  DAT_080053f8[0xf] = 6;
  return pbVar1;
}


/* @080053e2 boot_usb_msc_other_speed_config OK */

byte * __stdcall_softfp boot_usb_msc_other_speed_config(ushort *length)

{
  *length = 0x20;
  return DAT_080053fc;
}


/* @080053ea boot_usb_msc_qualifier OK */

byte * __stdcall_softfp boot_usb_msc_qualifier(ushort *length)

{
  *length = 10;
  return DAT_08005400;
}


/* @08005404 boot_usb_register_storage OK */

int __stdcall_softfp boot_usb_register_storage(L434_USB_DevicePrefix *dev,byte *ops)

{
  if (ops != (byte *)0x0) {
    dev->storage_ops = ops;
  }
  return 0;
}


/* @08005412 boot_TSC_trap WARN */

void __stdcall_softfp boot_TSC_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08005414 boot_time_invalid_sentinel OK */

longlong __stdcall_softfp boot_time_invalid_sentinel(longlong *out)

{
  undefined4 uVar1;
  
  uVar1 = DAT_08005428;
  if (out != (longlong *)0x0) {
    *(undefined4 *)out = DAT_08005424;
    *(undefined4 *)((int)out + 4) = uVar1;
  }
  return CONCAT44(DAT_08005428,DAT_08005424);
}


/* @0800542c boot_usb_reset_transfer_context OK */

void __stdcall_softfp boot_usb_reset_transfer_context(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0800570c;
  *(undefined4 *)(DAT_0800570c + 0x1c) = 0;
  *(undefined4 *)(puVar1 + 0x20) = 0;
  *puVar1 = 0;
  *(undefined4 *)(puVar1 + 0x24) = 0;
  *(undefined4 *)(puVar1 + 0x28) = 0;
  *(undefined4 *)(puVar1 + 0x2c) = 0;
  *(undefined4 *)(puVar1 + 0x30) = 0;
  *(undefined4 *)(puVar1 + 0x34) = 0;
  return;
}


/* @08005444 boot_process_usb_stream OK */

void __stdcall_softfp boot_process_usb_stream(byte *data,uint length)

{
  int iVar1;
  void *data_00;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int local_44;
  uint local_40;
  byte *local_3c;
  uint local_38;
  byte abStack_34 [4];
  byte abStack_30 [28];
  
  local_44 = 0;
  local_40 = 0xffffffff;
  uVar4 = 0;
  boot_mem_fill_aligned(abStack_34,0x1b,0);
  iVar1 = DAT_0800570c;
  local_3c = data;
  local_38 = length;
  while ((data_00 = DAT_080057a4, uVar4 < local_38 && (local_44 == 0))) {
    switch(*(undefined4 *)(iVar1 + 0x20)) {
    case 0:
      iVar2 = *(int *)(iVar1 + 0x24);
      *(byte *)(iVar1 + iVar2) = local_3c[uVar4];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x24) = iVar2;
      if ((iVar2 == 0x1a) || (local_3c[uVar4] == 10)) {
        boot_format_to_string((char *)abStack_34,s_Administrator_080057c0);
        uVar3 = boot_string_length((char *)abStack_34);
        iVar2 = boot_frame_payload_matches(DWORD_08005794,abStack_34,uVar3);
        if (iVar2 == 1) {
          *(undefined4 *)(iVar1 + 0x34) = 1;
          *(undefined4 *)(iVar1 + 0x20) = 1;
        }
        else {
          local_44 = 1;
        }
        *(undefined4 *)(iVar1 + 0x24) = 0;
      }
      if (0x19 < *(uint *)(iVar1 + 0x24)) {
        *(undefined4 *)(iVar1 + 0x24) = 0x1a;
      }
      break;
    case 1:
      iVar2 = *(int *)(iVar1 + 0x24);
      *(byte *)(iVar1 + iVar2) = local_3c[uVar4];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x24) = iVar2;
      if ((iVar2 == 0x1b) || (local_3c[uVar4] == 10)) {
        boot_format_to_string
                  ((char *)abStack_34,s__08X_08X_08X_080057d0,*(undefined4 *)(DWORD_08005798 + 0x14)
                   ,*(undefined4 *)(DWORD_08005798 + 4),*(undefined4 *)DWORD_08005798);
        iVar2 = boot_frame_payload_matches(DAT_0800579c,abStack_30,0x14);
        if ((iVar2 == 1) && (*(int *)(iVar1 + 0x34) == 1)) {
          *(undefined4 *)(iVar1 + 0x20) = 3;
        }
        else {
          local_44 = 1;
        }
        *(undefined4 *)(iVar1 + 0x24) = 0;
      }
      if (0x19 < *(uint *)(iVar1 + 0x24)) {
        *(undefined4 *)(iVar1 + 0x24) = 0x1a;
      }
      break;
    default:
      local_44 = 1;
      boot_lcd_set_symbol(7);
      break;
    case 3:
      iVar2 = *(int *)(iVar1 + 0x24);
      *(byte *)(iVar1 + iVar2) = local_3c[uVar4];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x24) = iVar2;
      if (iVar2 == 7) {
        boot_classify_frame(&local_40,&local_44);
        if (local_40 == DAT_080057a0) {
          uVar4 = uVar4 - 7;
          *(undefined4 *)(iVar1 + 0x20) = 5;
        }
        *(undefined4 *)(iVar1 + 0x24) = 0;
      }
      break;
    case 4:
      iVar2 = *(int *)(iVar1 + 0x24);
      *(byte *)((int)DAT_080057a4 + iVar2) = local_3c[uVar4];
      uVar3 = iVar2 + 1;
      *(uint *)(iVar1 + 0x24) = uVar3;
      iVar2 = *(int *)(iVar1 + 0x1c) + 1;
      *(int *)(iVar1 + 0x1c) = iVar2;
      if ((iVar2 == *(int *)(iVar1 + 0x30)) || (uVar3 == 0x1800)) {
        boot_program_blocks64(data_00,uVar3);
        if (*(int *)(iVar1 + 0x1c) == *(int *)(iVar1 + 0x30)) {
          boot_lcd_set_symbol(6);
          *(undefined4 *)(iVar1 + 0x20) = 7;
        }
        *(undefined4 *)(iVar1 + 0x24) = 0;
      }
      if (DAT_080057a8 <= *(uint *)(iVar1 + 0x24)) {
        *(uint *)(iVar1 + 0x24) = DAT_080057a8;
      }
      break;
    case 5:
      iVar2 = *(int *)(iVar1 + 0x24);
      *(byte *)(iVar1 + iVar2) = local_3c[uVar4];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x24) = iVar2;
      if (iVar2 == 0xb) {
        boot_parse_hex_length(&local_44);
        if (local_44 == 0) {
          boot_lcd_set_symbol(3);
          boot_erase_pages_and_reset_cursor();
        }
        *(undefined4 *)(iVar1 + 0x20) = 4;
        *(undefined4 *)(iVar1 + 0x24) = 0;
        *(undefined4 *)(iVar1 + 0x1c) = 0;
      }
      break;
    case 7:
      iVar2 = *(int *)(iVar1 + 0x24);
      *(byte *)(iVar1 + iVar2) = local_3c[uVar4];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x24) = iVar2;
      if ((iVar2 == 7) || (local_3c[uVar4] == 10)) {
        boot_classify_frame(&local_40,&local_44);
        if (local_40 == DAT_08005710) {
          disableIRQinterrupts();
          boot_request_reset_early();
        }
        local_44 = 1;
      }
    }
    if (local_44 == 1) {
      *(undefined4 *)(iVar1 + 0x34) = 0;
      *(undefined4 *)(iVar1 + 0x20) = 0;
      *(undefined4 *)(iVar1 + 0x24) = 0;
    }
    uVar4 = uVar4 + 1;
  }
  return;
}


/* @08005632 boot_usb_response_data OK */

byte * __stdcall_softfp boot_usb_response_data(void)

{
  return *(byte **)(DAT_080057ac + 0x28);
}


/* @08005638 boot_usb_response_size OK */

uint __stdcall_softfp boot_usb_response_size(void)

{
  return *(uint *)(DAT_080057ac + 0x2c);
}


/* @0800563e boot_frame_matches OK */

int __stdcall_softfp boot_frame_matches(uint tag,uint length)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  
  pvVar1 = DAT_0800570c;
  iVar3 = 0;
  if ((((length + 7 == *(int *)((int)DAT_0800570c + 0x24)) &&
       (uVar2 = boot_read_word_at_index(DAT_0800570c,0), tag == uVar2)) &&
      (*(char *)((int)pvVar1 + 4) == ' ')) &&
     ((*(char *)((int)pvVar1 + *(int *)((int)pvVar1 + 0x24) + -2) == '\r' &&
      (*(char *)((int)pvVar1 + *(int *)((int)pvVar1 + 0x24) + -1) == '\n')))) {
    iVar3 = 1;
  }
  return iVar3;
}


/* @08005678 boot_frame_payload_matches OK */

int __stdcall_softfp boot_frame_payload_matches(uint tag,byte *expected,uint length)

{
  byte bVar1;
  int iVar2;
  uint index;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = boot_frame_matches(tag,length);
  if (iVar2 == 1) {
    iVar3 = 1;
    for (index = 0; index < length; index = index + 1) {
      bVar1 = boot_read_byte_at_index(expected,index);
      if (bVar1 != *(byte *)(DAT_0800570c + index + 5)) {
        return 0;
      }
    }
  }
  return iVar3;
}


/* @080056b2 boot_classify_frame OK */

void __stdcall_softfp boot_classify_frame(uint *tag,int *error)

{
  void *pvVar1;
  uint uVar2;
  
  pvVar1 = DAT_0800570c;
  uVar2 = boot_read_word_at_index(DAT_0800570c,0);
  *tag = 0xffffffff;
  *error = 1;
  if (((*(int *)((int)pvVar1 + 0x24) == 7) && (*(char *)((int)pvVar1 + 4) == ' ')) &&
     (((uVar2 == DWORD_08005794 || ((uVar2 == DAT_0800579c || (uVar2 == DAT_080057b0)))) ||
      ((*(int *)((int)pvVar1 + 0x34) == 1 &&
       (((uVar2 == DAT_080057b4 || (uVar2 == DAT_080057a0)) || (uVar2 == DAT_08005710)))))))) {
    *tag = uVar2;
    *error = 0;
  }
  return;
}


/* @08005714 boot_parse_hex_length OK */

void __stdcall_softfp boot_parse_hex_length(int *error)

{
  void *base;
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  *error = 1;
  base = DAT_080057ac;
  *(undefined4 *)((int)DAT_080057ac + 0x30) = 0;
  uVar1 = boot_read_word_at_index(base,0);
  if (((uVar1 == DAT_080057a0) && (*(char *)((int)base + 4) == ' ')) &&
     (*(char *)((int)base + 10) == ':')) {
    for (uVar1 = 0; uVar1 < 5; uVar1 = uVar1 + 1 & 0xff) {
      uVar2 = (uint)*(byte *)((int)base + uVar1 + 5);
      if (uVar2 - 0x30 < 10) {
        iVar3 = 0x30;
      }
      else if (uVar2 - 0x41 < 6) {
        iVar3 = 0x37;
      }
      else {
        if (5 < uVar2 - 0x61) {
          *(undefined4 *)((int)base + 0x30) = DAT_080057b8;
          break;
        }
        iVar3 = 0x83;
      }
      *(uint *)((int)base + 0x30) =
           *(int *)((int)base + 0x30) + (uVar2 - iVar3 << ((4 - uVar1) * 4 & 0xff));
    }
    if (*(uint *)((int)base + 0x30) <= *(uint *)DWORD_080057bc) {
      *error = 0;
    }
  }
  return;
}


/* @080057e0 boot_format_to_string OK */

int __stdcall_softfp boot_format_to_string(char *dest,char *format,...)

{
  int iVar1;
  undefined4 in_r2;
  undefined4 in_r3;
  char *local_1c;
  undefined4 *local_18;
  undefined4 uStack_14;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  local_18 = &uStack_8;
  local_1c = dest;
  uStack_14 = in_r3;
  uStack_8 = in_r2;
  uStack_4 = in_r3;
  iVar1 = boot_format_engine((void *)((int)&DAT_0800581c + DAT_0800581c),&local_1c,format,&local_18,
                             0);
  *local_1c = '\0';
  if (-1 < iVar1) {
    iVar1 = (int)local_1c - (int)dest;
  }
  return iVar1;
}


/* @08005820 boot_platform_init OK */

void __stdcall_softfp boot_platform_init(void)

{
  *DAT_08005844 = *DAT_08005844 | 0x40;
  boot_systick_init_1ms(0);
  boot_enable_syscfg_and_set_tick_priority();
  return;
}


/* @0800583a boot_chip_revision_id OK */

uint __stdcall_softfp boot_chip_revision_id(void)

{
  return *DAT_08005848 >> 0x10;
}


/* @0800584c boot_read_byte_at_index OK */

byte __stdcall_softfp boot_read_byte_at_index(byte *data,uint index)

{
  return data[index];
}


/* @08005850 boot_read_word_at_index OK */

uint __stdcall_softfp boot_read_word_at_index(void *base,uint index)

{
  return *(uint *)((int)base + index * 4);
}


/* @08005856 boot_time_breakdown_utc OK */

L434_TM * __stdcall_softfp boot_time_breakdown_utc(longlong *seconds)

{
  L434_TM *pLVar1;
  
  pLVar1 = boot_time_breakdown_core((L434_TM *)0x0,*seconds,0);
  return pLVar1;
}


/* @08005866 boot_DMA1_Channel1_trap WARN */

void __stdcall_softfp boot_DMA1_Channel1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08005868 boot_bot_init OK */

void __stdcall_softfp boot_bot_init(L434_BootMSC *dev)

{
  L434_BootBOT *pLVar1;
  
  pLVar1 = dev->bot;
  pLVar1->state = 0;
  pLVar1->status = 0;
  pLVar1->sense_tail = 0;
  pLVar1->sense_head = 0;
  (**(code **)dev->storage_ops)();
  boot_usb_ll_flush_ep((L434_USB_DevicePrefix *)dev,1);
  boot_usb_ll_flush_ep((L434_USB_DevicePrefix *)dev,0x81);
  boot_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,(byte *)&pLVar1->cbw_signature,0x1f);
  return;
}


/* @080058ac boot_bot_reset OK */

void __stdcall_softfp boot_bot_reset(L434_BootMSC *dev)

{
  L434_BootBOT *pLVar1;
  
  pLVar1 = dev->bot;
  pLVar1->state = 0;
  pLVar1->status = 1;
  boot_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,(byte *)&pLVar1->cbw_signature,0x1f);
  return;
}


/* @080058cc boot_bot_deinit OK */

void __stdcall_softfp boot_bot_deinit(L434_BootMSC *dev)

{
  dev->bot->state = 0;
  return;
}


/* @080058d8 boot_bot_data_in OK */

void __stdcall_softfp boot_bot_data_in(L434_BootMSC *dev,byte ep)

{
  L434_BootBOT *pLVar1;
  int iVar2;
  
  pLVar1 = dev->bot;
  if (pLVar1->state == 2) {
    iVar2 = boot_scsi_dispatch(dev,pLVar1->data[DAT_08005a64 + -0xe],
                               pLVar1->data + DAT_08005a64 + -0xc);
    if (iVar2 < 0) {
      boot_bot_send_csw(dev,1);
      return;
    }
  }
  else {
    if (1 < pLVar1->state - 3) {
      return;
    }
    boot_bot_send_csw(dev,0);
  }
  return;
}


/* @08005916 boot_bot_data_out OK */

void __stdcall_softfp boot_bot_data_out(L434_BootMSC *dev,byte ep)

{
  L434_BootBOT *pLVar1;
  int iVar2;
  
  pLVar1 = dev->bot;
  if (pLVar1->state == 0) {
    boot_bot_decode_cbw(dev);
    return;
  }
  if (pLVar1->state != 1) {
    return;
  }
  iVar2 = boot_scsi_dispatch(dev,pLVar1->data[DAT_08005a64 + -0xe],
                             pLVar1->data + DAT_08005a64 + -0xc);
  if (iVar2 < 0) {
    boot_bot_send_csw(dev,1);
  }
  return;
}


/* @08005950 boot_bot_decode_cbw OK */

void __stdcall_softfp boot_bot_decode_cbw(L434_BootMSC *dev)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  L434_BootBOT *pLVar4;
  
  pLVar4 = dev->bot;
  pLVar4->csw_tag = pLVar4->cbw_tag;
  pLVar4->residue = pLVar4->transfer_length;
  uVar2 = boot_usb_ll_rx_count((L434_USB_DevicePrefix *)dev,1);
  if ((((uVar2 != 0x1f) || (pLVar4->cbw_signature != DAT_08005a68)) || (1 < pLVar4->lun)) ||
     ((pLVar4->cdb_length == 0 || (0x10 < pLVar4->cdb_length)))) {
    boot_scsi_queue_sense(dev,pLVar4->lun,5,0x20);
    pLVar4->status = 2;
    boot_bot_abort(dev);
    return;
  }
  iVar3 = boot_scsi_dispatch(dev,pLVar4->lun,pLVar4->data + DAT_08005a64 + -0xc);
  bVar1 = pLVar4->state;
  if (-1 < iVar3) {
    if (((bVar1 != 2) && (bVar1 != 1)) && (bVar1 != 3)) {
      if (pLVar4->data_length != 0) {
        boot_bot_send_data(dev,pLVar4->data,(uint)pLVar4->data_length);
        return;
      }
      boot_bot_send_csw(dev,0);
    }
    return;
  }
  if (bVar1 != 5) {
    boot_bot_abort(dev);
    return;
  }
  boot_bot_send_csw(dev,1);
  return;
}


/* @080059f4 boot_bot_send_data OK */

void __stdcall_softfp boot_bot_send_data(L434_BootMSC *dev,byte *buffer,uint length)

{
  L434_BootBOT *pLVar1;
  
  pLVar1 = dev->bot;
  if (pLVar1->transfer_length < length) {
    length = pLVar1->transfer_length;
  }
  pLVar1->residue = pLVar1->residue - (length & 0xffff);
  pLVar1->csw_status = 0;
  pLVar1->state = 4;
  boot_usb_ll_transmit((L434_USB_DevicePrefix *)dev,0x81,buffer,length & 0xffff);
  return;
}


/* @08005a30 boot_bot_send_csw OK */

void __stdcall_softfp boot_bot_send_csw(L434_BootMSC *dev,byte status)

{
  L434_BootBOT *pLVar1;
  
  pLVar1 = dev->bot;
  pLVar1->csw_signature = DAT_08005a6c;
  pLVar1->csw_status = status;
  pLVar1->state = 0;
  boot_usb_ll_transmit((L434_USB_DevicePrefix *)dev,0x81,(byte *)&pLVar1->csw_signature,0xd);
  boot_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,(byte *)&pLVar1->cbw_signature,0x1f);
  return;
}


/* @08005a70 boot_bot_abort OK */

void __stdcall_softfp boot_bot_abort(L434_BootMSC *dev)

{
  L434_BootBOT *pLVar1;
  
  pLVar1 = dev->bot;
  if (((pLVar1->cbw_flags == 0) && (pLVar1->transfer_length != 0)) && (pLVar1->status == 0)) {
    boot_usb_ll_stall_ep((L434_USB_DevicePrefix *)dev,1);
  }
  boot_usb_ll_stall_ep((L434_USB_DevicePrefix *)dev,0x81);
  if (pLVar1->status == 2) {
    boot_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,(byte *)&pLVar1->cbw_signature,0x1f);
  }
  return;
}


/* @08005ab8 boot_bot_clear_feature_complete OK */

void __stdcall_softfp boot_bot_clear_feature_complete(L434_BootMSC *dev,byte ep)

{
  byte bVar1;
  L434_BootBOT *pLVar2;
  
  pLVar2 = dev->bot;
  bVar1 = pLVar2->status;
  if (bVar1 == 2) {
    boot_usb_ll_stall_ep((L434_USB_DevicePrefix *)dev,0x81);
    pLVar2->status = 0;
    return;
  }
  if (((int)((uint)ep << 0x18) < 0) && (bVar1 != 1)) {
    boot_bot_send_csw(dev,1);
  }
  return;
}


/* @08005ae2 boot_DMA1_Channel2_3_trap WARN */

void __stdcall_softfp boot_DMA1_Channel2_3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08005ae4 boot_show_BLDR_and_init_image_info OK */

void __stdcall_softfp boot_show_BLDR_and_init_image_info(void)

{
  int *piVar1;
  
  boot_lcd_show_text4(DAT_08005c0c);
  if ((DAT_08005c10 != DAT_08005c14) || (DAT_08005c18 != DAT_08005c1c)) {
    boot_lcd_set_symbol(7);
    boot_fatal_loop();
  }
  piVar1 = DAT_08005c20;
  *DAT_08005c20 = (DAT_08005c24 - DAT_08005c28) + 5;
  piVar1[1] = 0;
  return;
}


/* @08005b18 boot_verify_image_crc_and_stack OK */

int __stdcall_softfp boot_verify_image_crc_and_stack(uint image)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar2 = DAT_08005c28;
  puVar1 = DAT_08005c14;
  if (image == 1) {
    uVar5 = *(uint *)(DAT_08005c24 + 1);
    uVar3 = boot_crc32_words(DAT_08005c28,(DAT_08005c24 + 1) - (int)DAT_08005c28);
    uVar4 = DAT_08005c2c & *puVar2;
  }
  else {
    uVar5 = *(uint *)(DAT_08005c1c + 1);
    uVar3 = boot_crc32_words(DAT_08005c14,(DAT_08005c1c + 1) - (int)DAT_08005c14);
    uVar4 = DAT_08005c2c & *puVar1;
  }
  if ((uVar5 != uVar3) || (uVar4 != 0x20000000)) {
    if (image == 1) {
      boot_mark_request();
      return 0;
    }
    boot_lcd_set_symbol(7);
    boot_fatal_loop();
  }
  return 1;
}


/* @08005b7e boot_erase_pages_and_reset_cursor OK */

void __stdcall_softfp boot_erase_pages_and_reset_cursor(void)

{
  uint uVar1;
  uint address;
  uint uVar2;
  
  uVar1 = DAT_08005c28;
  address = DAT_08005c28;
  for (uVar2 = (DAT_08005c24 - DAT_08005c28) + 0x84 >> 7; uVar2 != 0; uVar2 = uVar2 - 1) {
    boot_flash_erase_retry(address);
    address = address + 0x80;
  }
  *(uint *)(DAT_08005c20 + 4) = uVar1;
  return;
}


/* @08005ba0 boot_program_blocks64 OK */

void __stdcall_softfp boot_program_blocks64(void *data,uint length)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = DAT_08005c20;
  iVar2 = 0;
  for (uVar3 = length + 0x3f >> 6; uVar3 != 0; uVar3 = uVar3 - 1) {
    boot_program_16_words_retry(*(uint **)(iVar1 + 4),(uint *)((int)data + iVar2 * 0x40));
    *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 0x40;
    iVar2 = iVar2 + 1;
  }
  return;
}


/* @08005bc8 boot_request_pending OK */

int __stdcall_softfp boot_request_pending(void)

{
  if (*DAT_08005c30 == DAT_08005c34) {
    return 1;
  }
  return 0;
}


/* @08005bda boot_clear_request OK */

void __stdcall_softfp boot_clear_request(void)

{
  boot_eeprom_erase_word_retry(DAT_08005c30);
  return;
}


/* @08005be4 boot_transfer_to_application OK */

void __stdcall_softfp boot_transfer_to_application(void)

{
  bool bVar1;
  undefined4 *puVar2;
  code *pcVar3;
  
  puVar2 = DAT_08005c38;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(*DAT_08005c28);
  }
  *DAT_08005c38 = DAT_08005c28[1];
  pcVar3 = (code *)*puVar2;
  puVar2[1] = pcVar3;
  (*pcVar3)();
  return;
}


/* @08005bfc boot_mark_request OK */

void __stdcall_softfp boot_mark_request(void)

{
  boot_eeprom_write_word_retry(DAT_08005c30,DAT_08005c34);
  return;
}


/* @08005c3c boot_enable_syscfg_and_set_tick_priority OK */

void __stdcall_softfp boot_enable_syscfg_and_set_tick_priority(void)

{
  *DAT_08005c58 = *DAT_08005c58 | 1;
  boot_hal_set_priority(-1,0);
  return;
}


/* @08005c5c boot_time_breakdown_core OK */

L434_TM * __stdcall_softfp boot_time_breakdown_core(L434_TM *dest,longlong seconds,int dst_status)

{
  ulonglong uVar1;
  int iVar2;
  word *pwVar3;
  uint extraout_r2;
  undefined4 extraout_r2_00;
  int extraout_r2_01;
  int extraout_r3;
  word *pwVar4;
  undefined4 extraout_r3_00;
  uint year;
  int dividend;
  int iVar5;
  longlong lVar6;
  ulonglong uVar7;
  longlong lVar8;
  uint local_28;
  int iStack_24;
  
  uVar1 = (ulonglong)DAT_08005ddc;
  if (dest == (L434_TM *)0x0) {
    dest = DAT_08005de0;
  }
  dest->isdst = dst_status;
  lVar8 = seconds + uVar1;
  while( true ) {
    lVar6 = boot_i64_divmod(lVar8,(ulonglong)DAT_08005de4);
    iVar5 = (int)lVar6;
    boot_i64_divmod(lVar8,(ulonglong)DAT_08005de4);
    local_28 = extraout_r2;
    iStack_24 = extraout_r3;
    if (extraout_r3 < 0) {
      iVar5 = iVar5 + -1;
      local_28 = DAT_08005de4 + extraout_r2;
      iStack_24 = extraout_r3 + (uint)CARRY4(DAT_08005de4,extraout_r2);
    }
    uVar7 = boot_signed_divmod(iVar5 + 1,7);
    iVar2 = (int)(uVar7 >> 0x20);
    if ((longlong)uVar7 < 0) {
      iVar2 = iVar2 + 7;
    }
    dest->wday = iVar2;
    uVar7 = boot_signed_divmod(iVar5,0x16d);
    year = (uint)uVar7;
    while( true ) {
      while( true ) {
        iVar2 = boot_calendar_day_offset(year,0);
        iVar2 = iVar2 + year * 0x16d;
        if (iVar2 <= iVar5) break;
        year = year - 1;
      }
      if ((iVar5 <= iVar2 + 0x16d) ||
         (((iVar5 == iVar2 + 0x16e &&
           (dividend = year + DAT_08005de8,
           dividend == ((int)(((uint)(dividend >> 1) >> 0x1e) + dividend) >> 2) * 4)) &&
          ((uVar7 = boot_signed_divmod(dividend,100), (int)(uVar7 >> 0x20) != 0 ||
           (uVar7 = boot_signed_divmod(dividend,400), (int)(uVar7 >> 0x20) == 0)))))) break;
      year = year + 1;
    }
    iVar5 = iVar5 - iVar2;
    dest->year = year;
    dest->yday = iVar5;
    if (((year & 3) == 0) && (year != 0)) {
      pwVar3 = boot_leap_months_0_10;
    }
    else {
      pwVar3 = boot_regular_months_0_9;
    }
    iVar2 = 0xc;
    pwVar4 = pwVar3 + 0xc;
    do {
      iVar2 = iVar2 + -1;
      pwVar4 = pwVar4 + -1;
    } while (iVar5 < (short)*pwVar4);
    dest->mon = iVar2;
    dest->mday = (iVar5 - (short)pwVar3[iVar2]) + 1;
    lVar8 = boot_i64_divmod(CONCAT44(iStack_24,local_28),0xe10);
    dest->hour = (int)lVar8;
    boot_i64_divmod(CONCAT44(iStack_24,local_28),0xe10);
    lVar8 = boot_i64_divmod(CONCAT44(extraout_r3_00,extraout_r2_00),0x3c);
    dest->min = (int)lVar8;
    boot_i64_divmod(CONCAT44(extraout_r3_00,extraout_r2_00),0x3c);
    dest->sec = extraout_r2_01;
    if (-1 < dest->isdst) break;
    iVar5 = boot_time_dst_unknown(dest);
    dest->isdst = iVar5;
    lVar8 = seconds + uVar1 + 0xe10;
    if (iVar5 < 1) {
      return dest;
    }
  }
  return dest;
}


/* @08005e1c boot_scsi_dispatch OK */

int __stdcall_softfp boot_scsi_dispatch(L434_BootMSC *dev,byte lun,byte *cdb)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = *cdb;
  if (bVar1 == 0) {
    iVar2 = boot_scsi_test_unit_ready(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 3) {
    iVar2 = boot_scsi_request_sense(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x12) {
    iVar2 = boot_scsi_inquiry(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x1a) {
    iVar2 = boot_scsi_mode_sense6(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x1b) {
    iVar2 = boot_scsi_no_data(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x1e) {
    iVar2 = boot_scsi_no_data(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x23) {
    iVar2 = boot_scsi_read_format_capacities(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 != 0x25) {
    if (bVar1 == 0x28) {
      iVar2 = boot_scsi_read10(dev,lun,cdb);
      return iVar2;
    }
    if (bVar1 == 0x2a) {
      iVar2 = boot_scsi_write10(dev,lun,cdb);
      return iVar2;
    }
    if (bVar1 == 0x2f) {
      iVar2 = boot_scsi_verify10(dev,lun,cdb);
      return iVar2;
    }
    if (bVar1 != 0x5a) {
      boot_scsi_queue_sense(dev,lun,5,0x20);
      return -1;
    }
    iVar2 = boot_scsi_mode_sense10(dev,lun,cdb);
    return iVar2;
  }
  iVar2 = boot_scsi_read_capacity10(dev,lun,cdb);
  return iVar2;
}


/* @08005ea8 boot_scsi_test_unit_ready OK */

int __stdcall_softfp boot_scsi_test_unit_ready(L434_BootMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  undefined3 in_register_00000025;
  L434_BootBOT *pLVar2;
  
  pLVar2 = dev->bot;
  if (pLVar2->transfer_length != 0) {
    boot_scsi_queue_sense(dev,pLVar2->lun,5,0x20);
    return -1;
  }
  iVar1 = (**(code **)(dev->storage_ops + 8))(CONCAT31(in_register_00000025,lun));
  if (iVar1 != 0) {
    boot_scsi_queue_sense(dev,lun,2,0x3a);
    pLVar2->state = 5;
    return -1;
  }
  pLVar2->data_length = 0;
  return 0;
}


/* @08005efa boot_scsi_inquiry OK */

int __stdcall_softfp boot_scsi_inquiry(L434_BootMSC *dev,byte lun,byte *cdb)

{
  L434_BootBOT *pLVar1;
  undefined3 in_register_00000025;
  int iVar2;
  uint uVar3;
  
  pLVar1 = dev->bot;
  if ((int)((uint)cdb[1] << 0x1f) < 0) {
    uVar3 = 7;
    iVar2 = DAT_08006230;
  }
  else {
    iVar2 = *(int *)(dev->storage_ops + 0x1c) + CONCAT31(in_register_00000025,lun) * 0x24;
    uVar3 = (uint)cdb[4];
    if ((ushort)(*(byte *)(iVar2 + 4) + 5) < uVar3) {
      return -1;
    }
  }
  pLVar1->data_length = (ushort)uVar3;
  while (uVar3 != 0) {
    uVar3 = uVar3 - 1 & 0xffff;
    pLVar1->data[uVar3] = *(byte *)(iVar2 + uVar3);
  }
  pLVar1->data[0] = 0;
  return 0;
}


/* @08005f4e boot_scsi_read_capacity10 OK */

int __stdcall_softfp boot_scsi_read_capacity10(L434_BootMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  undefined3 in_register_00000025;
  L434_BootBOT *pLVar2;
  uint *puVar3;
  
  pLVar2 = dev->bot;
  puVar3 = &pLVar2->block_count;
  iVar1 = (**(code **)(dev->storage_ops + 4))
                    (CONCAT31(in_register_00000025,lun),puVar3,&pLVar2->block_size);
  if (iVar1 != 0) {
    boot_scsi_queue_sense(dev,lun,2,0x3a);
    return -1;
  }
  pLVar2->data[0] = (byte)(*puVar3 - 1 >> 0x18);
  pLVar2->data[1] = (byte)(*puVar3 - 1 >> 0x10);
  pLVar2->data[2] = (byte)(*puVar3 - 1 >> 8);
  pLVar2->data[3] = (char)*puVar3 - 1;
  pLVar2->data[4] = 0;
  pLVar2->data[5] = 0;
  iVar1 = DAT_08006234 + -0xc;
  pLVar2->data[6] = (byte)((ushort)*(undefined2 *)(pLVar2->data + iVar1) >> 8);
  pLVar2->data[7] = (byte)*(undefined2 *)(pLVar2->data + iVar1);
  pLVar2->data_length = 8;
  return 0;
}


/* @08005fbe boot_scsi_read_format_capacities OK */

int __stdcall_softfp boot_scsi_read_format_capacities(L434_BootMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  undefined3 in_register_00000025;
  ushort uVar2;
  L434_BootBOT *pLVar3;
  undefined4 local_20;
  byte *local_1c [2];
  
  local_20 = CONCAT31(in_register_00000025,lun);
  pLVar3 = dev->bot;
  for (uVar2 = 0; uVar2 < 0xc; uVar2 = uVar2 + 1) {
    pLVar3->data[uVar2] = 0;
  }
  local_1c[0] = cdb;
  iVar1 = (**(code **)(dev->storage_ops + 4))(local_20,local_1c,&local_20);
  if (iVar1 != 0) {
    boot_scsi_queue_sense(dev,lun,2,0x3a);
    return -1;
  }
  pLVar3->data[3] = 8;
  pLVar3->data[4] = (byte)((uint)(local_1c[0] + -1) >> 0x18);
  pLVar3->data[5] = (byte)((uint)(local_1c[0] + -1) >> 0x10);
  pLVar3->data[6] = (byte)((uint)(local_1c[0] + -1) >> 8);
  pLVar3->data[7] = (char)local_1c[0] - 1;
  pLVar3->data[8] = 2;
  pLVar3->data[9] = 0;
  pLVar3->data[10] = (byte)((uint)local_20 >> 8);
  pLVar3->data[0xb] = (byte)local_20;
  pLVar3->data_length = 0xc;
  return 0;
}


/* @08006042 boot_scsi_mode_sense6 OK */

int __stdcall_softfp boot_scsi_mode_sense6(L434_BootMSC *dev,byte lun,byte *cdb)

{
  L434_BootBOT *pLVar1;
  uint uVar2;
  
  pLVar1 = dev->bot;
  uVar2 = 8;
  pLVar1->data_length = 8;
  while (uVar2 != 0) {
    uVar2 = uVar2 - 1 & 0xffff;
    pLVar1->data[uVar2] = *(byte *)(DAT_08006338 + uVar2);
    if (*DAT_0800633c == 1) {
      pLVar1->data[2] = pLVar1->data[2] | 0x80;
    }
    else {
      pLVar1->data[2] = pLVar1->data[2] & 0x7f;
    }
  }
  return 0;
}


/* @0800607c boot_scsi_mode_sense10 OK */

int __stdcall_softfp boot_scsi_mode_sense10(L434_BootMSC *dev,byte lun,byte *cdb)

{
  L434_BootBOT *pLVar1;
  uint uVar2;
  
  uVar2 = 8;
  pLVar1 = dev->bot;
  pLVar1->data_length = 8;
  while (uVar2 != 0) {
    uVar2 = uVar2 - 1 & 0xffff;
    pLVar1->data[uVar2] = *(byte *)(DAT_08006340 + uVar2);
  }
  return 0;
}


/* @0800609e boot_scsi_request_sense OK */

int __stdcall_softfp boot_scsi_request_sense(L434_BootMSC *dev,byte lun,byte *cdb)

{
  L434_BootBOT *pLVar1;
  int iVar2;
  byte bVar3;
  byte *pbVar4;
  
  pLVar1 = dev->bot;
  for (bVar3 = 0; bVar3 < 0x12; bVar3 = bVar3 + 1) {
    pLVar1->data[bVar3] = 0;
  }
  pLVar1->data[0] = 0x70;
  pLVar1->data[7] = 0xc;
  pbVar4 = &pLVar1->sense_head;
  if ((uint)*pbVar4 != (uint)pLVar1->sense_tail) {
    pLVar1->data[2] = pLVar1->sense_queue[(uint)*pbVar4 * 8];
    pLVar1->data[0xc] = pLVar1->sense_queue[(uint)*pbVar4 * 8 + 5];
    pLVar1->data[0xd] = pLVar1->sense_queue[(uint)*pbVar4 * 8 + 4];
    bVar3 = *pbVar4;
    *pbVar4 = bVar3 + 1;
    if ((byte)(bVar3 + 1) == 4) {
      *pbVar4 = 0;
    }
  }
  pLVar1->data_length = 0x12;
  if (cdb[4] < 0x13) {
    pLVar1->data_length = (ushort)cdb[4];
    iVar2 = 0;
  }
  else {
    iVar2 = -1;
  }
  return iVar2;
}


/* @0800611e boot_scsi_queue_sense OK */

void __stdcall_softfp boot_scsi_queue_sense(L434_BootMSC *dev,byte lun,byte key,byte asc)

{
  byte bVar1;
  L434_BootBOT *pLVar2;
  byte *pbVar3;
  undefined3 in_register_0000002d;
  
  pLVar2 = dev->bot;
  pbVar3 = &pLVar2->sense_tail;
  pLVar2->sense_queue[(uint)*pbVar3 * 8] = key;
  *(int *)(pLVar2->sense_queue + (uint)*pbVar3 * 8 + 4) = CONCAT31(in_register_0000002d,asc) << 8;
  bVar1 = *pbVar3;
  *pbVar3 = bVar1 + 1;
  if ((byte)(bVar1 + 1) == 4) {
    *pbVar3 = 0;
  }
  return;
}


/* @08006158 boot_scsi_no_data OK */

int __stdcall_softfp boot_scsi_no_data(L434_BootMSC *dev,byte lun,byte *cdb)

{
  dev->bot->data_length = 0;
  return 0;
}


/* @08006166 boot_scsi_read10 OK */

int __stdcall_softfp boot_scsi_read10(L434_BootMSC *dev,byte lun,byte *cdb)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined3 in_register_00000025;
  L434_BootBOT *pLVar5;
  uint *puVar6;
  
  pLVar5 = dev->bot;
  if (pLVar5->state == 0) {
    if ((int)((uint)pLVar5->cbw_flags << 0x18) < 0) {
      iVar3 = (**(code **)(dev->storage_ops + 8))(CONCAT31(in_register_00000025,lun));
      if (iVar3 != 0) {
        boot_scsi_queue_sense(dev,lun,2,0x3a);
        return -1;
      }
      puVar6 = &pLVar5->byte_address;
      *puVar6 = (uint)cdb[5] | (uint)cdb[4] << 8 | (uint)cdb[3] << 0x10 | (uint)cdb[2] << 0x18;
      bVar1 = cdb[7];
      bVar2 = cdb[8];
      pLVar5->bytes_left = (uint)CONCAT11(bVar1,bVar2);
      iVar3 = boot_scsi_check_range(dev,lun,*puVar6,(uint)CONCAT11(bVar1,bVar2));
      if (iVar3 < 0) {
        return -1;
      }
      pLVar5->state = 2;
      iVar3 = DAT_08006234 + -0xc;
      *puVar6 = (uint)*(ushort *)(pLVar5->data + iVar3) * *puVar6;
      uVar4 = (uint)*(ushort *)(pLVar5->data + iVar3) * pLVar5->bytes_left;
      pLVar5->bytes_left = uVar4;
      if (pLVar5->transfer_length == uVar4) goto LAB_0800621e;
    }
    boot_scsi_queue_sense(dev,pLVar5->lun,5,0x20);
    return -1;
  }
LAB_0800621e:
  pLVar5->data_length = 0x200;
  iVar3 = boot_scsi_read_chunk(dev,lun);
  return iVar3;
}


/* @08006238 boot_scsi_write10 OK */

int __stdcall_softfp boot_scsi_write10(L434_BootMSC *dev,byte lun,byte *cdb)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined3 in_register_00000025;
  uint uVar4;
  L434_BootBOT *pLVar5;
  uint *puVar6;
  
  pLVar5 = dev->bot;
  if (pLVar5->state != 0) {
    iVar3 = boot_scsi_write_chunk(dev,lun);
    return iVar3;
  }
  if (-1 < (int)((uint)pLVar5->cbw_flags << 0x18)) {
    iVar3 = (**(code **)(dev->storage_ops + 8))(CONCAT31(in_register_00000025,lun));
    if (iVar3 != 0) {
      boot_scsi_queue_sense(dev,lun,2,0x3a);
      return -1;
    }
    iVar3 = (**(code **)(dev->storage_ops + 0xc))(lun);
    if (iVar3 != 0) {
      boot_scsi_queue_sense(dev,lun,2,0x27);
      return -1;
    }
    puVar6 = &pLVar5->byte_address;
    *puVar6 = (uint)cdb[5] | (uint)cdb[4] << 8 | (uint)cdb[3] << 0x10 | (uint)cdb[2] << 0x18;
    bVar1 = cdb[7];
    bVar2 = cdb[8];
    pLVar5->bytes_left = (uint)CONCAT11(bVar1,bVar2);
    iVar3 = boot_scsi_check_range(dev,lun,*puVar6,(uint)CONCAT11(bVar1,bVar2));
    if (iVar3 < 0) {
      return -1;
    }
    iVar3 = DAT_08006344 + -0xc;
    *puVar6 = (uint)*(ushort *)(pLVar5->data + iVar3) * *puVar6;
    uVar4 = (uint)*(ushort *)(pLVar5->data + iVar3) * pLVar5->bytes_left;
    pLVar5->bytes_left = uVar4;
    if (pLVar5->transfer_length == uVar4) {
      pLVar5->state = 1;
      uVar4 = pLVar5->bytes_left;
      if (0x1ff < pLVar5->bytes_left) {
        uVar4 = 0x200;
      }
      boot_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,pLVar5->data,uVar4 & 0xffff);
      return 0;
    }
  }
  boot_scsi_queue_sense(dev,pLVar5->lun,5,0x20);
  return -1;
}


/* @08006348 boot_scsi_verify10 OK */

int __stdcall_softfp boot_scsi_verify10(L434_BootMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  L434_BootBOT *pLVar2;
  
  pLVar2 = dev->bot;
  if ((int)((uint)cdb[1] << 0x1e) < 0) {
    boot_scsi_queue_sense(dev,lun,5,0x24);
    return -1;
  }
  iVar1 = boot_scsi_check_range(dev,lun,pLVar2->byte_address,pLVar2->bytes_left & 0xffff);
  if (iVar1 < 0) {
    return -1;
  }
  pLVar2->data_length = 0;
  return 0;
}


/* @08006384 boot_scsi_check_range OK */

int __stdcall_softfp boot_scsi_check_range(L434_BootMSC *dev,byte lun,uint block,uint count)

{
  if (dev->bot->block_count < block + count) {
    boot_scsi_queue_sense(dev,lun,5,0x21);
    return -1;
  }
  return 0;
}


/* @080063aa boot_scsi_read_chunk OK */

int __stdcall_softfp boot_scsi_read_chunk(L434_BootMSC *dev,byte lun)

{
  int iVar1;
  uint dividend;
  L434_BootBOT *pLVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  
  pLVar2 = dev->bot;
  dividend = pLVar2->bytes_left;
  if (0x200 < pLVar2->bytes_left) {
    dividend = 0x200;
  }
  uVar3 = boot_unsigned_divmod(dividend,(uint)pLVar2->block_size);
  uVar4 = boot_unsigned_divmod(pLVar2->byte_address,(uint)pLVar2->block_size);
  iVar1 = (**(code **)(dev->storage_ops + 0x10))(lun,pLVar2->data,(int)uVar4,(uint)uVar3 & 0xffff);
  if (iVar1 < 0) {
    boot_scsi_queue_sense(dev,lun,4,0x11);
    return -1;
  }
  boot_usb_ll_transmit((L434_USB_DevicePrefix *)dev,0x81,pLVar2->data,dividend & 0xffff);
  pLVar2->byte_address = pLVar2->byte_address + dividend;
  pLVar2->bytes_left = pLVar2->bytes_left - dividend;
  pLVar2->residue = pLVar2->residue - dividend;
  if (pLVar2->bytes_left == 0) {
    pLVar2->state = 3;
  }
  return 0;
}


/* @0800643a boot_scsi_write_chunk OK */

int __stdcall_softfp boot_scsi_write_chunk(L434_BootMSC *dev,byte lun)

{
  int iVar1;
  uint uVar2;
  L434_BootBOT *pLVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  
  pLVar3 = dev->bot;
  uVar2 = pLVar3->bytes_left;
  if (0x200 < pLVar3->bytes_left) {
    uVar2 = 0x200;
  }
  uVar4 = boot_unsigned_divmod(uVar2,(uint)pLVar3->block_size);
  uVar5 = boot_unsigned_divmod(pLVar3->byte_address,(uint)pLVar3->block_size);
  iVar1 = (**(code **)(dev->storage_ops + 0x14))(lun,pLVar3->data,(int)uVar5,(uint)uVar4 & 0xffff);
  if (iVar1 < 0) {
    boot_scsi_queue_sense(dev,lun,4,3);
    iVar1 = -1;
  }
  else {
    pLVar3->byte_address = pLVar3->byte_address + uVar2;
    pLVar3->bytes_left = pLVar3->bytes_left - uVar2;
    pLVar3->residue = pLVar3->residue - uVar2;
    uVar2 = pLVar3->bytes_left;
    if (uVar2 == 0) {
      boot_bot_send_csw(dev,0);
    }
    else {
      if (0x1ff < uVar2) {
        uVar2 = 0x200;
      }
      boot_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,pLVar3->data,uVar2 & 0xffff);
    }
    iVar1 = 0;
  }
  return iVar1;
}


/* @080064de boot_DMA1_Channel4_5_6_7_trap WARN */

void __stdcall_softfp boot_DMA1_Channel4_5_6_7_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080064e0 boot_crc_clock_disable OK */

void __stdcall_softfp boot_crc_clock_disable(void)

{
  *DAT_0800654c = DAT_08006550 & *DAT_0800654c;
  return;
}


/* @080064ec boot_crc32_words OK */

uint __stdcall_softfp boot_crc32_words(void *data,uint bytes)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  boot_irq_guard_enter();
  puVar1 = DAT_0800654c;
  *DAT_0800654c = *DAT_0800654c | 0x1000;
  puVar2 = DAT_08006554;
  DAT_08006554[2] = 1;
  puVar2[5] = DAT_08006558;
  puVar2[2] = 0;
  puVar2[4] = 0xffffffff;
  for (uVar4 = 0; uVar4 < bytes >> 2; uVar4 = uVar4 + 1) {
    uVar3 = boot_read_word_at_index(data,uVar4);
    *puVar2 = uVar3;
  }
  uVar4 = *puVar2;
  *puVar1 = DAT_08006550 & *puVar1;
  boot_irq_guard_leave();
  return uVar4;
}


/* @0800655c boot_call_sram_entry OK */

int __stdcall_softfp boot_call_sram_entry(uint *dst,uint *src)

{
  int iVar1;
  
  iVar1 = boot_ram_program_16_words(dst,src);
  return iVar1;
}


/* @0800656c boot_eeprom_write_word_retry OK */

void __stdcall_softfp boot_eeprom_write_word_retry(uint *dst,uint value)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  boot_irq_guard_enter();
  if (value != *dst) {
    do {
      boot_eeprom_unlock();
      iVar1 = boot_eeprom_program(2,dst,value);
      boot_eeprom_lock();
      uVar2 = uVar2 + 1;
      if (iVar1 == 0) break;
      boot_delay_ticks(5);
    } while (uVar2 < 4);
    if (iVar1 != 0) {
      boot_lcd_set_symbol(7);
      boot_fatal_loop();
    }
  }
  boot_irq_guard_leave();
  return;
}


/* @080065ba boot_eeprom_erase_word_retry OK */

void __stdcall_softfp boot_eeprom_erase_word_retry(uint *dst)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  boot_irq_guard_enter();
  do {
    boot_eeprom_unlock();
    iVar1 = boot_eeprom_erase_word(dst);
    boot_eeprom_lock();
    uVar2 = uVar2 + 1;
    if (iVar1 == 0) break;
    boot_delay_ticks(5);
  } while (uVar2 < 4);
  if (iVar1 != 0) {
    boot_lcd_set_symbol(7);
    boot_fatal_loop();
  }
  boot_irq_guard_leave();
  return;
}


/* @080065fc boot_program_16_words_retry OK */

void __stdcall_softfp boot_program_16_words_retry(uint *dst,uint *src)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  boot_irq_guard_enter();
  do {
    boot_flash_program_unlock();
    iVar1 = boot_call_sram_entry(dst,src);
    boot_flash_program_lock();
    boot_eeprom_lock();
    uVar2 = uVar2 + 1;
    if (iVar1 == 0) break;
    boot_delay_ticks(5);
  } while (uVar2 < 4);
  if (iVar1 != 0) {
    boot_lcd_set_symbol(7);
    boot_fatal_loop();
  }
  boot_irq_guard_leave();
  return;
}


/* @08006648 boot_flash_erase_retry OK */

void __stdcall_softfp boot_flash_erase_retry(uint address)

{
  int iVar1;
  uint uVar2;
  uint local_20;
  uint local_1c;
  uint local_18;
  undefined4 uStack_14;
  
  local_1c = DAT_080066ac;
  uStack_14 = DAT_080066b4;
  uVar2 = 0;
  local_20 = 0;
  local_18 = address;
  boot_irq_guard_enter();
  do {
    boot_flash_program_unlock();
    iVar1 = boot_flash_erase_pages(&local_1c,&local_20);
    boot_flash_program_lock();
    boot_eeprom_lock();
    uVar2 = uVar2 + 1;
    if ((iVar1 == 0) || (boot_delay_ticks(5), local_20 == 0xffffffff)) break;
  } while (uVar2 < 4);
  if (iVar1 != 0) {
    boot_lcd_set_symbol(7);
    boot_fatal_loop();
  }
  boot_irq_guard_leave();
  return;
}


/* @080066b8 boot_calendar_day_offset OK */

int __stdcall_softfp boot_calendar_day_offset(int year,int month)

{
  int dividend;
  word *pwVar1;
  int dividend_00;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if (year < 0) {
    dividend_00 = year + -100;
    dividend = year;
  }
  else {
    dividend_00 = year + 299;
    dividend = year + -1;
  }
  uVar2 = boot_signed_divmod(dividend,100);
  uVar3 = boot_signed_divmod(dividend_00,400);
  if (((year & 3U) == 0) && (year != 0)) {
    pwVar1 = boot_month_offsets_pair;
  }
  else {
    pwVar1 = (word *)0x800671c;
  }
  return (((int)(((uint)(dividend >> 1) >> 0x1e) + dividend) >> 2) - (int)uVar2) + (int)uVar3 +
         (int)(short)pwVar1[month];
}


/* @08006734 boot_time_dst_unknown OK */

int __stdcall_softfp boot_time_dst_unknown(L434_TM *tm)

{
  return -1;
}


/* @0800673a boot_USART4_5_trap WARN */

void __stdcall_softfp boot_USART4_5_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0800673c boot_flash_erase_pages OK */

int __stdcall_softfp boot_flash_erase_pages(uint *request,uint *error_page)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint address;
  
  iVar1 = DAT_08006838;
  if (*(int *)(DAT_08006838 + 0x10) == 1) {
    return 2;
  }
  *(undefined4 *)(DAT_08006838 + 0x10) = 1;
  iVar3 = boot_flash_wait_operation(DAT_0800683c);
  if (iVar3 == 0) {
    *error_page = 0xffffffff;
    for (address = request[1]; address < request[2] * 0x80 + request[1]; address = address + 0x80) {
      boot_flash_begin_page_erase(address);
      iVar3 = boot_flash_wait_operation(DAT_0800683c);
      puVar2 = DAT_08006840;
      *DAT_08006840 = *DAT_08006840 & 0xfffffff7;
      *puVar2 = DAT_08006844 & *puVar2;
      if (iVar3 != 0) {
        *error_page = address;
        break;
      }
    }
  }
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return iVar3;
}


/* @080067a2 boot_eeprom_unlock OK */

int __stdcall_softfp boot_eeprom_unlock(void)

{
  int *piVar1;
  
  piVar1 = DAT_08006840;
  if (*DAT_08006840 << 0x1f < 0) {
    DAT_08006840[2] = DAT_08006848;
    piVar1[2] = DAT_08006878;
    return 0;
  }
  return 1;
}


/* @080067ba boot_eeprom_lock OK */

int __stdcall_softfp boot_eeprom_lock(void)

{
  *DAT_08006840 = *DAT_08006840 | 1;
  return 0;
}


/* @080067c8 boot_eeprom_erase_word OK */

int __stdcall_softfp boot_eeprom_erase_word(uint *addr)

{
  uint timeout;
  int iVar1;
  
  timeout = DAT_0800683c;
  iVar1 = boot_flash_wait_operation(DAT_0800683c);
  if (iVar1 == 0) {
    *(undefined4 *)(DAT_08006874 + 0x14) = 0;
    *addr = 0;
    iVar1 = boot_flash_wait_operation(timeout);
  }
  return iVar1;
}


/* @080067e8 boot_eeprom_program OK */

int __stdcall_softfp boot_eeprom_program(uint operation,uint *address,uint value)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_08006838;
  if (*(int *)(DAT_08006838 + 0x10) == 1) {
    return 2;
  }
  *(undefined4 *)(DAT_08006838 + 0x10) = 1;
  iVar2 = boot_flash_wait_operation(DAT_0800687c);
  if (iVar2 == 0) {
    *(undefined4 *)(iVar1 + 0x14) = 0;
    if (operation == 2) {
      *address = value;
    }
    else if (operation == 1) {
      *(short *)address = (short)value;
    }
    else if (operation == 0) {
      *(char *)address = (char)value;
    }
    else {
      iVar2 = 1;
    }
    if (iVar2 == 0) {
      iVar2 = boot_flash_wait_operation(DAT_0800687c);
    }
  }
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return iVar2;
}


/* @0800684c boot_flash_begin_page_erase OK */

void __stdcall_softfp boot_flash_begin_page_erase(uint address)

{
  uint *puVar1;
  
  *(undefined4 *)(DAT_08006874 + 0x14) = 0;
  puVar1 = DAT_08006880;
  *DAT_08006880 = (uint)DAT_08006880 >> 0x15 | *DAT_08006880;
  *puVar1 = *puVar1 | 8;
  *(undefined4 *)(address & 0xffffff80) = 0;
  return;
}


/* @08006884 boot_delay_ticks OK */

void __stdcall_softfp boot_delay_ticks(uint ticks)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = boot_get_ticks();
  do {
    uVar2 = boot_get_ticks();
  } while (uVar2 - uVar1 < ticks);
  return;
}


/* @0800689c boot_flash_program_unlock OK */

int __stdcall_softfp boot_flash_program_unlock(void)

{
  int *piVar1;
  
  piVar1 = DAT_080069e8;
  if (*DAT_080069e8 << 0x1e < 0) {
    if (*DAT_080069e8 << 0x1f < 0) {
      DAT_080069e8[2] = DAT_080069ec;
      piVar1[2] = DAT_080069f0;
    }
    piVar1[3] = DAT_080069f4;
    piVar1[3] = DAT_080069f8;
    return 0;
  }
  return 1;
}


/* @080068c2 boot_flash_program_lock OK */

int __stdcall_softfp boot_flash_program_lock(void)

{
  *DAT_080069e8 = *DAT_080069e8 | 2;
  return 0;
}


/* @080068d0 boot_flash_wait_operation OK */

int __stdcall_softfp boot_flash_wait_operation(uint timeout)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = boot_get_ticks();
  while (puVar1 = DAT_08006a00, (int)(*DAT_08006a00 << 0x1f) < 0) {
    if ((timeout != 0xffffffff) &&
       ((timeout == 0 || (uVar3 = boot_get_ticks(), timeout < uVar3 - uVar2)))) {
      return 3;
    }
  }
  if ((*DAT_08006a00 & 2) != 0) {
    *DAT_08006a00 = 2;
  }
  if (((((-1 < (int)(*puVar1 << 0x17)) && (-1 < (int)(*puVar1 << 0x16))) &&
       (-1 < (int)(*puVar1 << 0x15))) &&
      ((-1 < (int)(*puVar1 << 0x14) && (-1 < (int)(*puVar1 << 0x12))))) &&
     ((-1 < (int)(*puVar1 << 0xe) && (-1 < (int)(*puVar1 << 0xf))))) {
    return 0;
  }
  boot_flash_collect_errors();
  return 1;
}


/* @0800693e boot_flash_collect_errors OK */

void __stdcall_softfp boot_flash_collect_errors(void)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = DAT_08006a00;
  iVar1 = DAT_080069fc;
  uVar3 = 0;
  if ((*DAT_08006a00 & 0x100) != 0) {
    *(uint *)(DAT_080069fc + 0x14) = *(uint *)(DAT_080069fc + 0x14) | 2;
    uVar3 = 0x100;
  }
  if ((*puVar2 & (uint)puVar2 >> 0x15) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 1;
    uVar3 = (uint)puVar2 >> 0x15 | uVar3;
  }
  if ((*puVar2 & (uint)puVar2 >> 0x14) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 8;
    uVar3 = (uint)puVar2 >> 0x14 | uVar3;
  }
  uVar4 = (uint)puVar2 >> 0x13;
  if ((*puVar2 & uVar4) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 4;
    uVar3 = uVar4 | uVar3;
  }
  if ((*puVar2 & uVar4 << 2) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x10;
    uVar3 = uVar4 << 2 | uVar3;
  }
  if ((int)(*puVar2 << 0xe) < 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x20;
    uVar3 = uVar3 | 0x20;
  }
  if ((*puVar2 & 0x10000) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x40;
    uVar3 = uVar3 | 0x10000;
  }
  *puVar2 = uVar3;
  return;
}


/* @08006a04 boot_system_reset WARN */

void __stdcall_softfp boot_system_reset(void)

{
  DataSynchronizationBarrier(0xf);
  *DAT_08006b54 = DAT_08006b50;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08006a16 boot_main WARN */

void __stdcall_softfp boot_main(void)

{
  uint *puVar1;
  int *piVar2;
  uint *puVar3;
  int iVar4;
  
  if ((*DAT_08006b58 & 0x1ff) != 0) {
    disableIRQinterrupts();
                    /* WARNING: Subroutine does not return */
    boot_system_reset();
  }
  boot_platform_init();
  boot_clock_setup();
  boot_gpio_setup();
  boot_crc_clock_disable();
  boot_lcd_init();
  boot_show_BLDR_and_init_image_info();
  boot_lcd_request_update();
  boot_verify_image_crc_and_stack(0);
  puVar1 = DAT_08006b5c;
  *DAT_08006b5c = *DAT_08006b5c | 0x80;
  iVar4 = boot_gpio_read_mask(DAT_08006b60,1);
  *puVar1 = *puVar1 & 0xffffff7f;
  if (((iVar4 != 1) && (iVar4 = boot_request_pending(), iVar4 == 0)) &&
     (iVar4 = boot_verify_image_crc_and_stack(1), iVar4 == 1)) {
    boot_lcd_blank();
    boot_lcd_request_update();
    boot_delay_ticks(100);
    boot_transfer_to_application();
  }
  boot_clear_request();
  boot_init_connection_events();
  boot_event_configure_mask(0x10);
  piVar2 = DAT_08006b64;
  *DAT_08006b64 = 0;
  puVar3 = DAT_08006b68;
  do {
    if (*piVar2 == 0) {
      iVar4 = boot_event_test_and_clear(0x10);
      if ((iVar4 == 1) || (iVar4 = boot_read_connection_flag(), iVar4 == 1)) {
        boot_delay_ticks(100);
        boot_event_configure_mask(0x20);
        boot_delay_ticks(10);
        iVar4 = boot_event_test_and_clear(0x20);
        if ((iVar4 == 0) && (iVar4 = boot_read_connection_flag(), iVar4 == 1)) {
          *piVar2 = 1;
          boot_enable_connection_event_and_usb();
        }
        else {
          boot_event_configure_mask(0x10);
        }
      }
    }
    else {
      iVar4 = boot_event_test_and_clear(0x20);
      if ((iVar4 == 1) || (iVar4 = boot_read_connection_flag(), iVar4 == 0)) {
        disableIRQinterrupts();
                    /* WARNING: Subroutine does not return */
        boot_system_reset();
      }
    }
    boot_lcd_request_update();
    if (*piVar2 == 0) {
      puVar1[3] = puVar1[3] | 0x10000000;
      *puVar3 = DAT_08006b6c & *puVar3 | 0x800;
      boot_enter_deep_sleep(1,1);
      puVar1[3] = puVar1[3] | 0x10000000;
      *puVar3 = *puVar3 | 0x1800;
    }
  } while( true );
}


/* @08006b70 boot_enable_connection_event_and_usb OK */

void __stdcall_softfp boot_enable_connection_event_and_usb(void)

{
  boot_event_configure_mask(0x20);
  boot_usb_start_session_if_connected();
  return;
}


/* @08006cb8 boot_usb_descriptor_device OK */

byte * __stdcall_softfp boot_usb_descriptor_device(int speed,ushort *length)

{
  byte *pbVar1;
  
  *length = 0x12;
  pbVar1 = DAT_08006d68;
  DAT_08006d68[10] = 3;
  pbVar1[0xb] = 0x10;
  return pbVar1;
}


/* @08006cc8 boot_usb_descriptor_language OK */

byte * __stdcall_softfp boot_usb_descriptor_language(int speed,ushort *length)

{
  *length = 4;
  return DAT_08006d6c;
}


/* @08006cd0 boot_usb_descriptor_product OK */

byte * __stdcall_softfp boot_usb_descriptor_product(int speed,ushort *length)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08006d70;
  if (speed == 0) {
    boot_usb_make_string_descriptor(s_LIBERO_08006d78,DAT_08006d70,length);
  }
  else {
    boot_usb_make_string_descriptor(s_LIBERO_08006d78,DAT_08006d70,length);
  }
  return pbVar1;
}


/* @08006cf4 boot_usb_descriptor_manufacturer OK */

byte * __stdcall_softfp boot_usb_descriptor_manufacturer(int speed,ushort *length)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08006d70;
  boot_usb_make_string_descriptor(s_ELPRO_BUCHS_AG_08006d80,DAT_08006d70,length);
  return pbVar1;
}


/* @08006d06 boot_usb_descriptor_serial OK */

byte * __stdcall_softfp boot_usb_descriptor_serial(int speed,ushort *length)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08006d70;
  if (speed == 0) {
    boot_usb_make_string_descriptor(&DAT_08006d74,DAT_08006d70,length);
  }
  else {
    boot_usb_make_string_descriptor(&DAT_08006d74,DAT_08006d70,length);
  }
  return pbVar1;
}


/* @08006d26 boot_usb_descriptor_configuration OK */

byte * __stdcall_softfp boot_usb_descriptor_configuration(int speed,ushort *length)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08006d70;
  if (speed == 0) {
    boot_usb_make_string_descriptor(&DAT_08006d74,DAT_08006d70,length);
  }
  else {
    boot_usb_make_string_descriptor(&DAT_08006d74,DAT_08006d70,length);
  }
  return pbVar1;
}


/* @08006d46 boot_usb_descriptor_interface OK */

byte * __stdcall_softfp boot_usb_descriptor_interface(int speed,ushort *length)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08006d70;
  if (speed == 0) {
    boot_usb_make_string_descriptor(&DAT_08006d74,DAT_08006d70,length);
  }
  else {
    boot_usb_make_string_descriptor(&DAT_08006d74,DAT_08006d70,length);
  }
  return pbVar1;
}


/* @08006d90 boot_HardFault_handler OK */

void __stdcall_softfp boot_HardFault_handler(void)

{
  undefined4 *puVar1;
  int iVar2;
  uint stacked_pc;
  
  puVar1 = DAT_08006e2c;
  iVar2 = getMainStackPointer();
  stacked_pc = *(uint *)(iVar2 + 0x18);
  disableIRQinterrupts();
  *DAT_08006e2c = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[5] = DAT_08006e30;
  boot_lcd_show_fault_pc_bits(stacked_pc);
  do {
    boot_enter_deep_sleep(1,1);
  } while( true );
}


/* @08006db8 boot_SysTick_handler OK */

void __stdcall_softfp boot_SysTick_handler(void)

{
  boot_increment_tick();
  return;
}


/* @08006dc0 boot_EXTI0_1_handler OK */

void __stdcall_softfp boot_EXTI0_1_handler(void)

{
  if ((*DAT_08006e34 & 1) != 0) {
    *DAT_08006e34 = 1;
  }
  return;
}


/* @08006dce boot_PVD_handler OK */

void __stdcall_softfp boot_PVD_handler(void)

{
  if ((*DAT_08006e34 & 0x10000) != 0) {
    *DAT_08006e34 = 0x10000;
  }
  return;
}


/* @08006dde boot_RTC_handler OK */

void __stdcall_softfp boot_RTC_handler(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08006e34;
  if ((*DAT_08006e34 & 0x20000) != 0) {
    *DAT_08006e34 = 0x20000;
  }
  if ((*puVar1 & 0x80000) != 0) {
    *puVar1 = 0x80000;
  }
  if ((*puVar1 & 0x100000) != 0) {
    *puVar1 = 0x100000;
  }
  return;
}


/* @08006e02 boot_LPTIM1_empty OK */

void __stdcall_softfp boot_LPTIM1_empty(void)

{
  return;
}


/* @08006e04 boot_USB_handler OK */

void __stdcall_softfp boot_USB_handler(void)

{
  boot_usb_pcd_irq(DAT_08006e38);
  boot_usb_shutdown_if_disconnected();
  return;
}


/* @08006e12 boot_ADC1_COMP_handler OK */

void __stdcall_softfp boot_ADC1_COMP_handler(void)

{
  if ((*DAT_08006e34 & 0x200000) == 0) {
    return;
  }
  *DAT_08006e34 = 0x200000;
  boot_handle_connection_change();
  return;
}


/* @08006e3c boot_increment_tick OK */

void __stdcall_softfp boot_increment_tick(void)

{
  *DAT_08006e48 = *DAT_08006e48 + 1;
  return;
}


/* @08006e4c boot_clock_reset_and_vtor OK */

void __stdcall_softfp boot_clock_reset_and_vtor(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08006e8c;
  *DAT_08006e8c = (uint)DAT_08006e8c >> 0x16 | *DAT_08006e8c;
  puVar1[3] = DAT_08006e90 & puVar1[3];
  *puVar1 = DAT_08006e94 & *puVar1;
  puVar1[2] = puVar1[2] & 0xfffffffe;
  *puVar1 = DAT_08006e98 & *puVar1;
  puVar1[3] = DAT_08006e9c & puVar1[3];
  puVar1[4] = 0;
  *DAT_08006ea4 = DAT_08006ea0;
  return;
}


/* @08006f2e boot_TIM2_trap WARN */

void __stdcall_softfp boot_TIM2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08006f30 boot_usb_storage_init OK */

int __stdcall_softfp boot_usb_storage_init(byte lun)

{
  boot_usb_init_media();
  return 0;
}


/* @08006f3a boot_usb_storage_capacity OK */

int __stdcall_softfp boot_usb_storage_capacity(byte lun,uint *blocks,ushort *size)

{
  *blocks = *DAT_08006f4c;
  *size = (ushort)*DAT_08006f50;
  return 0;
}


/* @08006f54 boot_usb_storage_ready OK */

int __stdcall_softfp boot_usb_storage_ready(byte lun)

{
  return 0;
}


/* @08006f58 boot_usb_storage_write_protected OK */

int __stdcall_softfp boot_usb_storage_write_protected(byte lun)

{
  return 0;
}


/* @08006f5c boot_usb_storage_read OK */

int __stdcall_softfp boot_usb_storage_read(byte lun,byte *data,uint block,ushort count)

{
  boot_usb_read_blocks(data,block,count);
  return 0;
}


/* @08006f6c boot_usb_storage_write OK */

int __stdcall_softfp boot_usb_storage_write(byte lun,byte *data,uint block,ushort count)

{
  boot_usb_write_blocks(data,block,count);
  return 0;
}


/* @08006f7c boot_usb_storage_max_lun OK */

int __stdcall_softfp boot_usb_storage_max_lun(void)

{
  return 0;
}


/* @08006fc0 boot_zero_ram_ranges OK */

uint * __stdcall_softfp boot_zero_ram_ranges(uint *table)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  int unaff_r9;
  
  while( true ) {
    uVar4 = *table;
    if (uVar4 == 0) break;
    puVar1 = (undefined4 *)table[1];
    table = table + 2;
    if (((uint)puVar1 & 1) != 0) {
      puVar1 = (undefined4 *)((int)puVar1 + unaff_r9 + -1);
    }
    do {
      uVar3 = uVar4;
      puVar2 = puVar1;
      *puVar2 = 0;
      puVar1 = puVar2 + 1;
      uVar4 = uVar3 - 4;
    } while (3 < uVar4);
    if ((int)(uVar3 * 0x40000000) < 0) {
      *(undefined2 *)puVar1 = 0;
      puVar1 = (undefined4 *)((int)puVar2 + 6);
    }
    if ((uVar4 & 1) != 0) {
      *(undefined1 *)puVar1 = 0;
    }
  }
  return table + 1;
}


/* @08006ffc boot_copy_ram_ranges OK */

uint * __stdcall_softfp boot_copy_ram_ranges(uint *table)

{
  uint *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int unaff_r9;
  
  while( true ) {
    uVar2 = *table;
    puVar1 = table + 1;
    if (uVar2 == 0) break;
    puVar3 = (undefined4 *)((int)puVar1 + *puVar1);
    puVar4 = (undefined4 *)table[2];
    table = table + 3;
    if (((uint)puVar4 & 1) != 0) {
      puVar4 = (undefined4 *)((int)puVar4 + unaff_r9 + -1);
    }
    do {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
      uVar2 = uVar2 - 4;
    } while (uVar2 != 0);
  }
  return puVar1;
}


/* @0800702c boot_init_ram_sections OK */

void __stdcall_softfp boot_init_ram_sections(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_08007050 + DAT_08007050);
  for (piVar1 = (int *)((int)&DAT_0800704c + DAT_0800704c); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}


/* @0800709c boot_runtime_start OK */

void __stdcall_softfp boot_runtime_start(void)

{
  int iVar1;
  
  iVar1 = boot_should_init_ram();
  if (iVar1 != 0) {
    boot_init_ram_sections();
  }
  boot_main();
  boot_runtime_exit();
  return;
}


/* @080070ba boot_should_init_ram OK */

int __stdcall_softfp boot_should_init_ram(void)

{
  return 1;
}


/* @080070be boot_runtime_exit OK */

void __stdcall_softfp boot_runtime_exit(void)

{
  boot_runtime_exit_loop();
  return;
}


/* @080070c6 boot_TIM3_trap WARN */

void __stdcall_softfp boot_TIM3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080070c8 boot_runtime_exit_loop OK */

void __stdcall_softfp boot_runtime_exit_loop(void)

{
  do {
    boot_semihost_exit();
  } while( true );
}


/* @080070d2 boot_TIM6_DAC_trap WARN */

void __stdcall_softfp boot_TIM6_DAC_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080070d4 boot_setup_psp OK */

void __stdcall_softfp boot_setup_psp(void)

{
  bool bVar1;
  dword dStack_8;
  dword dStack_4;
  
  dStack_4 = DWORD_080070ec;
  dStack_8 = DWORD_080070ec;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(&dStack_8);
  }
  boot_runtime_start();
  return;
}


/* @080070f0 boot_Reset OK */

void __stdcall_softfp boot_Reset(void)

{
  boot_clock_reset_and_vtor();
  boot_setup_psp();
  return;
}


/* @08007118 boot_TIM7_trap WARN */

void __stdcall_softfp boot_TIM7_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0800711a boot_TIM21_trap WARN */

void __stdcall_softfp boot_TIM21_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0800711c boot_I2C3_trap WARN */

void __stdcall_softfp boot_I2C3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0800711e boot_TIM22_trap WARN */

void __stdcall_softfp boot_TIM22_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08007120 boot_I2C1_trap WARN */

void __stdcall_softfp boot_I2C1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08007122 boot_I2C2_trap WARN */

void __stdcall_softfp boot_I2C2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08007124 boot_SPI1_trap WARN */

void __stdcall_softfp boot_SPI1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08007126 boot_SPI2_trap WARN */

void __stdcall_softfp boot_SPI2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08007128 boot_USART1_trap WARN */

void __stdcall_softfp boot_USART1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0800712a boot_USART2_trap WARN */

void __stdcall_softfp boot_USART2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0800712c boot_LPUART1_shared_trap WARN */

void __stdcall_softfp boot_LPUART1_shared_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0800712e boot_LCD_trap WARN */

void __stdcall_softfp boot_LCD_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08007130 boot_ram_program_16_words OK */

int __stdcall_softfp boot_ram_program_16_words(uint *dst,uint *src)

{
  dword timeout;
  dword dVar1;
  int iVar2;
  uint uVar3;
  
  timeout = DWORD_08007288;
  iVar2 = boot_ram_wait_flash(DWORD_08007288);
  dVar1 = DWORD_0800728c;
  if (iVar2 == 0) {
    *(dword *)DWORD_0800728c = DWORD_0800728c >> 0x14 | *(uint *)DWORD_0800728c;
    *(uint *)dVar1 = *(uint *)dVar1 | 8;
    disableIRQinterrupts();
    for (uVar3 = 0; uVar3 < 0x10; uVar3 = uVar3 + 1) {
      *dst = *src;
      src = src + 1;
    }
    enableIRQinterrupts();
    iVar2 = boot_ram_wait_flash(timeout);
    *(uint *)dVar1 = *(uint *)dVar1 & 0xfffffff7;
    *(dword *)dVar1 = DWORD_08007290 & *(uint *)dVar1;
  }
  return iVar2;
}


/* @08007184 boot_ram_collect_flash_errors OK */

void __stdcall_softfp boot_ram_collect_flash_errors(void)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = DAT_08007298;
  iVar1 = DAT_08007294;
  uVar3 = 0;
  if ((*DAT_08007298 & 0x100) != 0) {
    *(uint *)(DAT_08007294 + 0x14) = *(uint *)(DAT_08007294 + 0x14) | 2;
    uVar3 = 0x100;
  }
  if ((*puVar2 & (uint)puVar2 >> 0x15) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 1;
    uVar3 = (uint)puVar2 >> 0x15 | uVar3;
  }
  if ((*puVar2 & (uint)puVar2 >> 0x14) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 8;
    uVar3 = (uint)puVar2 >> 0x14 | uVar3;
  }
  uVar4 = (uint)puVar2 >> 0x13;
  if ((*puVar2 & uVar4) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 4;
    uVar3 = uVar4 | uVar3;
  }
  if ((*puVar2 & uVar4 << 2) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x10;
    uVar3 = uVar4 << 2 | uVar3;
  }
  if ((int)(*puVar2 << 0xe) < 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x20;
    uVar3 = uVar3 | 0x20;
  }
  if ((*puVar2 & 0x10000) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x40;
    uVar3 = uVar3 | 0x10000;
  }
  *puVar2 = uVar3;
  return;
}


/* @0800722c boot_ram_wait_flash OK */

int __stdcall_softfp boot_ram_wait_flash(uint timeout)

{
  uint *puVar1;
  
  puVar1 = DAT_08007298;
  for (; ((int)(*DAT_08007298 << 0x1f) < 0 && (timeout != 0)); timeout = timeout - 1) {
  }
  if (timeout == 0) {
    return 3;
  }
  if ((*DAT_08007298 & 2) != 0) {
    *DAT_08007298 = 2;
  }
  if ((((-1 < (int)(*puVar1 << 0x17)) && (-1 < (int)(*puVar1 << 0x16))) &&
      (-1 < (int)(*puVar1 << 0x15))) &&
     (((-1 < (int)(*puVar1 << 0x14) && (-1 < (int)(*puVar1 << 0x12))) &&
      ((-1 < (int)(*puVar1 << 0xe) && (-1 < (int)(*puVar1 << 0xf))))))) {
    return 0;
  }
  boot_ram_collect_flash_errors();
  return 1;
}


/* @080180c0 pdf_empty_hook OK */

void __stdcall_softfp pdf_empty_hook(void)

{
  return;
}


/* @080180c2 pdf_init_page_geometry OK */

void __stdcall_softfp pdf_init_page_geometry(uint *size_out,uint mode)

{
  float fVar1;
  float *pfVar2;
  float fVar3;
  float fVar4;
  uint uVar5;
  float x;
  uint local_20;
  uint local_1c;
  uint *local_18;
  
  local_20 = mode;
  mem_fill_aligned(&local_20,8,0);
  fVar3 = DAT_08018140;
  pfVar2 = DAT_0801813c;
  fVar1 = DAT_08018138;
  if (mode == 1) {
    *DAT_0801813c = DAT_08018140;
    pfVar2[1] = fVar1;
  }
  else {
    *DAT_0801813c = DAT_08018138;
    pfVar2[1] = fVar3;
  }
  local_18 = size_out;
  fVar3 = f32_add(pfVar2[1],DAT_08018144);
  pfVar2[2] = fVar3;
  fVar3 = DAT_08018148;
  x = *pfVar2;
  fVar4 = f32_add(x,DAT_0801814c);
  fVar4 = f32_add(fVar3,fVar4);
  pfVar2[3] = fVar4;
  fVar3 = f32_add(x,fVar3);
  pfVar2[4] = fVar3;
  pfVar2[5] = DAT_08018184;
  pfVar2[6] = fVar1;
  pfVar2[7] = 0.0;
  pfVar2[8] = fVar3;
  local_1c = f32_trunc_u32_sat(x);
  uVar5 = f32_trunc_u32_sat(pfVar2[1]);
  *local_18 = uVar5;
  local_18[1] = local_1c;
  return;
}


/* @08018150 pdf_draw_conditional_alarm_stamp OK */

void __stdcall_softfp pdf_draw_conditional_alarm_stamp(void)

{
  if (((*(int *)(DAT_0801834c[0x15] + 0xc) != 0) || (*(int *)(DAT_0801834c[0x15] + 0x10) != 0)) &&
     (*DAT_0801834c == 1)) {
    if (DAT_0801834c[1] == 1) {
      pdf_draw_alarm_stamp(*(float *)(DAT_0801839c + 0x10),*(float *)(DAT_0801839c + 8),1);
      return;
    }
    pdf_draw_alarm_stamp(*(float *)(DAT_0801839c + 0x10),*(float *)(DAT_0801839c + 8),0);
  }
  return;
}


/* @08018188 pdf_render_report_number OK */

void __stdcall_softfp pdf_render_report_number(void)

{
  char *dst;
  int iVar1;
  float y;
  float fVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  iVar1 = DAT_0801839c;
  y = f32_add(-8.0,*(float *)(DAT_0801839c + 8));
  fVar2 = f32_add(-2.0,y);
  fVar2 = f32_add(fVar2,DAT_080183a0);
  *(float *)(iVar1 + 0x18) = fVar2;
  pdf_begin_text(*(float *)(iVar1 + 0x14),y,0,8);
  dst = DAT_08018234;
  uVar3 = string_append_limited(DAT_080183a4,DAT_08018234,0,0x50);
  format_to_string((char *)(iVar1 + 0x24),DAT_080183ac,*(undefined4 *)(*DAT_080183a8 + 0x118));
  uVar4 = string_append_limited((char *)(iVar1 + 0x24),dst,uVar3,0x7f);
  pdf_format_filename(0,(char *)(iVar1 + 0x24));
  uVar5 = string_append_limited((char *)(iVar1 + 0x24),dst,uVar3 + uVar4,0x7f);
  uVar5 = uVar3 + uVar4 + uVar5;
  uVar3 = string_append_limited((char *)BYTE_ARRAY_080183b0,dst,uVar5,1);
  pdf_show_text(1,dst,uVar5 + uVar3);
  pdf_end_text(0);
  pdf_draw_line(0.5,*(float *)(iVar1 + 0x14),fVar2,*(float *)(iVar1 + 0x20),fVar2);
  return;
}


/* @08018238 pdf_render_page_count OK */

void __stdcall_softfp pdf_render_page_count(uint page,uint total)

{
  float *pfVar1;
  int iVar2;
  float y;
  int *piVar3;
  uint uVar4;
  float fVar5;
  char *pcVar6;
  uint uVar7;
  
  pfVar1 = DAT_0801839c;
  DAT_0801839c[7] = DAT_08018540;
  iVar2 = DAT_080183b4;
  pdf_draw_text(1,pfVar1[5],DAT_080183b8,0,8,(char *)(DAT_080183b4 + 0x3bc),0x50);
  uVar4 = string_append_limited((char *)(iVar2 + DAT_080183c0),DAT_080183bc,0,0xf);
  format_to_string((char *)(pfVar1 + 9),DAT_080183c4,page,total);
  string_append_limited((char *)(pfVar1 + 9),DAT_080183bc,uVar4,0x7f);
  piVar3 = DAT_080183c8;
  y = DAT_080183b8;
  fVar5 = DAT_080183cc;
  if ((((*DAT_080183c8 != 1) && (fVar5 = DAT_080183d0, DAT_080183c8[1] != 1)) &&
      (fVar5 = DAT_080183d4, DAT_080183c8[2] != 1)) && (fVar5 = DAT_080183dc, DAT_080183c8[3] == 1))
  {
    fVar5 = DAT_080183d8;
  }
  uVar7 = 0xff;
  uVar4 = 8;
  pcVar6 = DAT_080183bc;
  fVar5 = f32_sub(*pfVar1,fVar5);
  fVar5 = f32_mul(fVar5,0.5);
  pdf_draw_text(1,fVar5,y,0,uVar4,pcVar6,uVar7);
  fVar5 = DAT_08018544;
  if (((*piVar3 != 1) && (fVar5 = DAT_08018548, piVar3[1] != 1)) &&
     ((fVar5 = DAT_0801854c, piVar3[2] != 1 && (fVar5 = DAT_08018554, piVar3[3] == 1)))) {
    fVar5 = DAT_08018550;
  }
  uVar7 = 0x14;
  pcVar6 = (char *)(iVar2 + DAT_08018558);
  uVar4 = 8;
  fVar5 = f32_sub(pfVar1[4],fVar5);
  pdf_draw_text(1,fVar5,y,0,uVar4,pcVar6,uVar7);
  pdf_draw_line(0.5,pfVar1[5],DAT_08018540,pfVar1[4],DAT_08018540);
  return;
}


/* @08018350 pdf_draw_heading OK */

void __stdcall_softfp pdf_draw_heading(uint size,char *text,uint limit)

{
  int iVar1;
  float fVar2;
  float fVar3;
  
  iVar1 = DAT_0801839c;
  fVar2 = u32_to_f32(size);
  fVar2 = f32_sub(*(float *)(iVar1 + 0x18),fVar2);
  fVar2 = f32_add(fVar2,DAT_0801855c);
  fVar3 = f32_add(DAT_08018560,fVar2);
  fVar3 = f32_add(DAT_08018564,fVar3);
  *(float *)(iVar1 + 0x18) = fVar3;
  pdf_begin_text(*(float *)(iVar1 + 0x14),fVar2,1,size);
  pdf_show_text(1,text,limit);
  pdf_end_text(1);
  return;
}


/* @080183e0 pdf_render_info_fields OK */

void __stdcall_softfp pdf_render_info_fields(void)

{
  int iVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  iVar1 = DAT_08018568;
  fVar3 = f32_add(DAT_0801856c,*(float *)(DAT_08018568 + 0x18));
  fVar4 = f32_add(-2.0,fVar3);
  fVar4 = f32_add(fVar4,DAT_08018570);
  fVar5 = f32_add(DAT_08018574,fVar4);
  fVar5 = f32_add(fVar5,DAT_0801855c);
  *(float *)(iVar1 + 0x18) = fVar5;
  iVar2 = DAT_08018578;
  pdf_draw_text(1,*(float *)(iVar1 + 0x14),fVar3,1,9,(char *)(DAT_08018578 + DAT_0801857c),0x28);
  pdf_draw_line(0.5,*(float *)(iVar1 + 0x14),fVar4,*(float *)(iVar1 + 0x10),fVar4);
  fVar3 = f32_add(DAT_08018580,fVar4);
  fVar3 = f32_add(fVar3,2.0);
  if (*DAT_08018584 == 1) {
    pdf_info_cell(0,fVar3,(char *)(iVar2 + DAT_08018588),0xf);
    pdf_info_cell(1,fVar3,(char *)(iVar2 + DAT_0801858c),0x19);
    pdf_info_cell(2,fVar3,(char *)(iVar2 + DAT_08018590),0xf);
    pdf_info_cell(3,fVar3,(char *)(iVar2 + DAT_08018594),0x19);
    pdf_info_cell(4,fVar3,(char *)(iVar2 + 0x4a0),0xf);
    pdf_info_cell(5,fVar3,(char *)(iVar2 + 0x4b0),0x19);
    pdf_info_cell(6,fVar3,(char *)(iVar2 + DAT_08018598),0xf);
    pdf_info_cell(7,fVar3,(char *)(iVar2 + DAT_0801859c),0x19);
  }
  else {
    pdf_info_line(0,fVar3,(char *)(iVar2 + DAT_080185a0),0x50);
    pdf_info_line(1,fVar3,(char *)(iVar2 + DAT_080185a4),0x50);
  }
  pdf_info_line(2,fVar3,(char *)(iVar2 + DAT_080185a8),0x50);
  pdf_info_line(3,fVar3,(char *)(iVar2 + DAT_080185ac),0x50);
  pdf_info_line(4,fVar3,(char *)(iVar2 + 0x638),0x50);
  pdf_info_line(5,fVar3,(char *)(iVar2 + DAT_080185b0),0x50);
  pdf_info_line(6,fVar3,(char *)(iVar2 + DAT_080185b4),0x50);
  pdf_info_line(7,fVar3,(char *)(iVar2 + DAT_080185b8),0x50);
  return;
}


/* @080185bc pdf_render_device_details OK */

void __stdcall_softfp pdf_render_device_details(void)

{
  int iVar1;
  int iVar2;
  char *text;
  float fVar3;
  float fVar4;
  uint uVar5;
  float fVar6;
  uint uVar7;
  uint uVar8;
  undefined4 uVar9;
  ulonglong uVar10;
  uint *puVar11;
  
  iVar1 = DAT_08018910;
  fVar3 = f32_add(DAT_08018914,*(float *)(DAT_08018910 + 0x18));
  fVar4 = f32_add(-2.0,fVar3);
  fVar4 = f32_add(fVar4,DAT_08018918);
  iVar2 = DAT_0801891c;
  uVar5 = string_length((char *)(DAT_0801891c + DAT_08018920));
  fVar6 = f32_add(DAT_08018924,fVar4);
  fVar6 = f32_add(DAT_08018928,fVar6);
  *(float *)(iVar1 + 0x18) = fVar6;
  pdf_draw_text(1,*(float *)(iVar1 + 0x14),fVar3,1,9,(char *)(iVar2 + DAT_0801892c),0x28);
  pdf_draw_line(0.5,*(float *)(iVar1 + 0x14),fVar4,*(float *)(iVar1 + 0x10),fVar4);
  fVar3 = f32_add(DAT_08018930,fVar4);
  fVar3 = f32_add(fVar3,2.0);
  pdf_table_cell(1,0,0,fVar3,(char *)(iVar2 + DAT_08018934),10);
  text = DAT_08018938;
  format_to_string(DAT_08018938,DAT_080189d8,DAT_08018940,DAT_080189d4,DAT_0801893c);
  pdf_table_cell(0,0,1,fVar3,text,0);
  pdf_table_cell(1,0,4,fVar3,(char *)(iVar2 + 0x7b0),0x14);
  uVar7 = DAT_080189dc[3];
  puVar11 = DAT_080189dc;
  uVar10 = unsigned_divmod(uVar7,1000);
  uVar9 = (undefined4)(uVar10 >> 0x20);
  uVar10 = unsigned_divmod(uVar7,1000);
  format_to_string(text,DAT_080189e0,puVar11[2],(int)uVar10,uVar9);
  pdf_table_cell(0,0,5,fVar3,text,0);
  pdf_table_cell(1,0,8,fVar3,(char *)(iVar2 + DAT_080189e4),0x19);
  time_format_duration(DAT_080189e8[6],text);
  pdf_table_cell(1,0,9,fVar3,text,0xff);
  pdf_table_cell(1,0,0xc,fVar3,(char *)(iVar2 + DAT_080189ec),0x14);
  uVar8 = string_append_limited((char *)(iVar2 + DAT_08018a9c),text,0,5);
  uVar7 = string_append_limited((char *)BYTE_ARRAY_08018aa0,text,uVar8,1);
  uVar8 = uVar8 + uVar7;
  time_format_offset(1,*DAT_080189e8,(char *)(iVar1 + 0x24));
  string_append_limited((char *)(iVar1 + 0x24),text,uVar8,0x7f);
  pdf_table_cell(1,0,0xd,fVar3,text,0xff);
  pdf_table_cell(1,0,2,fVar3,(char *)(iVar2 + DAT_08018aa4),0x14);
  if ((*(int *)(iVar2 + 0x2f4) == 0) && (*(int *)(DAT_080189e8[7] + 0x108) == 2)) {
    pdf_table_cell(1,0,3,fVar3,(char *)(iVar2 + DAT_08018aa8),0x19);
  }
  else if (*(int *)(iVar2 + 600) == 1) {
    pdf_table_cell(1,0,3,fVar3,(char *)(iVar2 + DAT_08018aac),0x14);
  }
  else {
    pdf_table_cell(1,0,3,fVar3,(char *)(iVar2 + DAT_08018ab0),0x14);
  }
  pdf_table_cell(1,0,6,fVar3,(char *)(iVar2 + DAT_08018ab4),0x14);
  if ((*(int *)(iVar2 + 0x2f4) == 0) && (*(int *)(DAT_080189e8[7] + 0x108) == 2)) {
    pdf_table_cell(1,0,7,fVar3,(char *)(iVar2 + DAT_08018ab8),0x14);
  }
  else {
    time_format_calendar(DAT_080189e8[2],*DAT_080189e8,(char *)(iVar1 + 0x24));
    uVar8 = string_append_limited((char *)(iVar1 + 0x24),text,0,0x7f);
    uVar7 = string_append_limited((char *)BYTE_ARRAY_08018aa0,text,uVar8,1);
    uVar8 = uVar8 + uVar7;
    time_format_clock(DAT_080189e8[2],*DAT_080189e8,(char *)(iVar1 + 0x24));
    string_append_limited((char *)(iVar1 + 0x24),text,uVar8,0x7f);
    pdf_table_cell(1,0,7,fVar3,text,0xff);
  }
  pdf_table_cell(1,0,10,fVar3,(char *)(iVar2 + DAT_08018abc),0x19);
  if ((*(int *)(iVar2 + 0x2f4) == 0) && (*(int *)(DAT_080189e8[7] + 0x108) == 2)) {
    time_format_duration(DAT_080189e8[5],(char *)(iVar1 + 0x24));
    if (DAT_080189e8[5] != 0) {
      uVar7 = string_append_limited((char *)(iVar2 + DAT_08018ac0),text,0,0x14);
      uVar8 = string_append_limited((char *)BYTE_ARRAY_08018aa0,text,uVar7,1);
      string_append_limited((char *)(iVar1 + 0x24),text,uVar7 + uVar8,0x7f);
      goto LAB_08018992;
    }
  }
  else if (DAT_080189e8[3] != 0) {
    time_format_calendar(DAT_080189e8[3],*DAT_080189e8,(char *)(iVar1 + 0x24));
    uVar8 = string_append_limited((char *)(iVar1 + 0x24),text,0,0x7f);
    uVar7 = string_append_limited((char *)BYTE_ARRAY_08018aa0,text,uVar8,1);
    uVar8 = uVar8 + uVar7;
    time_format_clock(DAT_080189e8[3],*DAT_080189e8,(char *)(iVar1 + 0x24));
    string_append_limited((char *)(iVar1 + 0x24),text,uVar8,0x7f);
    goto LAB_08018992;
  }
  string_append_limited((char *)(iVar2 + DAT_08018ab8),text,0,0x14);
LAB_08018992:
  pdf_table_cell(1,0,0xb,fVar3,text,0xff);
  pdf_table_cell(1,0,0xe,fVar3,(char *)(iVar2 + DAT_08018ac4),0x19);
  if (uVar5 == 0) {
    format_to_string(text,(char *)(iVar2 + DAT_08018ac8));
  }
  else {
    format_to_string(text,DAT_08018ad0,iVar2 + DAT_08018acc,(char *)(iVar2 + DAT_08018ac8));
  }
  pdf_table_cell(0,0,0xf,fVar3,text,0);
  pdf_table_cell(1,0,0x10,fVar3,(char *)(iVar2 + DAT_08018ad4),0x14);
  uVar5 = string_append_limited((char *)(iVar2 + 0x138),text,0,0x27);
  uVar7 = string_append_limited((char *)BYTE_ARRAY_08018ad8,text,uVar5,2);
  time_format_calendar(*puVar11,*DAT_08018adc,(char *)(iVar1 + 0x24));
  uVar8 = string_append_limited((char *)(iVar1 + 0x24),text,uVar5 + uVar7,0x7f);
  uVar8 = uVar5 + uVar7 + uVar8;
  uVar5 = string_append_limited((char *)BYTE_ARRAY_08018aa0,text,uVar8,1);
  time_format_clock(*puVar11,*DAT_08018adc,(char *)(iVar1 + 0x24));
  string_append_limited((char *)(iVar1 + 0x24),text,uVar8 + uVar5,0x7f);
  pdf_table_cell(1,0,0x11,fVar3,text,0xff);
  return;
}


/* @08018ae0 pdf_render_alarm_zone_table OK */

void __stdcall_softfp pdf_render_alarm_zone_table(void)

{
  bool bVar1;
  int iVar2;
  byte *pbVar3;
  uint *puVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  char *src;
  char *pcVar11;
  undefined4 uVar12;
  int iVar13;
  char *pcVar14;
  uint uVar15;
  uint uVar16;
  uint local_2c;
  
  fVar5 = f32_add(DAT_08018e14,*(float *)(DAT_08018e10 + 0x18));
  fVar6 = f32_add(-2.0,fVar5);
  fVar6 = f32_add(fVar6,DAT_08018e18);
  bVar1 = true;
  fVar7 = f32_add(DAT_08018e1c,fVar6);
  fVar7 = f32_add(fVar7,DAT_08018e20);
  iVar2 = DAT_08018e10;
  *(float *)(DAT_08018e10 + 0x18) = fVar7;
  pdf_draw_text(1,*(float *)(iVar2 + 0x14),fVar5,1,9,DAT_08018e24,0x14);
  pdf_draw_line(0.5,*(float *)(DAT_08018e10 + 0x14),fVar6,*(float *)(DAT_08018e10 + 0x10),fVar6);
  if ((int)((uint)DAT_08018e28[0x30] << 0x1f) < 0) {
    if ((*DAT_08018e28 & 7) == 7) {
      uVar15 = 0xf;
      pcVar14 = DAT_08018e34;
      fVar5 = f32_add(DAT_08018e30,fVar6);
      fVar5 = f32_add(fVar5,2.0);
      pdf_table_cell(1,1,0,fVar5,pcVar14,uVar15);
    }
    else {
      uVar16 = 0x14;
      uVar15 = 9;
      pcVar14 = DAT_08018e38;
      fVar7 = f32_add(DAT_08018e3c,*(float *)(DAT_08018e10 + 0x14));
      pdf_draw_text(1,fVar7,fVar5,1,uVar15,pcVar14,uVar16);
      uVar16 = 0x14;
      uVar15 = 9;
      pcVar14 = DAT_08018e40;
      fVar7 = f32_add(DAT_08018e44,*(float *)(DAT_08018e10 + 0x14));
      pdf_draw_text(1,fVar7,fVar5,1,uVar15,pcVar14,uVar16);
      uVar16 = 0x14;
      uVar15 = 9;
      pcVar14 = DAT_08018f6c;
      fVar7 = f32_add(DAT_08018f70,*(float *)(DAT_08018e10 + 0x14));
      pdf_draw_text(1,fVar7,fVar5,1,uVar15,pcVar14,uVar16);
      uVar16 = 0x14;
      uVar15 = 9;
      pcVar14 = DAT_08018f74;
      fVar7 = f32_add(DAT_08018f78,*(float *)(DAT_08018e10 + 0x14));
      pdf_draw_text(1,fVar7,fVar5,1,uVar15,pcVar14,uVar16);
      if (-1 < (int)((uint)*DAT_08018e28 << 0x1e)) {
        uVar16 = 0x14;
        uVar15 = 9;
        pcVar14 = DAT_08018f7c;
        fVar7 = f32_add(DAT_08018f80,*(float *)(DAT_08018e10 + 0x14));
        pdf_draw_text(1,fVar7,fVar5,1,uVar15,pcVar14,uVar16);
      }
      fVar5 = f32_add(DAT_08018e30,fVar6);
      fVar5 = f32_add(fVar5,2.0);
      pcVar14 = DAT_08018fd8;
      iVar2 = DAT_08018e10;
      local_2c = 0;
      iVar13 = 0;
      while ((local_2c < 7 && (*DAT_080190d0 != 1))) {
        iVar8 = DAT_080190d4 + local_2c * 0x14;
        if (*(int *)(iVar8 + 0x1d0) == 1) {
          if (local_2c < 4) {
            uVar15 = string_append_limited(DAT_080190d8,pcVar14,0,5);
            format_to_string((char *)(iVar2 + 0x24),(char *)BYTE_ARRAY_080190dc,4 - local_2c);
          }
          else {
            uVar15 = string_append_limited(DAT_080191a4,pcVar14,0,5);
            format_to_string((char *)(iVar2 + 0x24),(char *)BYTE_ARRAY_080190dc,local_2c - 3);
          }
          uVar16 = string_append_limited((char *)(iVar2 + 0x24),pcVar14,uVar15,0x7f);
          iVar10 = DAT_080190d4;
          uVar15 = uVar15 + uVar16;
          if ((int)((uint)(byte)*DAT_080191a8 << 0x1f) < 0) {
            if (bVar1) {
              uVar16 = string_append_limited((char *)(BYTE_ARRAY_08019206 + 2),pcVar14,uVar15,1);
              string_append_limited(DAT_0801920c,pcVar14,uVar15 + uVar16,0xf);
            }
          }
          else {
            fVar6 = sample10_to_display_unit(*(uint *)(iVar8 + 0x1c0) & 0xffff);
            format_localized_float(fVar6,(char *)(iVar2 + 0x24),0x7f);
            src = (char *)(iVar10 + 0xc30);
            if (local_2c < 4) {
              pcVar11 = (char *)(iVar10 + DAT_08019210);
              if (DAT_080190d0[4] == 1) {
                format_to_string((char *)(iVar2 + 0xa4),DAT_08018fe8,iVar2 + 0x24);
                uVar16 = string_append_limited((char *)(iVar2 + 0xa4),pcVar14,uVar15,0x3f);
                uVar9 = string_append_limited(src,pcVar14,uVar15 + uVar16,10);
                uVar9 = uVar15 + uVar16 + uVar9;
                uVar15 = string_append_limited((char *)(BYTE_ARRAY_08019206 + 2),pcVar14,uVar9,1);
                string_append_limited(pcVar11,pcVar14,uVar9 + uVar15,10);
              }
              else {
                uVar16 = string_append_limited((char *)(BYTE_ARRAY_08019206 + 2),pcVar14,uVar15,1);
                uVar9 = string_append_limited(pcVar11,pcVar14,uVar15 + uVar16,10);
                pcVar11 = DAT_08019258;
                uVar9 = uVar15 + uVar16 + uVar9;
                format_to_string(DAT_08019258,DAT_08018fe8,iVar2 + 0x24);
                uVar15 = string_append_limited(pcVar11,pcVar14,uVar9,0x3f);
                string_append_limited(src,pcVar14,uVar9 + uVar15,10);
              }
            }
            else {
              pcVar11 = (char *)(iVar10 + DAT_080192e0);
              if (DAT_080190d0[4] == 1) {
                format_to_string((char *)(iVar2 + 0xa4),DAT_08018fe8,iVar2 + 0x24);
                uVar16 = string_append_limited((char *)(iVar2 + 0xa4),pcVar14,uVar15,0x3f);
                uVar9 = string_append_limited(src,pcVar14,uVar15 + uVar16,10);
                uVar9 = uVar15 + uVar16 + uVar9;
                uVar15 = string_append_limited((char *)(BYTE_ARRAY_08019206 + 2),pcVar14,uVar9,1);
                string_append_limited(pcVar11,pcVar14,uVar9 + uVar15,10);
              }
              else {
                uVar16 = string_append_limited((char *)(BYTE_ARRAY_08019206 + 2),pcVar14,uVar15,1);
                uVar9 = string_append_limited(pcVar11,pcVar14,uVar15 + uVar16,10);
                pcVar11 = DAT_08019258;
                uVar9 = uVar15 + uVar16 + uVar9;
                format_to_string(DAT_08019258,DAT_080192e4,iVar2 + 0x24);
                uVar15 = string_append_limited(pcVar11,pcVar14,uVar9,0x3f);
                string_append_limited(src,pcVar14,uVar9 + uVar15,10);
              }
            }
          }
          uVar15 = iVar13 * 6;
          pdf_table_cell(1,1,uVar15,fVar5,pcVar14,0xff);
          puVar4 = DAT_080191a8;
          if ((int)((uint)(byte)*DAT_080191a8 << 0x1f) < 0) {
            if (bVar1) {
              pdf_table_cell(1,1,uVar15 + 1,fVar5,DAT_0801920c,0xf);
            }
          }
          else {
            time_format_duration(*(int *)(iVar8 + 0x1c4),(char *)(iVar2 + 0x24));
            uVar16 = string_append_limited((char *)(iVar2 + 0x24),pcVar14,0,0x7f);
            uVar9 = string_append_limited((char *)(BYTE_ARRAY_08019206 + 2),pcVar14,uVar16,1);
            if (*(int *)(iVar8 + 0x1cc) == 1) {
              string_append_limited(DAT_080192e8,pcVar14,uVar16 + uVar9,10);
            }
            else {
              string_append_limited(DAT_080192ec,pcVar14,uVar16 + uVar9,10);
            }
            pdf_table_cell(1,1,uVar15 + 1,fVar5,pcVar14,0xff);
          }
          iVar10 = local_2c * 4;
          if ((int)((uint)(byte)*puVar4 << 0x1d) < 0) {
            if (bVar1) {
              pdf_table_cell(1,1,uVar15 + 2,fVar5,DAT_0801920c,0xf);
            }
          }
          else {
            time_format_duration
                      (*(int *)(*(int *)(DAT_080192f0 + 0x58) + iVar10 + 0x6c),
                       (char *)(iVar2 + 0x24));
            pdf_table_cell(1,1,uVar15 + 2,fVar5,(char *)(iVar2 + 0x24),0x7f);
          }
          uVar16 = *puVar4;
          if ((uVar16 & 5) == 5) {
            *pcVar14 = '\0';
            if (bVar1) {
              string_append_limited(DAT_0801920c,pcVar14,0,0xf);
            }
          }
          else if ((int)(uVar16 << 0x1f) < 0) {
            if (bVar1) {
              uVar16 = format_to_string(pcVar14,DAT_080192f4,
                                        *(undefined4 *)
                                         (*(int *)(DAT_080192f0 + 0x58) + iVar10 + 0x88));
              string_append_limited(DAT_0801920c,pcVar14,uVar16,0xf);
            }
            else {
LAB_080191ca:
              format_to_string(pcVar14,(char *)BYTE_ARRAY_080192fc,
                               *(undefined4 *)(*(int *)(DAT_080192f0 + 0x58) + iVar10 + 0x88));
            }
          }
          else if ((int)(uVar16 << 0x1d) < 0) {
            if (*(int *)(iVar8 + 0x1c8) != -1) goto LAB_080191ca;
            string_append_limited(DAT_080192f8,pcVar14,0,10);
          }
          else {
            uVar12 = *(undefined4 *)(*(int *)(DAT_080192f0 + 0x58) + iVar10 + 0x88);
            if (*(int *)(iVar8 + 0x1c8) == -1) {
              uVar16 = format_to_string(pcVar14,DAT_080192f4,uVar12);
              string_append_limited(DAT_080192f8,pcVar14,uVar16,10);
            }
            else {
              format_to_string(pcVar14,DAT_08019300,uVar12);
            }
          }
          pdf_table_cell(1,1,uVar15 + 3,fVar5,pcVar14,0xff);
          if ((int)((uint)(byte)*puVar4 << 0x1d) < 0) {
            if (bVar1) {
              pdf_table_cell(1,1,uVar15 + 4,fVar5,DAT_08019304,0xf);
            }
          }
          else {
            time_format_duration
                      (*(int *)(*(int *)(DAT_080192f0 + 0x58) + iVar10 + 0x34),
                       (char *)(iVar2 + 0x24));
            pdf_table_cell(1,1,uVar15 + 4,fVar5,(char *)(iVar2 + 0x24),0x7f);
          }
          if (-1 < (int)((uint)(byte)*puVar4 << 0x1e)) {
            if (*(int *)(*(int *)(DAT_080192f0 + 0x58) + iVar10 + 0x128) == 0) {
              pdf_table_cell(1,1,uVar15 + 5,fVar5,DAT_08019308,10);
            }
            else {
              pdf_table_cell(1,1,uVar15 + 5,fVar5,DAT_08018ff0,10);
            }
          }
          iVar13 = iVar13 + 1;
          bVar1 = false;
        }
        if (local_2c == 3) {
          uVar15 = string_append_limited(DAT_08018ff4,pcVar14,0,5);
          pbVar3 = DAT_08018e28;
          if ((int)((uint)*DAT_08018e28 << 0x1f) < 0) {
            string_append_limited((char *)BYTE_ARRAY_080190c8,pcVar14,uVar15,1);
          }
          else {
            fVar6 = sample10_to_display_unit(*DAT_08018fdc & 0xffff);
            format_localized_float(fVar6,(char *)(iVar2 + 0x24),0x7f);
            format_to_string((char *)(iVar2 + 0xa4),DAT_08018fe0,iVar2 + 0x24);
            uVar16 = string_append_limited((char *)(iVar2 + 0xa4),pcVar14,uVar15,0x3f);
            uVar15 = uVar15 + uVar16;
            uVar16 = string_append_limited(DAT_08018fe4,pcVar14,uVar15,10);
            uVar15 = uVar15 + uVar16;
            fVar6 = sample10_to_display_unit(*(uint *)(pbVar3 + 0x74) & 0xffff);
            format_localized_float(fVar6,(char *)(iVar2 + 0x24),0x7f);
            format_to_string((char *)(iVar2 + 0xa4),DAT_08018fe8,iVar2 + 0x24);
            uVar16 = string_append_limited((char *)(iVar2 + 0xa4),pcVar14,uVar15,0x3f);
            string_append_limited(DAT_08018fec,pcVar14,uVar15 + uVar16,10);
          }
          pdf_table_cell(1,1,iVar13 * 6,fVar5,pcVar14,0xff);
          if (-1 < (int)((uint)*pbVar3 << 0x1f)) {
            pdf_table_cell(1,1,iVar13 * 6 + 1,fVar5,DAT_080190cc,0xf);
          }
          if (-1 < (int)((uint)*pbVar3 << 0x1d)) {
            time_format_duration(*(int *)(DAT_080190d0[0x16] + 0x30),(char *)(iVar2 + 0x24));
            pdf_table_cell(1,1,iVar13 * 6 + 2,fVar5,(char *)(iVar2 + 0x24),0x7f);
          }
          iVar13 = iVar13 + 1;
        }
        local_2c = local_2c + 1;
      }
      if (*(int *)(DAT_0801930c + 0x34) == 1) {
        pdf_table_cell(1,1,iVar13 * 6,fVar5,DAT_08019310,0x14);
      }
    }
  }
  else {
    uVar15 = 10;
    pcVar14 = DAT_08018e2c;
    fVar5 = f32_add(DAT_08018e30,fVar6);
    fVar5 = f32_add(fVar5,2.0);
    pdf_table_cell(1,1,0,fVar5,pcVar14,uVar15);
  }
  return;
}


/* @08019314 pdf_render_kinetic_temperature_summary OK */

void __stdcall_softfp pdf_render_kinetic_temperature_summary(void)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  char *pcVar7;
  uint uVar8;
  uint uVar9;
  
  iVar1 = DAT_080194ec;
  fVar4 = f32_add(DAT_080194f0,*(float *)(DAT_080194ec + 0x18));
  fVar5 = f32_add(-2.0,fVar4);
  fVar5 = f32_add(fVar5,DAT_080194f4);
  fVar6 = f32_add(DAT_080194f8,fVar5);
  fVar6 = f32_add(fVar6,DAT_080194fc);
  *(float *)(iVar1 + 0x18) = fVar6;
  iVar2 = DAT_08019500;
  pdf_draw_text(1,*(float *)(iVar1 + 0x14),fVar4,1,9,(char *)(DAT_08019500 + DAT_08019504),0x28);
  uVar9 = 0x19;
  pcVar7 = (char *)(iVar2 + DAT_08019508);
  uVar8 = 9;
  fVar6 = f32_add(DAT_0801950c,*(float *)(iVar1 + 0x14));
  pdf_draw_text(1,fVar6,fVar4,1,uVar8,pcVar7,uVar9);
  pdf_draw_line(0.5,*(float *)(iVar1 + 0x14),fVar5,*(float *)(iVar1 + 0x10),fVar5);
  if (((*(byte *)(iVar2 + 0x1b8) & 6) != 0) && (-1 < (int)((uint)*(byte *)(iVar2 + 0x188) << 0x1e)))
  {
    uVar9 = 0x14;
    pcVar7 = (char *)(iVar2 + DAT_08019728);
    uVar8 = 9;
    fVar6 = f32_add(DAT_0801972c,*(float *)(iVar1 + 0x14));
    pdf_draw_text(1,fVar6,fVar4,1,uVar8,pcVar7,uVar9);
  }
  fVar4 = f32_add(DAT_08019730,fVar5);
  fVar4 = f32_add(fVar4,2.0);
  pdf_table_cell(1,2,0,fVar4,(char *)(iVar2 + DAT_08019734),0x19);
  if ((int)((uint)*(byte *)(iVar2 + 0x188) << 0x1d) < 0) {
    pdf_table_cell(1,2,1,fVar4,(char *)(iVar2 + DAT_08019740),0xf);
  }
  else if (*(uint *)(DAT_08019738[0xd] + 0xc) == 0) {
    pdf_table_cell(1,2,1,fVar4,(char *)(iVar2 + DAT_0801973c),0x14);
  }
  else {
    uVar8 = mul32_low(DAT_08019738[0xc],*(uint *)(DAT_08019738[0xd] + 0xc));
    time_format_duration(uVar8,(char *)(iVar1 + 0x24));
    pdf_table_cell(1,2,1,fVar4,(char *)(iVar1 + 0x24),0x7f);
  }
  pdf_table_cell(1,2,5,fVar4,(char *)(iVar2 + DAT_08019744),0x19);
  pbVar3 = DAT_08019748;
  if ((int)((uint)*DAT_08019748 << 0x1d) < 0) {
    pdf_table_cell(1,2,6,fVar4,(char *)(iVar2 + DAT_08019740),0xf);
  }
  else if (*DAT_08019738 == 1) {
    pdf_table_cell(1,2,6,fVar4,(char *)(iVar2 + DAT_0801973c),0x14);
  }
  else {
    fVar5 = stats_mkt_temperature(1,DAT_08019738[4]);
    format_localized_float(fVar5,(char *)(iVar1 + 0x24),0x7f);
    uVar8 = format_to_string(DAT_08019804,(char *)BYTE_ARRAY_08019800,iVar1 + 0x24);
    string_append_limited((char *)(iVar2 + 0xc30),DAT_08019804,uVar8,10);
    pdf_table_cell(1,2,6,fVar4,DAT_08019804,0xff);
  }
  if ((pbVar3[0x30] & 6) == 0) {
    pdf_table_cell(1,2,2,fVar4,(char *)(iVar2 + DAT_08019808),10);
  }
  else {
    pdf_table_cell(1,2,2,fVar4,(char *)(iVar2 + DAT_0801980c),0x19);
    if ((int)((uint)pbVar3[0x30] << 0x1e) < 0) {
      if ((int)((uint)*pbVar3 << 0x1f) < 0) {
        pdf_table_cell(1,2,3,fVar4,(char *)(iVar2 + DAT_08019810),0xf);
      }
      else {
        time_format_duration(*(int *)(iVar2 + 0x24c),(char *)(iVar1 + 0x24));
        pdf_table_cell(1,2,3,fVar4,(char *)(iVar1 + 0x24),0x7f);
      }
    }
    else {
      pdf_table_cell(1,2,3,fVar4,(char *)(iVar2 + DAT_08019808),10);
    }
    if (((int)((uint)pbVar3[0x30] << 0x1e) < 0) && (-1 < (int)((uint)*pbVar3 << 0x1e))) {
      if (*(int *)(DAT_08019738[0xd] + 0x144) == 0) {
        pdf_table_cell(1,2,4,fVar4,(char *)(iVar2 + DAT_08019814),10);
      }
      else {
        pdf_table_cell(1,2,4,fVar4,(char *)(iVar2 + DAT_08019818),10);
      }
    }
    pdf_table_cell(1,2,7,fVar4,(char *)(iVar2 + DAT_0801981c),0x19);
    if ((int)((uint)pbVar3[0x30] << 0x1d) < 0) {
      if ((int)((uint)*pbVar3 << 0x1f) < 0) {
        pdf_table_cell(1,2,8,fVar4,(char *)(iVar2 + DAT_08019810),0xf);
      }
      else {
        fVar5 = sample10_to_display_unit(*(uint *)(iVar2 + 0x250) & 0xffff);
        format_localized_float(fVar5,(char *)(iVar1 + 0x24),0x7f);
        uVar8 = format_to_string(DAT_08019804,(char *)BYTE_ARRAY_08019800,iVar1 + 0x24);
        string_append_limited((char *)(iVar2 + 0xc30),DAT_08019804,uVar8,10);
        pdf_table_cell(1,2,8,fVar4,DAT_08019804,0xff);
      }
    }
    else {
      pdf_table_cell(1,2,8,fVar4,(char *)(iVar2 + DAT_08019808),10);
    }
    if (((int)((uint)pbVar3[0x30] << 0x1d) < 0) && (-1 < (int)((uint)*pbVar3 << 0x1e))) {
      if (*(int *)(DAT_08019738[0xd] + 0x148) == 0) {
        pdf_table_cell(1,2,9,fVar4,(char *)(iVar2 + DAT_08019814),10);
      }
      else {
        pdf_table_cell(1,2,9,fVar4,(char *)(iVar2 + DAT_08019818),10);
      }
    }
    pdf_table_cell(1,2,0xc,fVar4,(char *)(iVar2 + DAT_08019820),0x19);
    if ((int)((uint)pbVar3[0x30] << 0x1d) < 0) {
      if ((int)((uint)*pbVar3 << 0x1f) < 0) {
        pdf_table_cell(1,2,0xd,fVar4,(char *)(iVar2 + DAT_08019810),0xf);
      }
      else {
        fVar5 = sample10_to_display_unit(*(uint *)(iVar2 + 0x254) & 0xffff);
        format_localized_float(fVar5,(char *)(iVar1 + 0x24),0x7f);
        uVar8 = format_to_string(DAT_08019804,(char *)BYTE_ARRAY_08019800,iVar1 + 0x24);
        string_append_limited((char *)(iVar2 + 0xc30),DAT_08019804,uVar8,10);
        pdf_table_cell(1,2,0xd,fVar4,DAT_08019804,0xff);
      }
    }
    else {
      pdf_table_cell(1,2,0xd,fVar4,(char *)(iVar2 + DAT_08019808),10);
    }
    if (((int)((uint)pbVar3[0x30] << 0x1d) < 0) && (-1 < (int)((uint)*pbVar3 << 0x1e))) {
      if (*(int *)(*(int *)(DAT_08019824 + 0x34) + 0x14c) == 0) {
        pdf_table_cell(1,2,0xe,fVar4,(char *)(iVar2 + DAT_08019814),10);
      }
      else {
        pdf_table_cell(1,2,0xe,fVar4,(char *)(iVar2 + DAT_08019818),10);
      }
    }
  }
  return;
}


/* @08019828 pdf_render_temperature_statistics OK */

void __stdcall_softfp pdf_render_temperature_statistics(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  char *dst;
  float fVar4;
  float fVar5;
  float fVar6;
  uint uVar7;
  uint uVar8;
  double dVar9;
  
  iVar1 = DAT_08019a88;
  fVar4 = f32_add(DAT_08019a8c,*(float *)(DAT_08019a88 + 0x18));
  fVar5 = f32_add(-2.0,fVar4);
  fVar5 = f32_add(fVar5,DAT_08019bd0);
  fVar6 = f32_add(DAT_08019bd4,fVar5);
  fVar6 = f32_add(fVar6,DAT_08019bd8);
  *(float *)(iVar1 + 0x18) = fVar6;
  iVar2 = DAT_08019bdc;
  pdf_draw_text(1,*(float *)(iVar1 + 0x14),fVar4,1,9,(char *)(DAT_08019bdc + DAT_08019be0),0x28);
  pdf_draw_line(0.5,*(float *)(iVar1 + 0x14),fVar5,*(float *)(iVar1 + 0x10),fVar5);
  fVar4 = f32_add(DAT_08019be4,fVar5);
  fVar4 = f32_add(fVar4,2.0);
  pdf_table_cell(1,3,0,fVar4,(char *)(iVar2 + DAT_08019be8),0x19);
  pdf_table_cell(1,3,4,fVar4,(char *)(iVar2 + DAT_08019c4c),0x19);
  pdf_table_cell(1,3,8,fVar4,(char *)(iVar2 + DAT_08019c50),0x19);
  dst = DAT_08019c58;
  piVar3 = DAT_08019c54;
  if ((int)((uint)*(byte *)(iVar2 + 0x188) << 0x1d) < 0) {
    pdf_table_cell(1,3,1,fVar4,(char *)(iVar2 + DAT_08019d00),0xf);
  }
  else {
    if (DAT_08019c54[7] == 1) {
      pdf_table_cell(1,3,1,fVar4,(char *)(iVar2 + DAT_08019c5c),0x14);
    }
    else {
      fVar5 = sample10_to_display_unit(*(uint *)(DAT_08019c54[0x14] + 0x14) & 0xffff);
      format_localized_float(fVar5,(char *)(iVar1 + 0x24),0x7f);
      uVar7 = string_append_limited((char *)(iVar1 + 0x24),dst,0,0x7f);
      uVar8 = string_append_limited((char *)BYTE_ARRAY_08019c60,dst,uVar7,1);
      uVar7 = uVar7 + uVar8;
      uVar8 = string_append_limited((char *)(iVar2 + 0xc30),dst,uVar7,10);
      uVar7 = uVar7 + uVar8;
      time_format_calendar(*(uint *)(piVar3[0x14] + 0x20),piVar3[0xd],(char *)(iVar1 + 0xa4));
      time_format_clock(*(uint *)(piVar3[0x14] + 0x20),piVar3[0xd],(char *)(iVar1 + 0xe4));
      format_to_string((char *)(iVar1 + 0x24),DAT_08019cfc,iVar1 + 0xa4,iVar1 + 0xe4);
      string_append_limited((char *)(iVar1 + 0x24),dst,uVar7,0x7f);
      pdf_table_cell(1,3,1,fVar4,dst,0xff);
    }
    if (piVar3[7] == 1) {
      pdf_table_cell(1,3,5,fVar4,(char *)(iVar2 + DAT_08019c5c),0x14);
    }
    else {
      fVar5 = sample10_to_display_unit(*(uint *)(piVar3[0x14] + 0x18) & 0xffff);
      format_localized_float(fVar5,(char *)(iVar1 + 0x24),0x7f);
      uVar7 = string_append_limited((char *)(iVar1 + 0x24),dst,0,0x7f);
      uVar8 = string_append_limited((char *)BYTE_ARRAY_08019c60,dst,uVar7,1);
      uVar7 = uVar7 + uVar8;
      uVar8 = string_append_limited((char *)(iVar2 + 0xc30),dst,uVar7,10);
      uVar7 = uVar7 + uVar8;
      time_format_calendar(*(uint *)(piVar3[0x14] + 0x24),piVar3[0xd],(char *)(iVar1 + 0xa4));
      time_format_clock(*(uint *)(piVar3[0x14] + 0x24),piVar3[0xd],(char *)(iVar1 + 0xe4));
      format_to_string((char *)(iVar1 + 0x24),DAT_08019cfc,iVar1 + 0xa4,iVar1 + 0xe4);
      string_append_limited((char *)(iVar1 + 0x24),dst,uVar7,0x7f);
      pdf_table_cell(1,3,5,fVar4,dst,0xff);
    }
    if (piVar3[7] == 1) {
      pdf_table_cell(1,3,9,fVar4,(char *)(iVar2 + DAT_08019c5c),0x14);
    }
    else {
      dVar9 = u32_to_f64_entry(*(uint *)(piVar3[0x14] + 0x1c));
      dVar9 = stats_mean(piVar3[0xb],dVar9);
      fVar5 = f64_to_f32(dVar9);
      fVar5 = sample10_float_to_selected_unit(fVar5);
      format_localized_float(fVar5,(char *)(iVar1 + 0x24),0x7f);
      uVar8 = string_append_limited((char *)(iVar1 + 0x24),dst,0,0x7f);
      uVar7 = string_append_limited((char *)BYTE_ARRAY_08019c60,dst,uVar8,1);
      string_append_limited((char *)(iVar2 + 0xc30),dst,uVar8 + uVar7,10);
      pdf_table_cell(1,3,9,fVar4,dst,0xff);
    }
  }
  pdf_table_cell(1,3,2,fVar4,(char *)(iVar2 + 0xb40),0x14);
  if ((uint)piVar3[0x10] < (uint)piVar3[0x11]) {
    time_format_calendar(piVar3[0x11],piVar3[0xd],(char *)(iVar1 + 0x24));
    uVar7 = string_append_limited((char *)(iVar1 + 0x24),dst,0,0xff);
    uVar8 = string_append_limited((char *)BYTE_ARRAY_08019c60,dst,uVar7,1);
    uVar7 = uVar7 + uVar8;
    time_format_clock(piVar3[0x11],piVar3[0xd],(char *)(iVar1 + 0x24));
    string_append_limited((char *)(iVar1 + 0x24),dst,uVar7,0xff);
    pdf_table_cell(1,3,3,fVar4,dst,0xff);
  }
  else {
    pdf_table_cell(1,3,3,fVar4,(char *)(iVar2 + DAT_08019c5c),0x14);
  }
  pdf_table_cell(1,3,6,fVar4,(char *)(iVar2 + DAT_08019d04),0x14);
  if ((int)((uint)*(byte *)(iVar2 + 0x188) << 0x1d) < 0) {
    format_to_string(dst,(char *)(iVar2 + DAT_08019d08));
  }
  else if (*piVar3 == 1) {
    time_format_calendar(*(uint *)(piVar3[0x14] + 0x124),piVar3[0xd],(char *)(iVar1 + 0x24));
    uVar7 = string_append_limited((char *)(iVar1 + 0x24),dst,0,0xff);
    uVar8 = string_append_limited((char *)BYTE_ARRAY_08019c60,dst,uVar7,1);
    uVar7 = uVar7 + uVar8;
    time_format_clock(*(uint *)(piVar3[0x14] + 0x124),piVar3[0xd],(char *)(iVar1 + 0x24));
    string_append_limited((char *)(iVar1 + 0x24),dst,uVar7,0xff);
  }
  else {
    format_to_string(dst,(char *)(iVar2 + DAT_08019d0c));
  }
  pdf_table_cell(1,3,7,fVar4,dst,0xff);
  pdf_table_cell(1,3,10,fVar4,(char *)(iVar2 + DAT_08019d10),0x14);
  time_format_calendar(*(uint *)(piVar3[0x14] + 0x11c),piVar3[0xd],(char *)(iVar1 + 0x24));
  uVar8 = string_append_limited((char *)(iVar1 + 0x24),dst,0,0xff);
  uVar7 = string_append_limited((char *)BYTE_ARRAY_08019d14,dst,uVar8,1);
  time_format_clock(*(uint *)(piVar3[0x14] + 0x11c),piVar3[0xd],(char *)(iVar1 + 0x24));
  string_append_limited((char *)(iVar1 + 0x24),dst,uVar8 + uVar7,0xff);
  pdf_table_cell(1,3,0xb,fVar4,dst,0xff);
  return;
}


/* @08019d18 pdf_render_plot_and_diagnostics OK */

void __stdcall_softfp pdf_render_plot_and_diagnostics(void)

{
  int iVar1;
  int *piVar2;
  char *dst;
  ushort uVar3;
  float y;
  float fVar4;
  float fVar5;
  float x;
  float fVar6;
  float fVar7;
  float width;
  float fVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  float local_b0;
  float local_a4;
  float local_a0;
  float local_9c;
  undefined4 local_98;
  undefined4 local_94;
  uint local_90;
  int local_8c;
  uint local_88;
  undefined4 *local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  
  iVar1 = DAT_0801a054;
  local_b0 = *(float *)(DAT_0801a054 + 0x14);
  local_a4 = f32_add(DAT_0801a058,local_b0);
  y = f32_add(-8.0,*(float *)(iVar1 + 0x18));
  fVar4 = f32_add(DAT_0801a05c,*(float *)(iVar1 + 0x1c));
  fVar4 = f32_add(fVar4,2.0);
  fVar5 = f32_add(fVar4,8.0);
  fVar5 = f32_add(fVar5,2.0);
  x = f32_add(DAT_0801a060,local_b0);
  fVar6 = f32_add(fVar5,8.0);
  fVar6 = f32_add(fVar6,DAT_0801a064);
  fVar7 = f32_add(-2.0,y);
  fVar7 = f32_add(fVar7,DAT_0801a068);
  fVar7 = f32_sub(fVar7,fVar6);
  width = f32_add(DAT_0801a06c,*(float *)(iVar1 + 0xc));
  piVar2 = DAT_0801a070;
  if ((*DAT_0801a074 & 0x14) == 0) {
    pdf_draw_rectangle(1.0,x,fVar6,width,fVar7);
    uVar11 = string_append_limited((char *)BYTE_ARRAY_0801a078,(char *)(iVar1 + 0x24),0,1);
    iVar9 = DAT_0801a07c;
    uVar10 = string_append_limited((char *)(DAT_0801a07c + 0xc30),(char *)(iVar1 + 0x24),uVar11,10);
    string_append_limited((char *)BYTE_ARRAY_0801a080,(char *)(iVar1 + 0x24),uVar11 + uVar10,1);
    pdf_draw_text(1,local_a4,y,0,8,(char *)(iVar1 + 0x24),0x7f);
    if (*piVar2 == 1) {
      mem_fill_bytes(&stack0xffffff30,2,0);
      uVar10 = 0;
      local_a4 = 1.4013e-45;
      uVar11 = *(uint *)(iVar9 + 0x28);
      uVar3 = (ushort)uVar11;
      if ((int)(uVar11 & 0xffff) < DAT_0801a084) {
        uVar3 = (ushort)DAT_0801a084;
      }
      fVar8 = u32_to_f32((uint)uVar3);
      local_a0 = f32_div(fVar8,DAT_0801a05c);
      uVar11 = *(uint *)(iVar9 + 0x2c);
      uVar3 = (ushort)uVar11;
      if (DAT_0801a088 <= (int)(uVar11 & 0xffff)) {
        uVar3 = (short)DAT_0801a088 - 1;
      }
      fVar8 = u32_to_f32((uint)uVar3);
      local_9c = f32_div(fVar8,DAT_0801a05c);
      local_98 = 0;
      local_94 = 0;
      local_90 = piVar2[8];
      if ((*DAT_0801a08c == DAT_0801a090) &&
         (iVar9 = log_iterate_sample(1,(ushort *)&stack0xffffff30,(uint *)&stack0xffffff34),
         iVar9 == 1)) {
        local_90 = uVar10;
      }
      if ((uint)piVar2[2] < 0xc9) {
        uVar11 = mul32_low(piVar2[0xb],200);
        local_8c = local_90 + uVar11;
      }
      else {
        uVar11 = mul32_low(piVar2[0xb],piVar2[2]);
        local_8c = local_90 + uVar11;
      }
      local_88 = 400;
      local_80 = DAT_0801a094;
      local_7c = DAT_0801a098;
      local_78 = DAT_0801a09c;
      local_74 = DAT_0801a0a0;
      local_70 = DAT_0801a0a4;
      local_6c = DAT_0801a0a8;
      local_68 = 1;
      local_64 = 8;
      local_60 = y;
      local_5c = x;
      local_58 = f32_add(x,2.0);
      local_54 = f32_add(DAT_0801a0ac,fVar6);
      local_50 = f32_add(DAT_0801a0b0,width);
      local_4c = f32_add(DAT_0801a0b4,fVar7);
      local_48 = f32_add(fVar6,2.0);
      fVar7 = f32_add(fVar7,fVar6);
      local_44 = f32_add(-2.0,fVar7);
      local_40 = fVar4;
      local_3c = fVar5;
      local_38 = f32_add(DAT_0801a0b8,x);
      fVar4 = f32_add(width,x);
      fVar4 = f32_add(fVar4,DAT_0801a068);
      local_34 = fVar4;
      local_30 = f32_add(DAT_0801a0b8,fVar6);
      local_2c = f32_add(DAT_0801a068,fVar7);
      local_28 = x;
      local_24 = fVar4;
      local_20 = f32_add(DAT_0801a0bc,x);
      fVar4 = u32_to_f32(local_88);
      fVar4 = f32_add(fVar4,DAT_0801a068);
      local_1c = f32_div(local_50,fVar4);
      local_84 = &local_68;
      plot_run_callbacks(&local_a4);
    }
  }
  dst = DAT_0801a0c0;
  iVar9 = DAT_0801a07c;
  if ((*(byte *)(DAT_0801a07c + 0x188) & 0x14) == 0) {
    local_b0 = x;
  }
  if ((char)piVar2[4] == '\0') {
    if ((uint)DAT_0801a08c[5] < (uint)piVar2[9]) {
      uVar11 = string_append_limited((char *)(DAT_0801a07c + DAT_0801a0c4),DAT_0801a0c0,0,0xf);
      format_to_string((char *)(iVar1 + 0x24),DAT_0801a0d4);
      string_append_limited((char *)(iVar1 + 0x24),dst,uVar11,0x7f);
      pdf_draw_text(1,local_b0,y,1,8,dst,0x7f);
    }
  }
  else {
    uVar10 = string_append_limited((char *)(DAT_0801a07c + DAT_0801a0c4),DAT_0801a0c0,0,0xf);
    uVar11 = string_append_limited((char *)BYTE_ARRAY_0801a0c8,dst,uVar10,1);
    uVar10 = uVar10 + uVar11;
    uVar11 = string_append_limited((char *)(iVar9 + DAT_0801a0cc),dst,uVar10,0x19);
    format_to_string((char *)(iVar1 + 0x24),DAT_0801a0d0,(uint)*(byte *)(piVar2 + 4));
    string_append_limited((char *)(iVar1 + 0x24),dst,uVar10 + uVar11,0x7f);
    pdf_draw_text(1,local_b0,y,1,8,dst,0x7f);
  }
  return;
}


/* @0801a0d8 pdf_plot_axes_and_guides OK */

int __stdcall_softfp pdf_plot_axes_and_guides(uint start_time,uint end_time,void *layout)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  uint uVar4;
  uint epoch;
  float fVar5;
  float fVar6;
  char *pcVar7;
  uint uVar8;
  float y;
  float y1;
  float y_00;
  float y1_00;
  float y_01;
  float fVar9;
  float base;
  uint uVar10;
  uint uVar11;
  float fVar12;
  uint uVar13;
  int iVar14;
  bool bVar15;
  undefined1 uVar16;
  ulonglong uVar17;
  double dVar18;
  uint *puVar19;
  
  puVar2 = DAT_0801a404;
  uVar4 = (uint)DAT_0801a404[1];
  uVar13 = (uint)*DAT_0801a404;
  iVar14 = (uint)DAT_0801a404[0x1d] + DAT_0801a408;
  uVar8 = uVar4;
  uVar17 = signed_divmod(iVar14,uVar4);
  uVar17 = signed_divmod(uVar4 - (int)(uVar17 >> 0x20),uVar8);
  uVar8 = (uint)(ushort)(uVar17 >> 0x20);
  uVar17 = signed_divmod(iVar14,uVar13);
  uVar17 = signed_divmod(uVar13 - (int)(uVar17 >> 0x20),uVar13);
  iVar14 = (int)(uVar17 >> 0x20);
  uVar4 = puVar2[0x1d] + uVar8;
  while ((puVar3 = DAT_0801a404, uVar4 = uVar4 & 0xffff,
         uVar4 <= (uint)puVar2[0x1c] + (uint)puVar2[1] &&
         (uVar16 = *(int *)(puVar2 + 6) != 0, *(int *)(puVar2 + 6) != 1))) {
    fVar5 = *(float *)((int)layout + 0x14);
    fVar12 = *(float *)((int)layout + 0x1c);
    fVar9 = 0.0;
    fVar6 = u32_to_f32(uVar4);
    fVar6 = pdf_plot_map_y(fVar6,fVar9,fVar12,fVar5);
    bVar15 = fVar6 == 0.0;
    f32_reverse_compare_flags(fVar6,*(float *)((int)layout + 0x20));
    if (!(bool)uVar16 || bVar15) {
      bVar15 = y == 0.0;
      f32_reverse_compare_flags(*(float *)((int)layout + 0x24),y);
      if (!(bool)uVar16 || bVar15) {
        pdf_draw_dashed_line
                  (0.25,*(float *)((int)layout + 0x30),y1,*(float *)((int)layout + 0x34),y1,
                   DAT_0801a40c);
      }
    }
    uVar4 = uVar4 + puVar2[1];
  }
  uVar4 = (uint)puVar2[0x1d] + iVar14;
  while ((puVar2 = DAT_0801a404, uVar4 = uVar4 & 0xffff, uVar4 <= (uint)puVar3[0x1c] + (uint)*puVar3
         && (*(int *)(puVar3 + 6) != 1))) {
    uVar17 = signed_divmod((uVar4 - puVar3[0x1d]) - uVar8,(uint)puVar3[1]);
    uVar16 = 1;
    if ((int)(uVar17 >> 0x20) != 0) {
      fVar5 = *(float *)((int)layout + 0x14);
      fVar12 = *(float *)((int)layout + 0x1c);
      fVar9 = 0.0;
      fVar6 = u32_to_f32(uVar4);
      fVar6 = pdf_plot_map_y(fVar6,fVar9,fVar12,fVar5);
      bVar15 = fVar6 == 0.0;
      f32_reverse_compare_flags(fVar6,*(float *)((int)layout + 0x20));
      if (!(bool)uVar16 || bVar15) {
        bVar15 = y_00 == 0.0;
        f32_reverse_compare_flags(*(float *)((int)layout + 0x24),y_00);
        if (!(bool)uVar16 || bVar15) {
          pdf_draw_dashed_line
                    (DAT_0801a4c8,*(float *)((int)layout + 0x30),y1_00,
                     *(float *)((int)layout + 0x34),y1_00,DAT_0801a4c4);
        }
      }
    }
    uVar4 = uVar4 + *puVar3;
  }
  uVar4 = mul32_low(*(uint *)(DAT_0801a404 + 0x30),*(uint *)(DAT_0801a404 + 0x1e));
  uVar4 = start_time + uVar4;
  uVar13 = *(int *)(*(int *)(puVar2 + 0x32) + 0x150) + start_time;
  uVar10 = *(uint *)(puVar2 + 4);
  uVar17 = unsigned_divmod(uVar13,uVar10);
  uVar10 = uVar10 - (int)(uVar17 >> 0x20);
  uVar11 = *(uint *)(puVar2 + 2);
  uVar17 = unsigned_divmod(uVar13,uVar11);
  uVar13 = mul32_low(*(uint *)(puVar2 + 0x30),*(int *)(puVar2 + 0x1e) - 1);
  if (uVar13 < uVar10) {
    uVar10 = 0;
  }
  epoch = start_time + uVar10;
  uVar13 = epoch;
  while ((puVar3 = DAT_0801a404, uVar13 <= uVar4 && (*(int *)(puVar2 + 6) != 1))) {
    fVar6 = pdf_plot_map_x(uVar13 - start_time,*(float *)((int)layout + 0x18),
                           *(float *)((int)layout + 0x10));
    pdf_draw_dashed_line
              (0.25,fVar6,*(float *)((int)layout + 0x38),fVar6,*(float *)((int)layout + 0x3c),
               DAT_0801a40c);
    uVar13 = uVar13 + *(int *)(puVar2 + 4);
  }
  uVar13 = start_time + (uVar11 - (int)(uVar17 >> 0x20));
  while ((uVar13 <= uVar4 && (*(int *)(puVar3 + 6) != 1))) {
    uVar11 = uVar13 - start_time;
    uVar17 = unsigned_divmod(uVar11 - uVar10,*(uint *)(puVar3 + 4));
    if ((int)(uVar17 >> 0x20) != 0) {
      fVar6 = pdf_plot_map_x(uVar11,*(float *)((int)layout + 0x18),*(float *)((int)layout + 0x10));
      pdf_draw_dashed_line
                (DAT_0801a4c8,fVar6,*(float *)((int)layout + 0x38),fVar6,
                 *(float *)((int)layout + 0x3c),DAT_0801a4c4);
    }
    uVar13 = uVar13 + *(int *)(puVar3 + 2);
  }
  uVar8 = (puVar3[0x1d] + uVar8) - (uint)puVar3[1];
  while( true ) {
    uVar8 = uVar8 & 0xffff;
    uVar1 = puVar3[1];
    if (((uint)puVar3[0x1c] + (uint)uVar1 < uVar8) || (*(int *)(puVar3 + 6) == 1)) break;
    fVar12 = *(float *)((int)layout + 0x48);
    base = *(float *)((int)layout + 0x14);
    fVar9 = *(float *)((int)layout + 0x1c);
    fVar6 = DAT_0801a680;
    fVar5 = u32_to_f32(uVar8);
    fVar6 = pdf_plot_map_y(fVar5,fVar6,fVar9,base);
    if ((int)(uVar8 + DAT_0801a408) < 0) {
      if (*(int *)(puVar3 + 0xc) == 1) {
        fVar12 = f32_add(DAT_0801a6d0,fVar12);
      }
      else {
        fVar12 = f32_add(DAT_0801a6d4,fVar12);
      }
    }
    if (uVar1 < 10) {
      fVar12 = f32_add(DAT_0801a5c8,fVar12);
    }
    fVar5 = DAT_0801a5cc;
    if (DAT_0801a5d4 <= uVar8 + DAT_0801a5d0) {
      fVar12 = f32_add(fVar12,DAT_0801a5cc);
    }
    if (0xc6 < uVar8 + DAT_0801a5d8) {
      fVar12 = f32_add(fVar12,fVar5);
    }
    fVar12 = f32_add(fVar12,fVar5);
    fVar5 = sample10_to_display_unit(uVar8);
    uVar13 = DAT_0801a630;
    if (puVar3[1] < 10) {
      uVar16 = 0xffffffdb < DAT_0801a630;
      format_localized_float(fVar5,(char *)(DAT_0801a630 + 0x24),0x7f);
    }
    else {
      dVar18 = f32_to_f64(fVar5);
      uVar16 = 0xffffffdb < uVar13;
      format_to_string((char *)(uVar13 + 0x24),(char *)(BYTE_ARRAY_0801a53e + 2),SUB84(dVar18,0),
                       (int)((ulonglong)dVar18 >> 0x20));
    }
    fVar5 = f32_add(DAT_0801a634,fVar6);
    bVar15 = fVar5 == 0.0;
    f32_reverse_compare_flags(fVar5,*(float *)((int)layout + 0x20));
    if (!(bool)uVar16 || bVar15) {
      bVar15 = y_01 == 0.0;
      f32_reverse_compare_flags(*(float *)((int)layout + 0x24),y_01);
      if (!(bool)uVar16 || bVar15) {
        pdf_draw_text(0,fVar12,fVar6,0,*(uint *)((int)layout + 4),(char *)(uVar13 + 0x24),0);
      }
    }
    uVar8 = uVar8 + puVar3[1];
  }
  while ((epoch <= uVar4 && (*(int *)(puVar3 + 6) != 1))) {
    fVar12 = pdf_plot_map_x(epoch - start_time,*(float *)((int)layout + 0x18),
                            *(float *)((int)layout + 0x10));
    uVar8 = DAT_0801a630;
    time_format_calendar(epoch,*(int *)(puVar3 + 0x24),(char *)(DAT_0801a630 + 0x24));
    fVar6 = DAT_0801a740;
    if ((DAT_0801a73c[10] != 4) && (DAT_0801a73c[10] != 5)) {
      fVar6 = DAT_0801a6fc;
    }
    uVar10 = 0x7f;
    pcVar7 = (char *)(uVar8 + 0x24);
    uVar13 = *(uint *)((int)layout + 4);
    fVar5 = *(float *)((int)layout + 0x28);
    fVar6 = f32_sub(fVar12,fVar6);
    pdf_draw_text(1,fVar6,fVar5,0,uVar13,pcVar7,uVar10);
    time_format_clock(epoch,*(int *)(puVar3 + 0x24),(char *)(uVar8 + 0x24));
    uVar13 = 0x7f;
    pcVar7 = (char *)(uVar8 + 0x24);
    uVar8 = *(uint *)((int)layout + 4);
    fVar5 = *(float *)((int)layout + 0x2c);
    fVar6 = f32_add(DAT_0801a744,fVar12);
    pdf_draw_text(1,fVar6,fVar5,0,uVar8,pcVar7,uVar13);
    epoch = epoch + *(int *)(puVar3 + 4);
  }
  if (((*DAT_0801a73c & 1) == 0) && ((DAT_0801a73c[0xc] & 1) != 0)) {
    uVar8 = 0;
    puVar19 = DAT_0801a73c;
    while ((uVar8 < 7 && (*(int *)(DAT_0801a7c8 + 0xc) != 1))) {
      iVar14 = DAT_0801a7c0 + uVar8 * 0x14;
      uVar4 = *(uint *)(iVar14 + 0x1c0) & 0xffff;
      if ((*(int *)(iVar14 + 0x1d0) == 1) &&
         ((puVar19[1] == 0 ||
          ((uVar4 <= *(ushort *)(DAT_0801a7c8 + 0x38) && (*(ushort *)(DAT_0801a7c8 + 0x3a) <= uVar4)
           ))))) {
        fVar5 = *(float *)((int)layout + 0x14);
        fVar12 = *(float *)((int)layout + 0x1c);
        fVar9 = 0.0;
        fVar6 = u32_to_f32(uVar4);
        fVar6 = pdf_plot_map_y(fVar6,fVar9,fVar12,fVar5);
        pdf_draw_dashed_line
                  (1.0,*(float *)((int)layout + 0x40),fVar6,*(float *)((int)layout + 0x44),fVar6,
                   DAT_0801a7c4);
      }
      uVar8 = uVar8 + 1;
    }
  }
  return 1;
}


/* @0801a544 pdf_plot_next_sample OK */

int __stdcall_softfp pdf_plot_next_sample(L434_PlotPoint *point,uint *first)

{
  int *piVar1;
  int iVar2;
  float fVar3;
  uint *local_20;
  uint local_1c;
  int local_18;
  
  local_18 = 0;
  local_1c = 0;
  local_20 = first;
  mem_fill_bytes(&local_20,2,0);
  piVar1 = DAT_0801a7cc;
  if (*DAT_0801a7cc == 0) {
    iVar2 = log_iterate_sample(*first,(ushort *)&local_20,&local_1c);
    do {
      if ((iVar2 != 1) || ((int)(((uint)local_20 >> 0xd) << 0x1f) < 0)) goto LAB_0801a58c;
      iVar2 = log_iterate_sample(0,(ushort *)&local_20,&local_1c);
    } while (*piVar1 != 1);
    iVar2 = 0;
LAB_0801a58c:
    if ((iVar2 == 1) && ((int)(((uint)local_20 >> 0xd) << 0x1f) < 0)) {
      point->reserved = 0;
      local_18 = iVar2;
      fVar3 = u32_to_f32((uint)local_20 & 0xfff);
      fVar3 = f32_div(fVar3,DAT_0801a7d0);
      point->value = fVar3;
      point->sample_time = local_1c;
      point->kind = 2;
      point->first = *first;
    }
    else {
      local_18 = 0;
    }
    *first = 0;
  }
  return local_18;
}


/* @0801a5dc pdf_plot_begin_series OK */

int __stdcall_softfp pdf_plot_begin_series(L434_PlotPoint *point,void *layout)

{
  float fVar1;
  float fVar2;
  float height;
  float base;
  
  fVar1 = u32_to_f32(point->index);
  fVar1 = f32_mul(fVar1,*(float *)((int)layout + 0x4c));
  fVar1 = f32_add(fVar1,*(float *)((int)layout + 0x10));
  base = *(float *)((int)layout + 0x14);
  height = *(float *)((int)layout + 0x1c);
  fVar2 = f32_mul(DAT_0801a7d0,point->value);
  fVar2 = pdf_plot_map_y(fVar2,0.0,height,base);
  if (point->kind == 2) {
    pdf_path_begin(1.0,DAT_0801a8f4);
    pdf_path_start_point(fVar1,fVar2);
  }
  return 0;
}


/* @0801a638 pdf_plot_continue_series OK */

int __stdcall_softfp pdf_plot_continue_series(L434_PlotPoint *point,void *layout)

{
  float fVar1;
  float fVar2;
  float height;
  float base;
  
  fVar1 = u32_to_f32(point->index);
  fVar1 = f32_mul(fVar1,*(float *)((int)layout + 0x4c));
  fVar1 = f32_add(fVar1,*(float *)((int)layout + 0x10));
  base = *(float *)((int)layout + 0x14);
  height = *(float *)((int)layout + 0x1c);
  fVar2 = f32_mul(DAT_0801a7d0,point->value);
  fVar2 = pdf_plot_map_y(fVar2,0.0,height,base);
  if (point->kind == 2) {
    pdf_path_line_to(fVar1,fVar2);
  }
  return 0;
}


/* @0801a684 pdf_plot_end_series OK */

int __stdcall_softfp pdf_plot_end_series(L434_PlotPoint *point,void *layout)

{
  float fVar1;
  float fVar2;
  float height;
  float base;
  
  fVar1 = u32_to_f32(point->index);
  fVar1 = f32_mul(fVar1,*(float *)((int)layout + 0x4c));
  fVar1 = f32_add(fVar1,*(float *)((int)layout + 0x10));
  base = *(float *)((int)layout + 0x14);
  height = *(float *)((int)layout + 0x1c);
  fVar2 = f32_mul(DAT_0801a7d0,point->value);
  fVar2 = pdf_plot_map_y(fVar2,0.0,height,base);
  if (point->kind == 2) {
    pdf_path_line_and_move(fVar1,fVar2);
    pdf_path_close_stroke();
  }
  return 0;
}


/* @0801a6d8 pdf_plot_check_empty OK */

void __stdcall_softfp pdf_plot_check_empty(void)

{
  if (*(int *)(DAT_0801a9b0[10] + 0x108) == 2) {
    return;
  }
  if (*DAT_0801a9b0 == 0) {
    diagnostic_record(0xcf,DAT_0801a9f4);
  }
  return;
}


/* @0801a700 pdf_text_empty_hook OK */

void __stdcall_softfp pdf_text_empty_hook(void)

{
  return;
}


/* @0801a702 pdf_info_line OK */

void __stdcall_softfp pdf_info_line(uint row,float y,char *text,uint limit)

{
  float fVar1;
  float y_00;
  uint size;
  
  size = 9;
  fVar1 = f32_add(DAT_0801a9f8,y);
  y_00 = u32_to_f32(row * 0xb);
  fVar1 = f32_sub(fVar1,y_00);
  pdf_draw_text(1,*(float *)(DAT_0801a9fc + 0x14),fVar1,0,size,text,limit);
  return;
}


/* @0801a748 pdf_info_cell OK */

void __stdcall_softfp pdf_info_cell(uint index,float y,char *text,uint limit)

{
  float fVar1;
  float y_00;
  uint uVar2;
  float y_01;
  
  y_01 = *(float *)(DAT_0801a9fc + 0x14);
  fVar1 = f32_add(DAT_0801a9f8,y);
  y_00 = u32_to_f32((index >> 2) * 0xb);
  fVar1 = f32_sub(fVar1,y_00);
  uVar2 = index & 3;
  if (uVar2 == 1) {
    y_01 = f32_add(DAT_0801aa30,y_01);
  }
  else if (uVar2 != 0) {
    if (uVar2 == 3) {
      y_01 = f32_add(DAT_0801aa88,y_01);
    }
    else if (uVar2 < 3) {
      y_01 = f32_add(DAT_0801aa34,y_01);
    }
  }
  pdf_draw_text(1,y_01,fVar1,0,9,text,limit);
  return;
}


/* @0801a7d4 pdf_table_cell OK */

void __stdcall_softfp
pdf_table_cell(int use_hex,uint layout,uint index,float y,char *text,uint limit)

{
  float x;
  float fVar1;
  uint uVar2;
  float y_00;
  ulonglong uVar3;
  
  y_00 = *(float *)(DAT_0801a9fc + 0x14);
  x = f32_add(DAT_0801a9f8,y);
  if (layout == 0) {
LAB_0801a7fa:
    fVar1 = u32_to_f32((index >> 2) * 0xb);
    x = f32_sub(x,fVar1);
  }
  else if (layout == 2) {
    uVar3 = unsigned_divmod(index,5);
    fVar1 = u32_to_f32((int)uVar3 * 0xb);
    x = f32_sub(x,fVar1);
  }
  else if (layout < 2) {
    uVar3 = unsigned_divmod(index,6);
    fVar1 = u32_to_f32((int)uVar3 * 0xb);
    x = f32_sub(x,fVar1);
  }
  else if (layout == 3) goto LAB_0801a7fa;
  if (layout == 0) {
LAB_0801a856:
    uVar2 = index & 3;
    if (uVar2 == 1) {
LAB_0801a8b4:
      y_00 = f32_add(DAT_0801aa94,y_00);
      goto LAB_0801a8d6;
    }
    if (uVar2 == 0) goto LAB_0801a8d6;
    if (uVar2 == 3) goto LAB_0801a88c;
    if (2 < uVar2) goto LAB_0801a8d6;
  }
  else {
    if (layout == 2) {
      uVar3 = unsigned_divmod(index,5);
      uVar2 = (uint)(uVar3 >> 0x20);
      if (uVar2 != 1) {
        if (uVar2 == 0) goto LAB_0801a8d6;
        if (uVar2 != 3) {
          if (2 < uVar2) {
            if (uVar2 != 4) goto LAB_0801a8d6;
LAB_0801a8cc:
            y_00 = f32_add(DAT_0801aa9c,y_00);
            goto LAB_0801a8d6;
          }
          goto LAB_0801a866;
        }
LAB_0801a88c:
        y_00 = f32_add(DAT_0801aa90,y_00);
        goto LAB_0801a8d6;
      }
      goto LAB_0801a8b4;
    }
    if (1 < layout) {
      if (layout != 3) goto LAB_0801a8d6;
      goto LAB_0801a856;
    }
    uVar3 = unsigned_divmod(index,6);
    uVar2 = (uint)(uVar3 >> 0x20);
    if (uVar2 == 1) goto LAB_0801a8b4;
    if (uVar2 == 0) goto LAB_0801a8d6;
    if (uVar2 != 3) {
      if (uVar2 < 3) {
        y_00 = f32_add(DAT_0801aa98,y_00);
        goto LAB_0801a8d6;
      }
      if (uVar2 == 5) goto LAB_0801a8cc;
      if (4 < uVar2) goto LAB_0801a8d6;
      goto LAB_0801a88c;
    }
  }
LAB_0801a866:
  y_00 = f32_add(DAT_0801aa8c,y_00);
LAB_0801a8d6:
  pdf_draw_text(use_hex,y_00,x,0,9,text,limit);
  return;
}


/* @0801a8f8 pdf_plot_map_x OK */

float __stdcall_softfp pdf_plot_map_x(uint index,float width,float left)

{
  float fVar1;
  uint uVar2;
  float fVar3;
  
  fVar1 = u32_to_f32(index);
  fVar1 = f32_mul(fVar1,width);
  if (*DAT_0801a9b0 < 0xc9) {
    uVar2 = mul32_low(DAT_0801a9b0[9],200);
    fVar3 = u32_to_f32(uVar2);
    fVar1 = f32_div(fVar1,fVar3);
  }
  else {
    uVar2 = mul32_low(DAT_0801a9b0[9],*DAT_0801a9b0);
    fVar3 = u32_to_f32(uVar2);
    fVar1 = f32_div(fVar1,fVar3);
  }
  fVar1 = f32_add(fVar1,left);
  return fVar1;
}


/* @0801a940 pdf_plot_map_y OK */

float __stdcall_softfp pdf_plot_map_y(float value,float offset,float height,float base)

{
  ushort *puVar1;
  float fVar2;
  float fVar3;
  float x;
  
  puVar1 = DAT_0801aaa0;
  fVar2 = u32_to_f32((uint)DAT_0801aaa0[1]);
  fVar3 = f32_sub(value,fVar2);
  fVar3 = f32_mul(height,fVar3);
  x = u32_to_f32((uint)*puVar1);
  fVar2 = f32_sub(x,fVar2);
  fVar2 = f32_div(fVar3,fVar2);
  fVar3 = f32_add(offset,base);
  fVar2 = f32_add(fVar3,fVar2);
  return fVar2;
}


/* @0801a98c pdf_path_begin OK */

void __stdcall_softfp pdf_path_begin(float width,char *dash)

{
  char *dest;
  double dVar1;
  
  dest = DAT_0801aaa4;
  dVar1 = f32_to_f64(width);
  format_to_string(dest,DAT_0801aaa8,SUB84(dVar1,0),(int)((ulonglong)dVar1 >> 0x20),dash);
  pdf_emit_string(dest);
  pdf_emit_string((char *)BYTE_ARRAY_0801aaac);
  return;
}


/* @0801a9b4 pdf_path_start_point OK */

void __stdcall_softfp pdf_path_start_point(float x,float y)

{
  char *text;
  double dVar1;
  double dVar2;
  
  dVar1 = f32_to_f64(x);
  dVar2 = f32_to_f64(y);
  text = DAT_0801aaa4;
  format_to_string(DAT_0801aaa4,DAT_0801aab0,SUB84(dVar1,0),(int)((ulonglong)dVar1 >> 0x20),dVar2,
                   dVar1,dVar2);
  pdf_emit_string(text);
  pdf_emit_string((char *)BYTE_ARRAY_0801aaac);
  return;
}


/* @0801aa00 pdf_path_line_to OK */

void __stdcall_softfp pdf_path_line_to(float x,float y)

{
  char *dest;
  double dVar1;
  double dVar2;
  
  dest = DAT_0801aaa4;
  dVar1 = f32_to_f64(y);
  dVar2 = f32_to_f64(x);
  format_to_string(dest,DAT_0801aab4,SUB84(dVar2,0),(int)((ulonglong)dVar2 >> 0x20),dVar1);
  pdf_emit_string(dest);
  pdf_emit_string((char *)BYTE_ARRAY_0801aaac);
  return;
}


/* @0801aa38 pdf_path_line_and_move OK */

void __stdcall_softfp pdf_path_line_and_move(float x,float y)

{
  char *text;
  double dVar1;
  double dVar2;
  
  dVar1 = f32_to_f64(x);
  dVar2 = f32_to_f64(y);
  text = DAT_0801aaa4;
  format_to_string(DAT_0801aaa4,DAT_0801aab8,SUB84(dVar1,0),(int)((ulonglong)dVar1 >> 0x20),dVar2,
                   dVar1,dVar2);
  pdf_emit_string(text);
  pdf_emit_string((char *)BYTE_ARRAY_0801aaac);
  return;
}


/* @0801aa76 pdf_path_close_stroke OK */

void __stdcall_softfp pdf_path_close_stroke(void)

{
  pdf_emit_string(DAT_0801aabc);
  pdf_emit_string((char *)BYTE_ARRAY_0801aaac);
  return;
}


/* @0801aac0 pdf_draw_alarm_stamp OK */

void __stdcall_softfp pdf_draw_alarm_stamp(float x,float y,int status)

{
  char *format;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float x_00;
  float x_01;
  float x_02;
  float x_03;
  float fVar7;
  double dVar8;
  double dVar9;
  uint uVar10;
  char *pcVar11;
  uint uVar12;
  
  fVar1 = f32_add(DAT_0801ae74,x);
  fVar2 = f32_add(DAT_0801ae78,y);
  fVar3 = f32_add(DAT_0801ae7c,fVar2);
  fVar3 = f32_add(fVar3,DAT_0801ae80);
  fVar4 = f32_add(DAT_0801ae84,fVar1);
  *(float *)(DAT_0801ae88 + 0x20) = fVar4;
  pdf_draw_rectangle(0.5,fVar1,fVar2,DAT_0801ae8c,DAT_0801ae8c);
  pdf_emit_string(DAT_0801ae90);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  fVar4 = f32_add(2.0,fVar1);
  pcVar11 = DAT_0801aeac;
  fVar5 = f32_add(2.0,fVar2);
  dVar8 = f32_to_f64(fVar5);
  dVar9 = f32_to_f64(fVar4);
  format_to_string(pcVar11,DAT_0801aeb0,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
  pdf_emit_string(pcVar11);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  fVar5 = f32_add(DAT_0801aeb4,fVar1);
  format = DAT_0801aeb8;
  fVar6 = f32_add(2.0,fVar2);
  dVar8 = f32_to_f64(fVar6);
  dVar9 = f32_to_f64(fVar5);
  format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
  pdf_emit_string(pcVar11);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  fVar6 = f32_add(32.0,fVar2);
  x_00 = f32_add(DAT_0801aebc,fVar1);
  dVar8 = f32_to_f64(fVar6);
  dVar9 = f32_to_f64(x_00);
  format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
  pdf_emit_string(pcVar11);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  x_01 = f32_add(DAT_0801aebc,fVar2);
  dVar8 = f32_to_f64(x_01);
  dVar9 = f32_to_f64(x_00);
  format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
  pdf_emit_string(pcVar11);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  x_02 = f32_add(32.0,fVar1);
  dVar8 = f32_to_f64(x_01);
  dVar9 = f32_to_f64(x_02);
  format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
  pdf_emit_string(pcVar11);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  x_03 = f32_add(DAT_0801aeb4,fVar2);
  dVar8 = f32_to_f64(x_03);
  dVar9 = f32_to_f64(fVar4);
  format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
  pdf_emit_string(pcVar11);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  pdf_emit_string((char *)BYTE_ARRAY_0801aec0);
  pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
  if (status == 1) {
    pdf_emit_string(DAT_0801ae90);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar7 = f32_add(DAT_0801aec4,fVar2);
    dVar8 = f32_to_f64(fVar7);
    fVar7 = f32_add(DAT_0801aec8,fVar1);
    dVar9 = f32_to_f64(fVar7);
    format_to_string(pcVar11,DAT_0801aeb0,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    dVar8 = f32_to_f64(x_01);
    dVar9 = f32_to_f64(fVar5);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    dVar8 = f32_to_f64(x_01);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    dVar8 = f32_to_f64(fVar6);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar4 = f32_add(DAT_0801b078,fVar2);
    dVar8 = f32_to_f64(fVar4);
    fVar4 = f32_add(DAT_0801b07c,fVar1);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar4 = f32_add(DAT_0801b07c,fVar2);
    dVar8 = f32_to_f64(fVar4);
    fVar4 = f32_add(DAT_0801b078,fVar1);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,DAT_0801aeb0,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar4 = f32_add(2.0,fVar2);
    dVar8 = f32_to_f64(fVar4);
    dVar9 = f32_to_f64(x_02);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    dVar8 = f32_to_f64(fVar4);
    dVar9 = f32_to_f64(x_00);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    dVar8 = f32_to_f64(x_03);
    dVar9 = f32_to_f64(x_00);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar2 = f32_add(DAT_0801aec8,fVar2);
    dVar8 = f32_to_f64(fVar2);
    fVar2 = f32_add(DAT_0801aec4,fVar1);
    dVar9 = f32_to_f64(fVar2);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    pdf_emit_string((char *)BYTE_ARRAY_0801aec0);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar2 = DAT_0801b0f4;
    if ((((*(int *)(pcVar11 + 0x118) != 1) && (fVar2 = DAT_0801b124, DAT_0801b120[1] != 1)) &&
        (fVar2 = DAT_0801b128, DAT_0801b120[2] != 1)) &&
       (fVar2 = DAT_0801b15c, DAT_0801b120[3] == 1)) {
      fVar2 = DAT_0801b158;
    }
    uVar12 = 10;
    uVar10 = 0xe;
    pcVar11 = DAT_0801b160;
    fVar2 = f32_add(fVar2,DAT_0801b254);
    fVar2 = f32_mul(fVar2,0.5);
    fVar1 = f32_sub(fVar1,fVar2);
    pdf_draw_text(1,fVar1,fVar3,1,uVar10,pcVar11,uVar12);
  }
  else {
    pdf_emit_string(DAT_0801ae90);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar5 = f32_add(DAT_0801b164,fVar2);
    dVar8 = f32_to_f64(fVar5);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,DAT_0801b168,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar5 = f32_add(DAT_0801b1f0,fVar2);
    dVar8 = f32_to_f64(fVar5);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar4 = f32_add(DAT_0801b1f4,fVar2);
    dVar8 = f32_to_f64(fVar4);
    fVar4 = f32_add(4.0,fVar1);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar4 = f32_add(DAT_0801b164,fVar1);
    dVar8 = f32_to_f64(fVar5);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar2 = f32_add(DAT_0801b258,fVar2);
    dVar8 = f32_to_f64(fVar2);
    dVar9 = f32_to_f64(fVar4);
    format_to_string(pcVar11,format,SUB84(dVar9,0),(int)((ulonglong)dVar9 >> 0x20),dVar8);
    pdf_emit_string(pcVar11);
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    pdf_emit_string((char *)(BYTE_ARRAY_0801b2b2 + 2));
    pdf_emit_string((char *)BYTE_ARRAY_0801aea8);
    fVar2 = DAT_0801b2b8;
    if (((*DAT_0801b120 != 1) && (fVar2 = DAT_0801b2bc, DAT_0801b120[1] != 1)) &&
       ((fVar2 = DAT_0801b2c0, DAT_0801b120[2] != 1 && (fVar2 = DAT_0801b2c8, DAT_0801b120[3] == 1))
       )) {
      fVar2 = DAT_0801b2c4;
    }
    uVar12 = 10;
    uVar10 = 0xe;
    pcVar11 = DAT_0801b2cc;
    fVar2 = f32_add(fVar2,DAT_0801b254);
    fVar2 = f32_mul(fVar2,0.5);
    fVar1 = f32_sub(fVar1,fVar2);
    pdf_draw_text(1,fVar1,fVar3,1,uVar10,pcVar11,uVar12);
  }
  return;
}


/* @0801b080 pdf_begin_text OK */

void __stdcall_softfp pdf_begin_text(float x,float y,int emphasis,uint size)

{
  char *dest;
  uint offset;
  
  if ((*DAT_0801b2d0 == 1) && (emphasis == 1)) {
    pdf_emit_string(DAT_0801b2d4);
  }
  else {
    pdf_emit_string(DAT_0801b2d8);
  }
  dest = DAT_0801b2dc;
  f32_to_f64(y);
  f32_to_f64(x);
  offset = format_to_string(dest,DAT_0801b2e0,size);
  if ((*(int *)(dest + 0x128) == 0) && (emphasis == 1)) {
    string_append_limited(DAT_0801b2e4,dest,offset,0x3f);
  }
  pdf_emit_string(dest);
  pdf_text_empty_hook();
  return;
}


/* @0801b0f8 pdf_show_text OK */

void __stdcall_softfp pdf_show_text(int use_hex,char *text,uint limit)

{
  char *text_00;
  
  text_00 = DAT_0801b2dc;
  if (use_hex == 1) {
    pdf_emit_hex_text(text,limit);
    return;
  }
  format_to_string(DAT_0801b2dc,DAT_0801b2e8,text);
  pdf_emit_string(text_00);
  return;
}


/* @0801b12c pdf_end_text OK */

void __stdcall_softfp pdf_end_text(int emphasis)

{
  if ((*DAT_0801b2d0 == 0) && (emphasis == 1)) {
    pdf_emit_string(DAT_0801b2ec);
    pdf_emit_string((char *)BYTE_ARRAY_0801b2f0);
    return;
  }
  pdf_emit_string((char *)(BYTE_ARRAY_0801b2f0 + 4));
  pdf_emit_string((char *)BYTE_ARRAY_0801b2f0);
  return;
}


/* @0801b16c pdf_draw_text OK */

void __stdcall_softfp
pdf_draw_text(int use_hex,float x,float y,int emphasis,uint size,char *text,uint limit)

{
  pdf_begin_text(x,y,emphasis,size);
  pdf_show_text(use_hex,text,limit);
  pdf_end_text(emphasis);
  return;
}


/* @0801b194 pdf_draw_line OK */

void __stdcall_softfp pdf_draw_line(float width,float x1,float y1,float x2,float y2)

{
  char *dest;
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  
  dest = DAT_0801b2dc;
  dVar1 = f32_to_f64(y2);
  dVar2 = f32_to_f64(x2);
  dVar3 = f32_to_f64(y1);
  dVar4 = f32_to_f64(x1);
  dVar5 = f32_to_f64(width);
  format_to_string(dest,DAT_0801b2f8,SUB84(dVar5,0),(int)((ulonglong)dVar5 >> 0x20),dVar4,dVar3,
                   dVar2,dVar1);
  pdf_emit_string(dest);
  pdf_emit_string((char *)BYTE_ARRAY_0801b2f0);
  pdf_text_empty_hook();
  return;
}


/* @0801b1f8 pdf_draw_dashed_line OK */

void __stdcall_softfp
pdf_draw_dashed_line(float width,float x1,float y1,float x2,float y2,char *dash)

{
  char *dest;
  double dVar1;
  
  dest = DAT_0801b2dc;
  f32_to_f64(y2);
  f32_to_f64(x2);
  f32_to_f64(y1);
  f32_to_f64(x1);
  dVar1 = f32_to_f64(width);
  format_to_string(dest,DAT_0801b2fc,SUB84(dVar1,0),(int)((ulonglong)dVar1 >> 0x20),dash);
  pdf_emit_string(dest);
  pdf_emit_string((char *)BYTE_ARRAY_0801b2f0);
  return;
}


/* @0801b25c pdf_draw_rectangle OK */

void __stdcall_softfp pdf_draw_rectangle(float stroke,float x,float y,float width,float height)

{
  char *dest;
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  
  dest = DAT_0801b2dc;
  dVar1 = f32_to_f64(height);
  dVar2 = f32_to_f64(width);
  dVar3 = f32_to_f64(y);
  dVar4 = f32_to_f64(x);
  dVar5 = f32_to_f64(stroke);
  format_to_string(dest,DAT_0801b300,SUB84(dVar5,0),(int)((ulonglong)dVar5 >> 0x20),dVar4,dVar3,
                   dVar2,dVar1);
  pdf_emit_string(dest);
  pdf_emit_string((char *)BYTE_ARRAY_0801b2f0);
  return;
}


/* @0801b304 mem_fill_bytes OK */

void __stdcall_softfp mem_fill_bytes(void *dst,uint count,int value)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar1 = value << 0x18 | (value & 0xffU) << 0x10;
  uVar2 = uVar1 | uVar1 >> 0x10;
  while( true ) {
    if (count == 0) {
      return;
    }
    if (((uint)dst & 3) == 0) break;
    *(char *)dst = (char)value;
    dst = (void *)((int)dst + 1);
    count = count - 1;
  }
  while (0xf < count) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    *(uint *)((int)dst + 8) = uVar2;
    *(uint *)((int)dst + 0xc) = uVar2;
    dst = (void *)((int)dst + 0x10);
    count = count - 0x10;
  }
  if ((count - 0x10 & 8) != 0) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    dst = (void *)((int)dst + 8);
  }
  if ((int)(count << 0x1d) < 0) {
    *(uint *)dst = uVar2;
    dst = (void *)((int)dst + 4);
  }
  bVar3 = (int)(count * -0x80000000) < 0;
  if ((count << 0x1d & 0x40000000) != 0) {
    *(short *)dst = (short)(uVar1 >> 0x10);
    dst = (void *)((int)dst + 2);
    bVar3 = count * -0x80000000 != 0;
  }
  if (bVar3) {
    *(char *)dst = (char)value;
  }
  return;
}


/* @0801b324 mem_zero_aligned OK */

void __stdcall_softfp mem_zero_aligned(void *dst,uint count)

{
  bool bVar1;
  
  while (0xf < count) {
    *(undefined4 *)dst = 0;
    *(undefined4 *)((int)dst + 4) = 0;
    *(undefined4 *)((int)dst + 8) = 0;
    *(undefined4 *)((int)dst + 0xc) = 0;
    dst = (void *)((int)dst + 0x10);
    count = count - 0x10;
  }
  if ((count - 0x10 & 8) != 0) {
    *(undefined4 *)dst = 0;
    *(undefined4 *)((int)dst + 4) = 0;
    dst = (void *)((int)dst + 8);
  }
  if ((int)(count << 0x1d) < 0) {
    *(undefined4 *)dst = 0;
    dst = (void *)((int)dst + 4);
  }
  bVar1 = (int)(count * -0x80000000) < 0;
  if ((count << 0x1d & 0x40000000) != 0) {
    *(undefined2 *)dst = 0;
    dst = (void *)((int)dst + 2);
    bVar1 = count * -0x80000000 != 0;
  }
  if (bVar1) {
    *(undefined1 *)dst = 0;
  }
  return;
}


/* @0801b328 mem_fill_aligned OK */

void __stdcall_softfp mem_fill_aligned(void *dst,uint count,int value)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar1 = value << 0x18 | (value & 0xffU) << 0x10;
  uVar2 = uVar1 | uVar1 >> 0x10;
  while (0xf < count) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    *(uint *)((int)dst + 8) = uVar2;
    *(uint *)((int)dst + 0xc) = uVar2;
    dst = (void *)((int)dst + 0x10);
    count = count - 0x10;
  }
  if ((count - 0x10 & 8) != 0) {
    *(uint *)dst = uVar2;
    *(uint *)((int)dst + 4) = uVar2;
    dst = (void *)((int)dst + 8);
  }
  if ((int)(count << 0x1d) < 0) {
    *(uint *)dst = uVar2;
    dst = (void *)((int)dst + 4);
  }
  bVar3 = (int)(count * -0x80000000) < 0;
  if ((count << 0x1d & 0x40000000) != 0) {
    *(short *)dst = (short)(uVar1 >> 0x10);
    dst = (void *)((int)dst + 2);
    bVar3 = count * -0x80000000 != 0;
  }
  if (bVar3) {
    *(char *)dst = (char)value;
  }
  return;
}


/* @0801b362 f32_add OK */

float __stdcall_softfp f32_add(float x,float y)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  float fVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  
  if ((int)((uint)x ^ (uint)y) < 0) {
    fVar5 = -y;
    iVar6 = (int)x - (int)fVar5;
    if ((uint)x < (uint)fVar5) {
      fVar5 = (float)((int)fVar5 + iVar6);
      x = -(float)((int)x - iVar6);
    }
    uVar7 = (int)fVar5 * 0x100 | 0x80000000;
    uVar3 = (uint)ABS(x) >> 0x17;
    uVar2 = (uint)ABS(fVar5) >> 0x17;
    if (uVar2 == 0) {
      if (uVar3 == 0) {
        x = 0.0;
      }
    }
    else if (uVar3 == 0xff) {
      if (uVar2 == 0xff) {
        x = -NAN;
      }
    }
    else {
      bVar1 = uVar3 - uVar2 < (uint)(0xfe < uVar3);
      iVar6 = (uVar3 - uVar2) - (uint)(0xfe >= uVar3);
      if (uVar2 < uVar3 || bVar1) {
        if ((uVar2 < uVar3 || bVar1) && iVar6 != 0) {
          if (0x18 < iVar6) {
            return x;
          }
          uVar3 = uVar7 >> (iVar6 + 2U & 0xff);
          uVar2 = iVar6 + 2U & 0x1f;
          uVar7 = ((int)x << 8 | 0x80000000U) -
                  (uVar3 * 2 + (uint)((uVar7 >> uVar2 | uVar7 << 0x20 - uVar2) != uVar3));
          if (-1 < (int)uVar7) {
            uVar7 = uVar7 * 2 & 0x7fffffff;
          }
          return (float)((uVar7 >> 8) + (((uint)x >> 0x17) - 1) * 0x800000 +
                        (uint)(0x80000000 < uVar7 * 0x1000000 ||
                              uVar7 * 0x1000000 + 0x80000000 < (uint)((uVar7 & 0x100) != 0)));
        }
        uVar2 = (int)x * 0x200 - uVar7;
        if (uVar7 <= (uint)((int)x * 0x200)) {
          return (float)((uVar2 >> 9) + ((uint)x & 0xff800000) +
                        (uint)(0x80000000 < (uint)((int)fVar5 * -0x80000000) ||
                              (int)fVar5 * -0x80000000 + 0x80000000U < (uint)((uVar2 & 0x200) != 0))
                        );
        }
      }
      else {
        uVar2 = (int)x * 0x200 + (int)fVar5 * -0x200;
        if (uVar2 == 0) {
          return 0.0;
        }
      }
      uVar4 = 1;
      uVar7 = uVar2 >> 1;
      do {
        uVar2 = uVar7;
        uVar4 = uVar4 + 1;
        uVar7 = uVar2 * 2;
      } while (-1 < (int)uVar7);
      if (uVar3 < uVar4) {
        x = (float)(((uint)x >> 0x17 & 0x100) << 0x17);
      }
      else {
        x = (float)(((uVar2 & 0x7fffffff) >> 7) + (((uint)x >> 0x17) - uVar4) * 0x800000);
      }
    }
  }
  else {
    iVar6 = (int)x - (int)y;
    if ((uint)x < (uint)y) {
      x = (float)((int)x - iVar6);
      y = (float)((int)y + iVar6);
    }
    if ((((uint)ABS(y) >> 0x17 != 0) && ((uint)ABS(x) >> 0x17 != 0xff)) &&
       (uVar7 = ((uint)ABS(x) >> 0x17) - ((uint)ABS(y) >> 0x17), (int)uVar7 < 0x19)) {
      uVar3 = (int)y << 8 | 0x80000000;
      iVar6 = ((uint)x >> 0x17) - 1;
      uVar2 = (int)x << 8 | 0x80000000;
      uVar4 = uVar3 >> (uVar7 & 0xff);
      uVar8 = uVar2 + uVar4;
      if (CARRY4(uVar2,uVar4)) {
        uVar8 = uVar8 >> 1;
        iVar6 = ((uint)x >> 0x17) + 1;
      }
      uVar7 = (uVar3 << (0x19 - uVar7 & 0xff)) >> 7 | uVar8 << 0x18;
      x = (float)((uVar8 >> 8) + iVar6 * 0x800000 +
                 (uint)(0x80000000 < uVar7 || uVar7 + 0x80000000 < (uint)((uVar8 & 0x100) != 0)));
      if (0xfe < (uint)ABS(x) >> 0x17) {
        x = (float)((uint)x & 0xff800000);
      }
    }
  }
  return x;
}


/* @0801b3d2 f32_sub OK */

float __stdcall_softfp f32_sub(float x,float y)

{
  bool bVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  if ((int)((uint)x ^ (uint)y) < 0) {
    fVar2 = -y;
    iVar5 = (int)x - (int)fVar2;
    if ((uint)x < (uint)fVar2) {
      x = (float)((int)x - iVar5);
      fVar2 = (float)((int)fVar2 + iVar5);
    }
    if ((((uint)ABS(fVar2) >> 0x17 != 0) && ((uint)ABS(x) >> 0x17 != 0xff)) &&
       (uVar3 = ((uint)ABS(x) >> 0x17) - ((uint)ABS(fVar2) >> 0x17), (int)uVar3 < 0x19)) {
      uVar7 = (int)fVar2 << 8 | 0x80000000;
      iVar5 = ((uint)x >> 0x17) - 1;
      uVar6 = (int)x << 8 | 0x80000000;
      uVar4 = uVar7 >> (uVar3 & 0xff);
      uVar8 = uVar6 + uVar4;
      if (CARRY4(uVar6,uVar4)) {
        uVar8 = uVar8 >> 1;
        iVar5 = ((uint)x >> 0x17) + 1;
      }
      uVar3 = (uVar7 << (0x19 - uVar3 & 0xff)) >> 7 | uVar8 << 0x18;
      x = (float)((uVar8 >> 8) + iVar5 * 0x800000 +
                 (uint)(0x80000000 < uVar3 || uVar3 + 0x80000000 < (uint)((uVar8 & 0x100) != 0)));
      if (0xfe < (uint)ABS(x) >> 0x17) {
        x = (float)((uint)x & 0xff800000);
      }
    }
  }
  else {
    iVar5 = (int)x - (int)y;
    if ((uint)x < (uint)y) {
      y = (float)((int)y + iVar5);
      x = -(float)((int)x - iVar5);
    }
    uVar3 = (int)y * 0x100 | 0x80000000;
    uVar7 = (uint)ABS(x) >> 0x17;
    uVar6 = (uint)ABS(y) >> 0x17;
    if (uVar6 == 0) {
      if (uVar7 == 0) {
        x = 0.0;
      }
    }
    else if (uVar7 == 0xff) {
      if (uVar6 == 0xff) {
        x = -NAN;
      }
    }
    else {
      bVar1 = uVar7 - uVar6 < (uint)(0xfe < uVar7);
      iVar5 = (uVar7 - uVar6) - (uint)(0xfe >= uVar7);
      if (uVar6 < uVar7 || bVar1) {
        if ((uVar6 < uVar7 || bVar1) && iVar5 != 0) {
          if (0x18 < iVar5) {
            return x;
          }
          uVar7 = uVar3 >> (iVar5 + 2U & 0xff);
          uVar6 = iVar5 + 2U & 0x1f;
          uVar3 = ((int)x << 8 | 0x80000000U) -
                  (uVar7 * 2 + (uint)((uVar3 >> uVar6 | uVar3 << 0x20 - uVar6) != uVar7));
          if (-1 < (int)uVar3) {
            uVar3 = uVar3 * 2 & 0x7fffffff;
          }
          return (float)((uVar3 >> 8) + (((uint)x >> 0x17) - 1) * 0x800000 +
                        (uint)(0x80000000 < uVar3 * 0x1000000 ||
                              uVar3 * 0x1000000 + 0x80000000 < (uint)((uVar3 & 0x100) != 0)));
        }
        uVar6 = (int)x * 0x200 - uVar3;
        if (uVar3 <= (uint)((int)x * 0x200)) {
          return (float)((uVar6 >> 9) + ((uint)x & 0xff800000) +
                        (uint)(0x80000000 < (uint)((int)y * -0x80000000) ||
                              (int)y * -0x80000000 + 0x80000000U < (uint)((uVar6 & 0x200) != 0)));
        }
      }
      else {
        uVar6 = (int)x * 0x200 + (int)y * -0x200;
        if (uVar6 == 0) {
          return 0.0;
        }
      }
      uVar4 = 1;
      uVar3 = uVar6 >> 1;
      do {
        uVar6 = uVar3;
        uVar4 = uVar4 + 1;
        uVar3 = uVar6 * 2;
      } while (-1 < (int)uVar3);
      if (uVar7 < uVar4) {
        x = (float)(((uint)x >> 0x17 & 0x100) << 0x17);
      }
      else {
        x = (float)(((uVar6 & 0x7fffffff) >> 7) + (((uint)x >> 0x17) - uVar4) * 0x800000);
      }
    }
  }
  return x;
}


/* @0801b482 append_byte_advance_cursor OK */

void __stdcall_softfp append_byte_advance_cursor(uchar **cursor,uint value)

{
  uchar *puVar1;
  
  puVar1 = *cursor;
  *cursor = puVar1 + 1;
  *puVar1 = (uchar)value;
  return;
}


/* @0801b48c f32_trunc_u32_sat OK */

uint __stdcall_softfp f32_trunc_u32_sat(float x)

{
  int iVar1;
  uint uVar2;
  
  if ((!CARRY4((uint)x,(uint)x)) && (iVar1 = ((uint)ABS(x) >> 0x17) - 0x7f, -1 < iVar1)) {
    uVar2 = 0x1f - iVar1;
    if (-1 < (int)uVar2) {
      return ((int)x << 8 | 0x80000000U) >> (uVar2 & 0xff);
    }
    return 0xffffffff;
  }
  return 0;
}


/* @0801b4b2 app_NonMaskableInt_trap WARN */

void __stdcall_softfp app_NonMaskableInt_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0801b4b4 pdf_set_recovery_flag OK */

void __stdcall_softfp pdf_set_recovery_flag(void)

{
  *DAT_0801b690 = 1;
  return;
}


/* @0801b4bc pdf_prepare_usb_report OK */

uint __stdcall_softfp pdf_prepare_usb_report(void)

{
  int *piVar1;
  uint uVar2;
  
  pdf_prepare_report_context();
  piVar1 = DAT_0801b690;
  DAT_0801b690[0xf] = 0;
  mem_fill_aligned(piVar1 + 0x71,0xa00,0);
  for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1) {
    flash_erase_with_retry(DAT_0801b694 + uVar2 * 0x80);
  }
  uVar2 = pdf_build_report_stream(0,0);
  if (*piVar1 == 1) {
    *piVar1 = 0;
  }
  return uVar2;
}


/* @0801b4fe pdf_reset_stream_cache OK */

void __stdcall_softfp pdf_reset_stream_cache(void)

{
  int iVar1;
  
  iVar1 = DAT_0801b690;
  *(undefined4 *)(DAT_0801b690 + 0x10) = 0;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  mem_fill_bytes(DAT_0801b698,0x2000,0);
  return;
}


/* @0801b516 pdf_read_report_sector OK */

int __stdcall_softfp pdf_read_report_sector(uint sector,byte *dst)

{
  uint uVar1;
  uint uVar2;
  L434_LogPage *pLVar3;
  uint divisor;
  int iVar4;
  uint uVar5;
  ulonglong uVar6;
  
  uVar1 = *DAT_0801b69c;
  divisor = *DAT_0801b6a0;
  uVar6 = unsigned_divmod(uVar1,divisor);
  uVar5 = (uint)uVar6;
  uVar6 = unsigned_divmod((divisor >> 1) + 0xdc00,divisor);
  uVar2 = (uVar5 + (int)uVar6) - 1;
  if (uVar1 != 0) {
    if (uVar5 <= sector) {
      if (sector < uVar2) {
        pLVar3 = log_page_address((divisor >> 9) * (sector - uVar5) * 2);
        mem_copy_bytes(dst,pLVar3,*DAT_0801b6a0);
      }
      else if (sector == uVar2) {
        if (*DAT_0801b6a8 == 1) {
          pLVar3 = log_page_address((sector - uVar5) * 8);
          mem_copy_bytes(dst,pLVar3,0x400);
          mem_copy_bytes(dst + 0x400,DAT_0801b694,0x400);
        }
        else {
          pLVar3 = log_page_address((sector - uVar5) * 2);
          mem_copy_bytes(dst,pLVar3,*DAT_0801b6a0);
        }
      }
      else if (*DAT_0801b6a8 == 1) {
        mem_copy_bytes(dst,(void *)((int)DAT_0801b694 + 0x400),0x600);
      }
      else {
        mem_copy_bytes(dst,(void *)((int)DAT_0801b694 + DAT_0801b8b0 + (sector - uVar2) * 0x200),
                       0x200);
      }
      iVar4 = DAT_0801b690;
      *(undefined4 *)(DAT_0801b690 + 0x10) = 0;
      *(undefined4 *)(iVar4 + 0x14) = 0;
      return uVar1;
    }
    iVar4 = *(int *)(DAT_0801b690 + 0x14);
    if (*(int *)(DAT_0801b690 + 0x10) != 0 || iVar4 != 0) {
      uVar5 = *DAT_0801b6a4;
      uVar6 = unsigned_divmod(sector,uVar5);
      if (((int)(uVar6 >> 0x20) != 0) &&
         (uVar6 = unsigned_divmod(sector,uVar5), iVar4 == (int)uVar6 + 1)) goto LAB_0801b66c;
    }
    pdf_reset_stream_cache();
    pdf_build_report_stream(sector,1);
LAB_0801b66c:
    iVar4 = DAT_0801b698;
    uVar5 = *DAT_0801b6a0;
    uVar6 = unsigned_divmod(sector,*DAT_0801b6a4);
    mem_copy_bytes(dst,(void *)(iVar4 + (int)(uVar6 >> 0x20) * uVar5),uVar5);
    return uVar1;
  }
  iVar4 = *(int *)(DAT_0801b690 + 0x14);
  if (*(int *)(DAT_0801b690 + 0x10) != 0 || iVar4 != 0) {
    uVar1 = *DAT_0801b6a4;
    uVar6 = unsigned_divmod(sector,uVar1);
    if (((int)(uVar6 >> 0x20) != 0) &&
       (uVar6 = unsigned_divmod(sector,uVar1), iVar4 == (int)uVar6 + 1)) goto LAB_0801b57c;
  }
  pdf_reset_stream_cache();
  pdf_build_report_stream(sector,1);
LAB_0801b57c:
  iVar4 = DAT_0801b698;
  uVar1 = *DAT_0801b6a0;
  uVar6 = unsigned_divmod(sector,*DAT_0801b6a4);
  mem_copy_bytes(dst,(void *)(iVar4 + (int)(uVar6 >> 0x20) * uVar1),uVar1);
  return 0;
}


/* @0801b6ac pdf_format_filename OK */

int __stdcall_softfp pdf_format_filename(int mode,char *dst)

{
  int *piVar1;
  char *s;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  int *piVar7;
  uint local_84;
  char acStack_7c [32];
  char local_5c [68];
  int local_18;
  
  uVar5 = 0;
  local_84 = 0;
  local_18 = mode;
  mem_fill_aligned(acStack_7c,0x20,0);
  mem_fill_aligned(local_5c,0x40,0);
  s = DAT_0801b914;
  pcVar6 = DAT_0801b90c;
  piVar1 = DAT_0801b900;
  piVar7 = DAT_0801b8fc;
  if ((((*DAT_0801b900 != 2) && (DAT_0801b904[0xc] != 0)) && ((*DAT_0801b904 & 0x208) == 0x200)) &&
     ((DAT_0801b8fc[0x13] != 0 || (DAT_0801b8fc[0x14] != 0)))) {
    if (DAT_0801b900[6] == 1) {
      if (local_18 == 1) {
        if (*DAT_0801b8fc == 0) {
          uVar5 = append_utf16_bounded(DAT_0801b908,(byte *)dst,0,0x14);
        }
        else {
          for (uVar3 = 0; uVar4 = string_length(pcVar6), uVar3 < uVar4; uVar3 = uVar3 + 1) {
            dst[uVar5] = pcVar6[uVar3];
            dst[uVar5 + 1] = '\0';
            uVar5 = uVar5 + 2;
          }
        }
      }
      else {
        local_84 = string_append_limited(DAT_0801b90c,dst,0,10);
      }
    }
    else if (local_18 == 1) {
      if (*DAT_0801b8fc == 0) {
        uVar5 = append_utf16_bounded(DAT_0801b910,(byte *)dst,0,0x14);
      }
      else {
        for (uVar3 = 0; uVar4 = string_length(s), uVar3 < uVar4; uVar3 = uVar3 + 1) {
          dst[uVar5] = s[uVar3];
          dst[uVar5 + 1] = '\0';
          uVar5 = uVar5 + 2;
        }
      }
    }
    else {
      local_84 = string_append_limited(DAT_0801b914,dst,0,10);
    }
    if (local_18 == 1) {
      dst[uVar5] = ' ';
      dst[uVar5 + 1] = '\0';
      uVar5 = uVar5 + 2;
    }
    else {
      dst[local_84] = ' ';
      local_84 = local_84 + 1;
    }
  }
  pcVar6 = DAT_0801b924;
  iVar2 = DAT_0801b918;
  if (local_18 == 1) {
    if (*piVar7 == 0) {
      uVar3 = append_utf16_bounded((byte *)(DAT_0801b918 + DAT_0801b91c),(byte *)dst,uVar5,0x34);
      uVar4 = append_utf16_bounded((byte *)(iVar2 + DAT_0801b920),(byte *)dst,uVar5 + uVar3,0x1c);
      uVar5 = uVar5 + uVar3 + uVar4;
    }
    else {
      for (uVar3 = 0; uVar4 = string_length(pcVar6), uVar3 < uVar4; uVar3 = uVar3 + 1) {
        dst[uVar5] = pcVar6[uVar3];
        dst[uVar5 + 1] = '\0';
        uVar5 = uVar5 + 2;
      }
    }
  }
  else {
    uVar3 = string_append_limited(DAT_0801b924,dst,local_84,0x28);
    local_84 = local_84 + uVar3;
  }
  time_format_compact(piVar1[5],piVar7[8],acStack_7c);
  if (local_84 == 0 && uVar5 == 0) {
    format_to_string(local_5c,DAT_0801b930,acStack_7c,*DAT_0801b928,DAT_0801b928[1]);
  }
  else {
    format_to_string(local_5c,DAT_0801b92c,acStack_7c,*DAT_0801b928,DAT_0801b928[1]);
  }
  if (local_18 == 1) {
    uVar3 = 0;
    while( true ) {
      pcVar6 = dst + uVar5;
      uVar4 = string_length(local_5c);
      if (uVar4 <= uVar3) break;
      *pcVar6 = local_5c[uVar3];
      dst[uVar5 + 1] = '\0';
      uVar5 = uVar5 + 2;
      uVar3 = uVar3 + 1;
    }
    *pcVar6 = '\0';
    pcVar6[1] = '\0';
  }
  else {
    uVar5 = string_length(local_5c);
    uVar5 = string_append_limited(local_5c,dst,local_84,uVar5);
    uVar5 = local_84 + uVar5;
    dst[uVar5] = '\0';
  }
  return uVar5;
}


/* @0801b89c pdf_emit_string OK */

void __stdcall_softfp pdf_emit_string(char *text)

{
  uint uVar1;
  
  uVar1 = string_length(text);
  (**(code **)(DAT_0801b934 + 0x40))(text,uVar1);
  return;
}


/* @0801b8b4 pdf_emit_hex_text OK */

void __stdcall_softfp pdf_emit_hex_text(char *text,uint limit)

{
  uint uVar1;
  char acStack_18 [8];
  
  uVar1 = string_length(text);
  if (uVar1 < limit) {
    limit = string_length(text);
  }
  mem_fill_aligned(acStack_18,3,0);
  pdf_emit_string((char *)BYTE_ARRAY_0801b938);
  for (uVar1 = 0; uVar1 < limit; uVar1 = uVar1 + 1) {
    format_to_string(acStack_18,DAT_0801b93c,(uint)(byte)text[uVar1]);
    pdf_emit_string(acStack_18);
  }
  pdf_emit_string((char *)BYTE_ARRAY_0801b940);
  return;
}


/* @0801b944 string_append_limited OK */

uint __stdcall_softfp string_append_limited(char *src,char *dst,uint offset,uint limit)

{
  uint uVar1;
  
  uVar1 = string_length(src);
  if (uVar1 < limit) {
    limit = string_length(src);
  }
  mem_copy_bytes(dst + offset,src,limit);
  dst[offset + limit] = '\0';
  return limit;
}


/* @0801b974 pdf_build_report_stream WARN */

/* WARNING: Possible PIC construction at 0x0801c750: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0801c778: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0801c7ac: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0801c804: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0801c940: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0801cc64: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0801ccbe: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x0801cc64) */
/* WARNING: Removing unreachable block (ram,0x0801c940) */
/* WARNING: Removing unreachable block (ram,0x0801c804) */
/* WARNING: Removing unreachable block (ram,0x0801c7ac) */
/* WARNING: Removing unreachable block (ram,0x0801c778) */
/* WARNING: Removing unreachable block (ram,0x0801c750) */
/* WARNING: Removing unreachable block (ram,0x0801ccbe) */

uint __stdcall_softfp pdf_build_report_stream(uint sector,uint mode)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  L434_LogPage *src;
  byte *pbVar5;
  uint *dst;
  char *pcVar6;
  int *piVar7;
  uint uVar8;
  int iVar9;
  int local_80;
  uint local_7c;
  uint local_78;
  uint local_74;
  uint local_70;
  undefined4 local_6c;
  uint local_68;
  undefined4 local_64;
  uint local_60;
  uint local_5c;
  uint local_58;
  uint local_54 [3];
  undefined4 *local_48;
  undefined4 local_44;
  int local_40;
  undefined4 local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  
  mem_fill_aligned(&local_68,8,0);
  iVar3 = DAT_0801bb84;
  *(undefined4 *)(DAT_0801bb84 + 0x28) = 0;
  *(undefined4 *)(iVar3 + 0x34) = 0;
  *(undefined4 *)(iVar3 + 0x38) = 0;
  *(undefined4 *)(iVar3 + 0x2c) = 0;
  *(undefined4 *)(iVar3 + 0x30) = 1;
  iVar9 = 1;
  mem_fill_aligned(&local_74,4,0);
  mem_fill_aligned(&local_78,4,0);
  mem_fill_aligned(&local_7c,4,0);
  mem_fill_aligned(&local_80,4,0);
  mem_fill_aligned(local_54,0xc,0);
  mem_fill_aligned(&local_60,0xc,0);
  pcVar2 = DAT_0801bd38;
  pcVar2[0x10c] = '\0';
  pcVar2[0x10d] = '\0';
  pcVar2[0x10e] = '\0';
  pcVar2[0x10f] = '\0';
  *(undefined4 *)(iVar3 + 8) = 0;
  *(uint *)(iVar3 + 4) = mode;
  *(uint *)(iVar3 + 0xc) = sector;
  if (*(int *)(pcVar2 + 0x128) == 1) {
    iVar9 = 0;
  }
  if (*(int *)(iVar3 + 4) == 1) {
    *(undefined4 *)(iVar3 + 0x40) = DAT_0801bd3c;
  }
  else {
    *(undefined4 *)(iVar3 + 0x40) = DAT_0801bd40;
  }
  pdf_emit_string(DAT_0801bd44);
  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
  pdf_emit_string(DAT_0801bd4c);
  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
  pdf_emit_string((char *)(BYTE_ARRAY_0801bdca + 2));
  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
  if (*(int *)(pcVar2 + 0x10c) != 1) {
    pdf_emit_string(DAT_0801bdd0);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    if (*(int *)(iVar3 + 4) == 0) {
      *(undefined4 *)(iVar3 + 0x1c) = 1;
      uVar4 = crc_initial_ones();
      *(uint *)(iVar3 + 0x24) = uVar4;
    }
    local_18 = pdf_begin_object(*(uint *)(iVar3 + 0x30));
    pdf_emit_string(DAT_0801bdd4);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    format_to_string(pcVar2,DAT_0801bdd8,*(int *)(iVar3 + 0x30) + 1);
    pdf_emit_string(pcVar2);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    format_to_string(pcVar2,DAT_0801bddc,*(int *)(iVar3 + 0x30) + iVar9 + 0xf);
    pdf_emit_string(pcVar2);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    pdf_emit_string(DAT_0801bde0);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    pdf_emit_string(DAT_0801be28);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    piVar7 = DAT_0801be2c;
    time_format_compact(*(uint *)(pcVar2 + 0x284),DAT_0801be2c[0xf],(char *)(iVar3 + 0x44));
    format_to_string(pcVar2,DAT_0801be30,iVar3 + 0x44);
    pdf_emit_string(pcVar2);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    pdf_emit_string(DAT_0801be34);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    local_48 = DAT_0801be38;
    format_to_string(pcVar2,DAT_0801be3c,DAT_0801be38[0xe]);
    pdf_emit_string(pcVar2);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    pdf_emit_string(DAT_0801be40);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    format_to_string(pcVar2,DAT_0801be44,*(int *)(iVar3 + 0x30) + iVar9 + 0xc);
    pdf_emit_string(pcVar2);
    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
    pdf_end_object();
    *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
    if (*piVar7 != 1) {
      pdf_emit_string(DAT_0801be48);
      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
      local_1c = pdf_begin_object(*(uint *)(iVar3 + 0x30));
      pdf_emit_string(DAT_0801be4c);
      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
      format_to_string(pcVar2,DAT_0801be50,1);
      pdf_emit_string(pcVar2);
      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
      pdf_emit_string(DAT_0801be54);
      bVar1 = false;
      while (!bVar1) {
        if (*(int *)(pcVar2 + 0x10c) == 1) {
          return 0;
        }
        format_to_string(pcVar2,(char *)(BYTE_ARRAY_0801bf1e + 2),*(int *)(iVar3 + 0x30) + iVar9 + 6
                        );
        pdf_emit_string(pcVar2);
        pdf_emit_string(DAT_0801bf24);
        bVar1 = true;
      }
      pdf_emit_string((char *)BYTE_ARRAY_0801bf28);
      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
      pdf_end_object();
      *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
      if (*(int *)(pcVar2 + 0x10c) != 1) {
        pdf_emit_string(DAT_0801bf2c);
        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
        uVar4 = *(uint *)(iVar3 + 0x30);
        local_20 = pdf_begin_object(uVar4);
        format_to_string(pcVar2,DAT_0801bf30,uVar4 + 1);
        pdf_emit_string(pcVar2);
        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
        pdf_end_object();
        *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
        if (*(int *)(pcVar2 + 0x10c) != 1) {
          pdf_emit_string(DAT_0801bf34);
          pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
          local_24 = *(uint *)(iVar3 + 8);
          format_to_string(pcVar2,DAT_0801bfc8,*(undefined4 *)(iVar3 + 0x30));
          pdf_emit_string(pcVar2);
          pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
          format_to_string(pcVar2,DAT_0801bfcc,*(int *)(iVar3 + 0x30) + 1);
          pdf_emit_string(pcVar2);
          pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
          pdf_emit_string(DAT_0801bfd0);
          pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
          pdf_emit_string((char *)(BYTE_ARRAY_0801bdca + 2));
          pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
          *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
          if (*(int *)(pcVar2 + 0x10c) != 1) {
            pdf_emit_string(DAT_0801bfd4);
            pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
            local_28 = pdf_begin_object(*(uint *)(iVar3 + 0x30));
            pdf_emit_string(DAT_0801bfd8);
            pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
            pdf_emit_string(DAT_0801bfdc);
            pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
            pdf_end_object();
            *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
            if (*(int *)(pcVar2 + 0x10c) != 1) {
              if (*(int *)(pcVar2 + 0x128) == 1) {
                pdf_emit_string(DAT_0801c034);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                local_60 = *(uint *)(iVar3 + 0x30);
                local_54[0] = pdf_begin_object(local_60);
                pdf_emit_string(DAT_0801c038);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c03c);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c040);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c044);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c048);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_end_object();
                *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
              }
              else {
                pdf_emit_string(DAT_0801bfd4 + 0x78);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                local_60 = *(uint *)(iVar3 + 0x30);
                local_54[0] = pdf_begin_object(local_60);
                pdf_emit_string(DAT_0801c038);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c04c);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c040);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                format_to_string(pcVar2,DAT_0801c050,*(int *)(iVar3 + 0x30) + 1);
                pdf_emit_string(pcVar2);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                if (*(int *)(pcVar2 + 0x118) == 1) {
                  pdf_emit_string(DAT_0801c054);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c058);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else if (DAT_0801be2c[4] == 1) {
                  pdf_emit_string(DAT_0801c05c);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c060);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else if (DAT_0801be2c[5] == 1) {
                  pdf_emit_string(DAT_0801c1a0);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c1a4);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else {
                  pdf_emit_string(DAT_0801c1a8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c1ac);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                pdf_end_object();
                local_5c = *(int *)(iVar3 + 0x30) + 1;
                *(uint *)(iVar3 + 0x30) = local_5c;
                local_54[1] = pdf_begin_object(local_5c);
                pdf_emit_string(DAT_0801c038);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c1b0);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                format_to_string(pcVar2,DAT_0801c1b4,*(int *)(iVar3 + 0x30) + 1);
                pdf_emit_string(pcVar2);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c1b8);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                if (*(int *)(pcVar2 + 0x118) == 1) {
                  pdf_emit_string(DAT_0801c054);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pcVar6 = DAT_0801bfd4;
                  pdf_emit_string(DAT_0801bfd4 + 0xa0);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6 + 0xe8);
                  pdf_emit_string(pcVar6 + 0x144);
                  pdf_emit_string(pcVar6 + 0x1a4);
                  pdf_emit_string(pcVar6 + 0x204);
                  pdf_emit_string(pcVar6 + 0x264);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else if (*(int *)(DAT_0801c264 + 0x10) == 1) {
                  pdf_emit_string(DAT_0801c05c);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pcVar6 = DAT_0801bfd4;
                  pdf_emit_string(DAT_0801bfd4 + 0x288);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6 + 0x2d0);
                  pdf_emit_string(pcVar6 + 0x328);
                  pdf_emit_string(pcVar6 + 900);
                  pdf_emit_string(pcVar6 + 0x3dc);
                  pdf_emit_string(pcVar6 + 0x438);
                  pdf_emit_string(pcVar6 + 0x490);
                  pdf_emit_string(pcVar6 + 0x4f0);
                  pdf_emit_string(pcVar6 + DAT_0801c268);
                  pdf_emit_string(pcVar6 + 0x5a8);
                  pdf_emit_string(pcVar6 + DAT_0801c26c);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else if (*(int *)(DAT_0801c264 + 0x14) == 1) {
                  pdf_emit_string(DAT_0801c1a0);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pcVar6 = DAT_0801c270;
                  pdf_emit_string(DAT_0801c270 + DAT_0801c274);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6 + 0x688);
                  pdf_emit_string(pcVar6 + DAT_0801c278);
                  pdf_emit_string(pcVar6 + DAT_0801c27c);
                  pdf_emit_string(pcVar6 + DAT_0801c280);
                  pdf_emit_string(pcVar6 + DAT_0801c284);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else {
                  pdf_emit_string(DAT_0801c1a8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pcVar6 = DAT_0801c270;
                  pdf_emit_string(DAT_0801c270 + DAT_0801c288);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6 + DAT_0801c28c);
                  pdf_emit_string(pcVar6 + DAT_0801c290);
                  pdf_emit_string(pcVar6 + 0x910);
                  pdf_emit_string(pcVar6 + DAT_0801c294);
                  pdf_emit_string(DAT_0801c298);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                pdf_end_object();
                local_58 = *(int *)(iVar3 + 0x30) + 1;
                *(uint *)(iVar3 + 0x30) = local_58;
                local_54[2] = pdf_begin_object(local_58);
                pdf_emit_string(DAT_0801c29c);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c2a0);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c2a4);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c2a8);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c2ac);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c2b0);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                pdf_emit_string(DAT_0801c2b4);
                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                if (*(int *)(DAT_0801c264 + 0xc) == 1) {
                  pdf_emit_string(DAT_0801c2b8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c2bc);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6 + DAT_0801c2c0);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else if (*(int *)(DAT_0801c264 + 0x10) == 1) {
                  pcVar6 = DAT_0801c2c4;
                  pdf_emit_string(DAT_0801c2c8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c2cc);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else if (*(int *)(DAT_0801c264 + 0x14) == 1) {
                  pcVar6 = DAT_0801c2c4;
                  pdf_emit_string(DAT_0801c2d0);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c2d4);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                else {
                  pcVar6 = DAT_0801c2c4;
                  pdf_emit_string(DAT_0801c2d8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c2dc);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(pcVar6);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                }
                pdf_end_object();
                *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
              }
              if (*(int *)(pcVar2 + 0x10c) != 1) {
                piVar7 = (int *)(pcVar2 + 0x10c);
                if (*(int *)(pcVar2 + 0x128) == 1) {
                  pdf_emit_string(DAT_0801c2e0);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  local_5c = *(uint *)(iVar3 + 0x30);
                  local_54[1] = pdf_begin_object(local_5c);
                  pdf_emit_string(DAT_0801c2e4);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c2e8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c2ec);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c5e8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c5ec);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_end_object();
                  *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                }
                bVar1 = false;
                while (!bVar1) {
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  format_to_string(pcVar2,DAT_0801c5f4,1);
                  pdf_emit_string(pcVar2);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_init_page_geometry(&local_70,1);
                  local_68 = local_70;
                  local_64 = local_6c;
                  local_74 = pdf_begin_object(*(uint *)(iVar3 + 0x30));
                  pdf_emit_string(DAT_0801c5f8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c5fc);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  format_to_string(pcVar2,DAT_0801c600,*(int *)(iVar3 + 0x30) + 1);
                  pdf_emit_string(pcVar2);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  format_to_string(pcVar2,DAT_0801c6dc,local_64,local_68);
                  pdf_emit_string(pcVar2);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c6e0);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  format_to_string(pcVar2,DAT_0801c6e4,uVar4);
                  pdf_emit_string(pcVar2);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c6e8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c6ec);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  if (*(int *)(pcVar2 + 0x128) == 1) {
                    format_to_string(pcVar2,DAT_0801c6f0,local_60);
                    pdf_emit_string(pcVar2);
                    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                    format_to_string(pcVar2,DAT_0801c6f4,local_5c);
                    pdf_emit_string(pcVar2);
                    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  }
                  else {
                    format_to_string(pcVar2,DAT_0801c5f0,local_60);
                    pdf_emit_string(pcVar2);
                    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  }
                  pdf_end_object();
                  *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  format_to_string(pcVar2,DAT_0801c6f8,1);
                  pdf_emit_string(pcVar2);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  local_78 = pdf_begin_stream(*(uint *)(iVar3 + 0x30));
                  local_80 = *(int *)(iVar3 + 8);
                  pdf_emit_string(DAT_0801c6fc);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c700);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_empty_hook();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_draw_conditional_alarm_stamp();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_report_number();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_page_count(1,1);
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_draw_heading(0xe,DAT_0801c704,0x41);
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_info_fields();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_device_details();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_alarm_zone_table();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_kinetic_temperature_summary();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_temperature_statistics();
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  pdf_render_plot_and_diagnostics();
                  local_80 = (*(int *)(iVar3 + 8) - local_80) + -2;
                  pdf_end_stream();
                  *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                  if (*piVar7 == 1) {
                    return 0;
                  }
                  local_7c = *(uint *)(iVar3 + 8);
                  format_to_string(pcVar2,DAT_0801c88c);
                  pdf_emit_string(pcVar2);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  format_to_string(pcVar2,DAT_0801c890,local_80);
                  pdf_emit_string(pcVar2);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(DAT_0801c894);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  pdf_emit_string(&DAT_0801c8c8);
                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                  *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                  bVar1 = true;
                }
                if ((*piVar7 != 1) &&
                   (pdf_prepare_stream_output(DAT_0801c708), *(int *)(pcVar2 + 0x10c) != 1)) {
                  local_70 = 0;
                  local_6c = 0;
                  if (*(int *)(iVar3 + 4) == 0) {
                    *(undefined4 *)(iVar3 + 0x18) = 1;
                    uVar4 = crc_initial_ones();
                    *(uint *)(iVar3 + 0x20) = uVar4;
                  }
                  if ((((*piVar7 != 1) && (pdf_emit_bytes(DAT_0801c70c,0x100), *piVar7 != 1)) &&
                      (pdf_emit_bytes(DAT_0801c710,0x180), *piVar7 != 1)) &&
                     (pdf_emit_bytes((byte *)(iVar3 + 0xc4),0x100), *(int *)(pcVar2 + 0x10c) != 1))
                  {
                    pdf_emit_bytes((byte *)(pcVar2 + 0x168),0x180);
                    for (uVar4 = 0; pbVar5 = DAT_0801c714, uVar4 < 0x60; uVar4 = uVar4 + 1) {
                      if (*(int *)(pcVar2 + 0x10c) == 1) {
                        return 0;
                      }
                      pdf_emit_bytes((byte *)&local_6c,4);
                    }
                    if ((*(int *)(pcVar2 + 0x10c) != 1) &&
                       (pdf_emit_bytes(DAT_0801c714,0x300), *(int *)(pcVar2 + 0x10c) != 1)) {
                      pdf_emit_bytes(pbVar5 + 0x300,0xa00);
                      iVar9 = DAT_0801c718;
                      local_70 = 0;
                      if ((local_48[8] != DAT_0801c718) && (*(int *)(pcVar2 + 0x270) != 2)) {
                        local_70 = 0xffffffff;
                      }
                      if (*(int *)(pcVar2 + 0x10c) != 1) {
                        pdf_emit_bytes((byte *)&local_70,4);
                        if ((local_48[8] != iVar9) && (*(int *)(pcVar2 + 0x270) != 2)) {
                          if (*(int *)(pcVar2 + 0x10c) == 1) {
                            return 0;
                          }
                          iVar9 = *(int *)(iVar3 + 8);
                          *(int *)(pcVar2 + 0x14c) = iVar9;
                          if (*(int *)(iVar3 + 4) == 0) {
                            for (uVar4 = 0; uVar4 < 0xdc; uVar4 = uVar4 + 1) {
                              if (*(int *)(pcVar2 + 0x10c) == 1) {
                                return 0;
                              }
                              src = log_page_address(uVar4);
                              pdf_emit_bytes((byte *)src,0x100);
                            }
                          }
                          else {
                            *(int *)(iVar3 + 8) = iVar9 + 0xdc00;
                          }
                        }
                        if ((*(int *)(pcVar2 + 0x14c) != 0) && (*(int *)(iVar3 + 4) != 0)) {
LAB_0801cec2:
                          if (*(int *)(iVar3 + 4) == 1) {
                            *(int *)(iVar3 + 0x14) = *(int *)(iVar3 + 0x14) + 1;
                          }
                          return *(uint *)(iVar3 + 8);
                        }
                        if ((*(int *)(pcVar2 + 0x14c) != 0) && (*(int *)(iVar3 + 4) == 0)) {
                          *(undefined4 *)(iVar3 + 0x40) = DAT_0801cadc;
                        }
                        if (*(int *)(pcVar2 + 0x10c) != 1) {
                          pdf_emit_bytes((byte *)(iVar3 + 0x24),4);
                          if (*(int *)(iVar3 + 4) == 0) {
                            *(undefined4 *)(iVar3 + 0x18) = 0;
                            uVar4 = crc_final_complement(*(uint *)(iVar3 + 0x20));
                            *(uint *)(iVar3 + 0x20) = uVar4;
                          }
                          if (*(int *)(pcVar2 + 0x10c) != 1) {
                            pdf_emit_bytes((byte *)(iVar3 + 0x20),4);
                            *(int *)(iVar3 + 0x28) = *(int *)(iVar3 + 8) - *(int *)(iVar3 + 0x28);
                            pdf_emit_string(&DAT_0801c8c8);
                            pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                            pdf_end_stream();
                            *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                            if (*(int *)(pcVar2 + 0x10c) != 1) {
                              local_2c = *(uint *)(iVar3 + 8);
                              format_to_string(pcVar2,DAT_0801c88c);
                              pdf_emit_string(pcVar2);
                              pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                              format_to_string(pcVar2,DAT_0801c890,*(undefined4 *)(iVar3 + 0x28));
                              pdf_emit_string(pcVar2);
                              pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                              pdf_emit_string(DAT_0801c894);
                              pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                              pdf_emit_string(&DAT_0801c8c8);
                              pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                              *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                              if (*(int *)(pcVar2 + 0x10c) != 1) {
                                pdf_emit_string(DAT_0801cb4c);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                local_38 = *(uint *)(iVar3 + 0x30);
                                local_30 = pdf_begin_object(local_38);
                                pdf_emit_string(DAT_0801cb50);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                time_format_pdf_date
                                          (*(uint *)(pcVar2 + 0x284),*(int *)(pcVar2 + 0x148),
                                           (char *)(iVar3 + 0x44));
                                format_to_string(pcVar2,DAT_0801cb54,iVar3 + 0x44);
                                pdf_emit_string(pcVar2);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                time_format_pdf_date
                                          (*(uint *)(pcVar2 + 0x284),*(int *)(pcVar2 + 0x148),
                                           (char *)(iVar3 + 0x44));
                                format_to_string(pcVar2,DAT_0801cb58,iVar3 + 0x44);
                                pdf_emit_string(pcVar2);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                local_44 = DAT_0801cb5c;
                                format_to_string((char *)(iVar3 + 0x44),DAT_0801cb64,DAT_0801cb5c,
                                                 DAT_0801cb60);
                                format_to_string(pcVar2,DAT_0801cb68,iVar3 + 0x44);
                                pdf_emit_string(pcVar2);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                format_to_string(pcVar2,DAT_0801cb6c,iVar3 + 0x44);
                                pdf_emit_string(pcVar2);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                local_3c = DAT_0801cb70;
                                format_to_string(pcVar2,DAT_0801cb74,local_44,DAT_0801cb70,*local_48
                                                 ,local_48[1]);
                                pdf_emit_string(pcVar2);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                pbVar5 = DAT_0801cb78;
                                if (*(int *)(pcVar2 + 0x114) == 0) {
                                  pbVar5 = BYTE_ARRAY_0801cc98;
                                }
                                format_to_string(pcVar2,DAT_0801cb7c,pbVar5);
                                pdf_emit_string(pcVar2);
                                pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                pdf_end_object();
                                *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                                if (*(int *)(pcVar2 + 0x10c) != 1) {
                                  pdf_emit_string(DAT_0801cb80);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  local_34 = *(uint *)(iVar3 + 8);
                                  format_to_string(pcVar2,DAT_0801cb84,*(undefined4 *)(iVar3 + 0x30)
                                                  );
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801cb88);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cb8c);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cb90);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  format_to_string(pcVar2,DAT_0801cb94,*(int *)(iVar3 + 0x30) + 1);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(BYTE_ARRAY_0801cd2a + 2));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cd30);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  iVar9 = DAT_0801cd34;
                                  local_40 = *(int *)(iVar3 + 8);
                                  pdf_emit_string((char *)(DAT_0801cd34 + DAT_0801cd38));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801cd3c));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801cd40));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801cd44));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  time_format_iso8601(*(uint *)(pcVar2 + 0x284),
                                                      *(int *)(pcVar2 + 0x148),
                                                      (char *)(iVar3 + 0x44));
                                  format_to_string(pcVar2,(char *)(iVar9 + 0xbd0),iVar3 + 0x44);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  time_format_iso8601(*(uint *)(pcVar2 + 0x284),
                                                      *(int *)(pcVar2 + 0x148),
                                                      (char *)(iVar3 + 0x44));
                                  format_to_string(pcVar2,(char *)(iVar9 + DAT_0801cd48),
                                                   iVar3 + 0x44);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  time_format_iso8601(*(uint *)(pcVar2 + 0x284),
                                                      *(int *)(pcVar2 + 0x148),
                                                      (char *)(iVar3 + 0x44));
                                  format_to_string(pcVar2,(char *)(iVar9 + DAT_0801cd4c),
                                                   iVar3 + 0x44);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  format_to_string((char *)(iVar3 + 0x44),DAT_0801cb64,local_44,
                                                   DAT_0801cb60);
                                  format_to_string(pcVar2,(char *)(iVar9 + 0xc40),iVar3 + 0x44);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cd50);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801cd54));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801cd58));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  format_to_string(pcVar2,(char *)(iVar9 + DAT_0801cd5c),local_44,
                                                   local_3c,*local_48,local_48[1]);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pbVar5 = DAT_0801cb78;
                                  if (*(int *)(pcVar2 + 0x114) == 0) {
                                    pbVar5 = BYTE_ARRAY_0801cc98;
                                  }
                                  format_to_string(pcVar2,(char *)(iVar9 + 0xd70),pbVar5);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pbVar5 = DAT_0801cb78;
                                  if (*(int *)(pcVar2 + 0x114) == 0) {
                                    pbVar5 = BYTE_ARRAY_0801cc98;
                                  }
                                  format_to_string(pcVar2,(char *)(iVar9 + 0xdc0),pbVar5);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cd50);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801ced4));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801ced8);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801cedc));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cd50);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string((char *)(iVar9 + DAT_0801cee0));
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  format_to_string(pcVar2,DAT_0801cee4,iVar3 + 0x44);
                                  pdf_emit_string(pcVar2);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cd50);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cee8);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801ceec);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  pdf_emit_string(DAT_0801cef0);
                                  pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                  local_40 = (*(int *)(iVar3 + 8) - local_40) + -2;
                                  pdf_end_stream();
                                  *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                                  piVar7 = DAT_0801cef4;
                                  if (*DAT_0801cef4 != 1) {
                                    uVar4 = *(uint *)(iVar3 + 8);
                                    format_to_string(pcVar2,DAT_0801cef8);
                                    pdf_emit_string(pcVar2);
                                    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                    format_to_string(pcVar2,DAT_0801cefc,local_40);
                                    pdf_emit_string(pcVar2);
                                    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                    pdf_emit_string(DAT_0801cf00);
                                    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                    pdf_emit_string(&DAT_0801cf04);
                                    pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                    *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + 1;
                                    if (*piVar7 != 1) {
                                      local_48 = *(undefined4 **)(iVar3 + 8);
                                      pdf_emit_string(DAT_0801cf08);
                                      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                      format_to_string(pcVar2,DAT_0801cf0c,
                                                       *(undefined4 *)(iVar3 + 0x30));
                                      pdf_emit_string(pcVar2);
                                      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                      pdf_emit_string(DAT_0801cf10);
                                      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                      pdf_write_xref_entry(local_18);
                                      pdf_write_xref_entry(local_1c);
                                      pdf_write_xref_entry(local_20);
                                      pdf_write_xref_entry(local_24);
                                      pdf_write_xref_entry(local_28);
                                      if (piVar7[7] == 1) {
                                        for (uVar8 = 0; uVar8 < 2; uVar8 = uVar8 + 1) {
                                          pdf_write_xref_entry(local_54[uVar8]);
                                        }
                                      }
                                      else {
                                        for (uVar8 = 0; uVar8 < 3; uVar8 = uVar8 + 1) {
                                          pdf_write_xref_entry(local_54[uVar8]);
                                        }
                                      }
                                      uVar8 = 0;
                                      bVar1 = false;
                                      while (!bVar1) {
                                        pdf_write_xref_entry(local_74);
                                        pdf_write_xref_entry(local_78);
                                        pdf_write_xref_entry(local_7c);
                                        bVar1 = true;
                                      }
                                      pdf_write_xref_entry(*(uint *)(iVar3 + 0x34));
                                      pdf_write_xref_entry(*(uint *)(iVar3 + 0x38));
                                      pdf_write_xref_entry(*(uint *)(iVar3 + 0x2c));
                                      pdf_write_xref_entry(local_2c);
                                      pdf_write_xref_entry(local_30);
                                      pdf_write_xref_entry(local_34);
                                      pdf_write_xref_entry(uVar4);
                                      pdf_emit_string(&DAT_0801cf04);
                                      pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                      if (*(int *)(pcVar2 + 0x10c) != 1) {
                                        pdf_emit_string(DAT_0801cf14);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801cf18);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        format_to_string(pcVar2,DAT_0801cf1c,
                                                         *(undefined4 *)(iVar3 + 0x30));
                                        pdf_emit_string(pcVar2);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        pdf_emit_string(DAT_0801cf20);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        format_to_string(pcVar2,DAT_0801cf24,local_38);
                                        pdf_emit_string(pcVar2);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        format_to_string((char *)(iVar3 + 0x44),DAT_0801cf2c,
                                                         DAT_0801cf28[5],DAT_0801cf28[1],
                                                         *DAT_0801cf28,
                                                         *(undefined4 *)(pcVar2 + 0x284));
                                        format_to_string(pcVar2,DAT_0801cf30,iVar3 + 0x44,
                                                         iVar3 + 0x44);
                                        pdf_emit_string(pcVar2);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801cf34);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        pdf_emit_string(DAT_0801cf38);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        format_to_string(pcVar2,DAT_0801cefc,local_48);
                                        pdf_emit_string(pcVar2);
                                        pdf_emit_string((char *)BYTE_ARRAY_0801bd48);
                                        pdf_emit_string(DAT_0801cf3c);
                                        dst = DAT_0801cf40;
                                        for (; uVar8 < 0x280; uVar8 = uVar8 + 1) {
                                          if (*(int *)(pcVar2 + 0x10c) == 1) {
                                            return 0;
                                          }
                                          uVar4 = read_word_at_index((void *)(iVar3 + 0x1c4),uVar8);
                                          flash_write_word_with_retry(dst,uVar4);
                                          dst = dst + 1;
                                        }
                                        goto LAB_0801cec2;
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return 0;
}


/* @0801cf44 pdf_prepare_report_context OK */

void __stdcall_softfp pdf_prepare_report_context(void)

{
  char cVar1;
  short sVar2;
  uint *puVar3;
  undefined4 *puVar4;
  int *piVar5;
  char *pcVar6;
  uint *puVar7;
  undefined2 *puVar8;
  undefined4 *puVar9;
  ushort *puVar10;
  uint uVar11;
  uint uVar12;
  ushort uVar13;
  int iVar14;
  int iVar15;
  uint uVar16;
  longlong lVar17;
  ulonglong uVar18;
  
  mem_fill_aligned(DAT_0801d1e4,0x168,0);
  puVar4 = DAT_0801d1ec;
  puVar3 = DAT_0801d1e8;
  if (((*DAT_0801d1f0 != 1) && ((DAT_0801d1e8[0x42] == 2 || (DAT_0801d1ec[0x96] == 1)))) ||
     (DAT_0801d1e8[0x47] < DAT_0801d1f4)) {
    state_update_word_and_crc(DAT_0801d1e8 + 0x47,*DAT_0801d1e8);
  }
  lVar17 = time_zone_offset_seconds(puVar3[0x47]);
  state_update_word_and_crc(puVar3 + 0x54,(uint)lVar17);
  uVar11 = state_read_word_11c();
  state_update_word_and_crc(puVar3 + 0x46,uVar11);
  uVar12 = diagnostic_get_timestamp();
  pcVar6 = DAT_0801d2b0;
  uVar11 = diagnostic_get_code();
  *pcVar6 = (char)uVar11;
  puVar7 = DAT_0801d2b4;
  piVar5 = DAT_0801d1f0;
  state_snapshot_with_diagnostics(DAT_0801d2b4,DAT_0801d1f0 + 0x31,puVar3[0x47]);
  *(uint **)(pcVar6 + 0x20) = puVar7;
  piVar5[6] = 0;
  piVar5[7] = 0;
  piVar5[8] = 0;
  piVar5[9] = 0;
  puVar8 = DAT_0801d2b8;
  *DAT_0801d2b8 = 0;
  puVar8[1] = 0;
  *(undefined4 *)(puVar8 + 4) = 0;
  *(undefined4 *)(puVar8 + 2) = 0;
  puVar8[0x1c] = 0;
  puVar8[0x1d] = 0;
  *(undefined4 *)(puVar8 + 0x1e) = 0;
  uVar11 = *(uint *)(pcVar6 + 0x30);
  *(uint *)(puVar8 + 0x20) = uVar11;
  puVar9 = DAT_0801d2bc;
  *(undefined4 *)(pcVar6 + 4) = DAT_0801d2bc[0x16];
  *(undefined4 *)(puVar8 + 0xc) = 0;
  *(undefined4 *)(puVar8 + 0xe) = 0;
  *(undefined4 *)(puVar8 + 0x10) = 0;
  *(undefined4 *)(puVar8 + 0x12) = 0;
  *(undefined4 *)(puVar8 + 0x14) = 0;
  cVar1 = *(char *)(puVar4 + 3);
  if (((cVar1 == 'K') && (*(char *)((int)puVar4 + 0xd) == 'O')) &&
     (*(char *)((int)puVar4 + 0xe) == 'R')) {
    *(undefined4 *)(puVar8 + 0xc) = 1;
  }
  else if (((cVar1 == 'J') && (*(char *)((int)puVar4 + 0xd) == 'P')) &&
          (*(char *)((int)puVar4 + 0xe) == 'N')) {
    *(undefined4 *)(puVar8 + 0xe) = 1;
  }
  else if (((cVar1 == 'C') && (*(char *)((int)puVar4 + 0xd) == 'H')) &&
          (*(char *)((int)puVar4 + 0xe) == 'T')) {
    *(undefined4 *)(puVar8 + 0x10) = 1;
  }
  else if (((cVar1 == 'C') && (*(char *)((int)puVar4 + 0xd) == 'H')) &&
          (*(char *)((int)puVar4 + 0xe) == 'S')) {
    *(undefined4 *)(puVar8 + 0x12) = 1;
  }
  else {
    *(undefined4 *)(puVar8 + 0x14) = 1;
  }
  if (((*piVar5 == 1) && (*pcVar6 == '\x03')) && (*(uint *)(pcVar6 + 0x14) <= uVar12)) {
    *pcVar6 = '\0';
  }
  if (*pcVar6 == '\0') {
    if ((puVar9[4] == 2) || (puVar4[0x6e] == 0)) {
      *(undefined4 *)(puVar8 + 8) = 0;
    }
    else {
      *(uint *)(puVar8 + 8) = -(uint)((puVar4[0x62] & 8) == 0) >> 0x1f;
    }
  }
  else {
    *(undefined4 *)(puVar8 + 8) = 1;
  }
  if (puVar9[10] == 1) {
    *(undefined4 *)(puVar8 + 10) = 1;
  }
  else {
    *(undefined4 *)(puVar8 + 10) = 0;
  }
  *(uint *)(puVar8 + 0x16) = ~-(uint)((puVar4[0x62] & 0x100) == 0) >> 0x1f;
  *(undefined4 *)(pcVar6 + 0xc) = *puVar9;
  *(undefined4 *)(pcVar6 + 0x10) = puVar9[1];
  *(undefined4 *)(pcVar6 + 0x14) = puVar9[2];
  *(undefined4 *)(pcVar6 + 0x18) = puVar4[2];
  *(undefined4 *)(pcVar6 + 0x1c) = *puVar4;
  if (DAT_0801d3c4 < uVar11) {
    uVar11 = DAT_0801d3c4;
  }
  *(uint *)(puVar8 + 0x1e) = uVar11;
  *(uint *)(puVar8 + 0x1a) = ~-(uint)(*(int *)(puVar8 + 0x1e) == 0) >> 0x1f;
  *(uint *)(puVar8 + 0x18) = -(uint)(*(int *)(puVar8 + 0x20) == 0) >> 0x1f;
  if (*(int *)(puVar8 + 0x1a) == 1) {
    puVar8[0x1c] = (short)*(undefined4 *)(pcVar6 + 0x38);
    puVar8[0x1d] = (short)*(undefined4 *)(pcVar6 + 0x3c);
    if (puVar4[99] == 1) {
      uVar11 = puVar4[100];
      uVar13 = (ushort)puVar4[0x65];
      if ((uint)(ushort)DAT_0801d2b8[0x1d] < (puVar4[0x65] & 0xffff)) {
        uVar13 = DAT_0801d2b8[0x1d];
      }
      puVar8[0x1d] = uVar13;
      uVar13 = (ushort)uVar11;
      if ((uVar11 & 0xffff) < (uint)(ushort)DAT_0801d2b8[0x1c]) {
        uVar13 = DAT_0801d2b8[0x1c];
      }
      puVar8[0x1c] = uVar13;
    }
    else if ((puVar4[0x6e] & 1) != 0) {
      if ((puVar4[0x92] == 1) && ((puVar4[0x8e] & 0xffff) < (uint)(ushort)puVar8[0x1d])) {
        puVar8[0x1d] = (short)puVar4[0x8e];
      }
      else if ((*(int *)(DAT_0801d498 + 0x28) == 1) &&
              ((puVar4[0x89] & 0xffff) < (uint)(ushort)puVar8[0x1d])) {
        puVar8[0x1d] = (short)puVar4[0x89];
      }
      else if (*(int *)(DAT_0801d498 + 0x14) == 1) {
        uVar13 = (ushort)puVar4[0x84];
        if ((uint)(ushort)DAT_0801d2b8[0x1d] < (puVar4[0x84] & 0xffff)) {
          uVar13 = DAT_0801d2b8[0x1d];
        }
        puVar8[0x1d] = uVar13;
      }
      if ((puVar4[0x74] == 1) && ((uint)(ushort)puVar8[0x1c] < (puVar4[0x70] & 0xffff))) {
        puVar8[0x1c] = (short)puVar4[0x70];
      }
      else if ((puVar4[0x79] == 1) && ((uint)(ushort)puVar8[0x1c] < (puVar4[0x75] & 0xffff))) {
        puVar8[0x1c] = (short)puVar4[0x75];
      }
      else if ((puVar4[0x7e] == 1) && ((uint)(ushort)puVar8[0x1c] < (puVar4[0x7a] & 0xffff))) {
        puVar8[0x1c] = (short)puVar4[0x7a];
      }
      else if (puVar4[0x83] == 1) {
        uVar13 = (ushort)puVar4[0x7f];
        if ((puVar4[0x7f] & 0xffff) < (uint)(ushort)DAT_0801d2b8[0x1c]) {
          uVar13 = DAT_0801d2b8[0x1c];
        }
        puVar8[0x1c] = uVar13;
      }
    }
    if ((ushort)puVar8[0x1c] < (ushort)puVar8[0x1d]) {
      puVar8[0x1d] = puVar8[0x1c];
      puVar8[0x1c] = 0;
    }
    uVar13 = puVar8[0x1d];
    if (uVar13 == puVar8[0x1c]) {
      sVar2 = puVar8[0x1c] + 0x18;
      if (uVar13 < 0x19) {
        puVar8[0x1c] = sVar2;
      }
      else {
        puVar8[0x1d] = uVar13 - 0x18;
        puVar8[0x1c] = sVar2;
      }
    }
    if ((int)((uint)(ushort)puVar8[0x1c] - (uint)(ushort)puVar8[0x1d]) < 6) {
      puVar8[0x1c] = puVar8[0x1c] + 5;
      puVar8[0x1d] = puVar8[0x1d] - 5;
    }
    puVar10 = DAT_0801d608;
    DAT_0801d608[1] = 1000;
    for (uVar11 = 0; uVar12 = 7, uVar11 < 8; uVar11 = uVar11 + 1) {
      uVar13 = *(ushort *)(DAT_0801d5b4 + uVar11 * 2);
      uVar18 = signed_divmod((uint)puVar10[0x1c] - (uint)puVar10[0x1d],(uint)uVar13);
      if ((uint)uVar18 < 0xb) {
        puVar10[1] = uVar13;
        uVar12 = uVar11;
        break;
      }
    }
    iVar15 = *(int *)(DAT_0801d5b8 + uVar12 * 4);
    *(undefined2 *)(DAT_0801d618 + 0x100) = *(undefined2 *)(DAT_0801d5b4 + iVar15 * 2);
    for (; -1 < iVar15; iVar15 = iVar15 + -1) {
      uVar13 = *(ushort *)(DAT_0801d5b4 + iVar15 * 2);
      uVar18 = signed_divmod((uint)puVar10[0x1c] - (uint)puVar10[0x1d],(uint)uVar13);
      if (0x19 < (uint)uVar18) break;
      *puVar10 = uVar13;
    }
    if (*(uint *)(puVar10 + 0x1e) < 0xc9) {
      uVar11 = mul32_low(*(uint *)(pcVar6 + 0x1c),200);
    }
    else {
      uVar11 = mul32_low(*(uint *)(pcVar6 + 0x1c),*(uint *)(puVar10 + 0x1e));
    }
    puVar10 = DAT_0801d608;
    *(undefined4 *)(DAT_0801d608 + 4) = DAT_0801d61c;
    for (uVar12 = 0; uVar16 = 0x10, uVar12 < 0x11; uVar12 = uVar12 + 1) {
      uVar16 = *(uint *)(DAT_0801d620 + uVar12 * 4);
      uVar18 = unsigned_divmod(uVar11,uVar16);
      if ((uint)uVar18 < 10) {
        *(uint *)(puVar10 + 4) = uVar16;
        uVar16 = uVar12;
        break;
      }
    }
    iVar15 = DAT_0801d620;
    puVar10 = DAT_0801d608;
    iVar14 = *(int *)(DAT_0801d620 + uVar16 * 4 + 0x44);
    *(undefined4 *)(DAT_0801d608 + 2) = *(undefined4 *)(DAT_0801d620 + iVar14 * 4);
    for (; -1 < iVar14; iVar14 = iVar14 + -1) {
      uVar12 = *(uint *)(iVar15 + iVar14 * 4);
      uVar18 = unsigned_divmod(uVar11,uVar12);
      if (0x1e < (uint)uVar18) {
        return;
      }
      *(uint *)(puVar10 + 2) = uVar12;
    }
  }
  return;
}


/* @0801d3c8 pdf_write_cache_window OK */

uint __stdcall_softfp pdf_write_cache_window(byte *src,uint size)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint count;
  
  piVar2 = DAT_0801d6a4;
  iVar1 = DAT_0801d66c;
  if (0x2000 < size) {
    size = 0x2000;
  }
  count = size;
  if ((*(uint *)(DAT_0801d66c + 0x10) < 0x2000) &&
     (uVar3 = 0x2000 - *(uint *)(DAT_0801d66c + 0x10), uVar3 <= size)) {
    count = uVar3;
  }
  uVar3 = size - count;
  if (*DAT_0801d6a4 == 0) {
    iVar4 = usb_check_disconnect_latch();
    if (iVar4 == 0) {
      if (count != 0) {
        iVar4 = *(int *)(iVar1 + 0x10);
        mem_copy_bytes((void *)(DAT_0801d6d0 + iVar4),src,count);
        uVar5 = iVar4 + count;
        *(uint *)(iVar1 + 0x10) = uVar5;
        if (0x1fff < uVar5) {
          *(undefined4 *)(iVar1 + 0x10) = 0;
          iVar4 = *(int *)(iVar1 + 0x14) + 1;
          *(int *)(iVar1 + 0x14) = iVar4;
          if ((uint)(*(int *)(iVar1 + 0xc) * *DAT_0801d6d4) < (uint)(iVar4 * 0x2000)) {
            *piVar2 = 1;
          }
        }
      }
      if ((*piVar2 == 0) && (uVar3 != 0)) {
        iVar4 = *(int *)(iVar1 + 0x10);
        mem_copy_bytes((void *)(DAT_0801d6d0 + iVar4),src + count,uVar3);
        uVar3 = iVar4 + uVar3;
        *(uint *)(iVar1 + 0x10) = uVar3;
        if (0x1fff < uVar3) {
          *(undefined4 *)(iVar1 + 0x10) = 0;
          iVar4 = *(int *)(iVar1 + 0x14) + 1;
          *(int *)(iVar1 + 0x14) = iVar4;
          if ((uint)(*(int *)(iVar1 + 0xc) * *DAT_0801d6d4) < (uint)(iVar4 * 0x2000)) {
            *piVar2 = 1;
          }
        }
      }
      *(uint *)(iVar1 + 8) = *(int *)(iVar1 + 8) + size;
      return size;
    }
    *piVar2 = 1;
  }
  return size;
}


/* @0801d49c pdf_buffer_output OK */

void __stdcall_softfp pdf_buffer_output(byte *src,uint size)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = DAT_0801d7bc;
  if (0xa00 < size) {
    size = 0xa00;
  }
  uVar3 = *(uint *)(DAT_0801d7bc + 0x3c);
  if (uVar3 < 0xa00) {
    uVar2 = 0xa00 - *(int *)(DAT_0801d7bc + 0x10);
    if (uVar2 <= size) {
      size = uVar2;
    }
    mem_copy_bytes((void *)(DAT_0801d7bc + uVar3 + 0x1c4),src,size);
    *(uint *)(iVar1 + 0x3c) = uVar3 + size;
    pdf_update_crc_and_position(src,size);
  }
  return;
}


/* @0801d4de pdf_update_crc_and_position OK */

void __stdcall_softfp pdf_update_crc_and_position(byte *src,uint size)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = DAT_0801d66c;
  if (*(int *)(DAT_0801d66c + 0x1c) == 1) {
    uVar1 = crc_update_bytes(src,size,*(uint *)(DAT_0801d66c + 0x24));
    *(uint *)(iVar2 + 0x24) = uVar1;
  }
  if (*(int *)(iVar2 + 0x18) == 1) {
    uVar1 = crc_update_bytes(src,size,*(uint *)(iVar2 + 0x20));
    *(uint *)(iVar2 + 0x20) = uVar1;
  }
  if (0x2000 < size) {
    size = 0x2000;
  }
  *(uint *)(iVar2 + 8) = *(int *)(iVar2 + 8) + size;
  iVar2 = usb_check_disconnect_latch();
  *DAT_0801d6a4 = iVar2;
  return;
}


/* @0801d522 append_utf16_bounded OK */

uint __stdcall_softfp append_utf16_bounded(byte *src,byte *dst,uint offset,uint max_bytes)

{
  uint uVar1;
  uint count;
  uint uVar2;
  
  uVar1 = 0;
  do {
    uVar2 = uVar1;
    count = max_bytes;
    if (max_bytes <= uVar2) break;
    uVar1 = uVar2 + 2;
  } while (((max_bytes < uVar1) || (src[uVar2] != 0)) || (count = uVar2, (src + uVar2)[1] != 0));
  mem_copy_bytes(dst + offset,src,count);
  return count;
}


/* @0801d55a pdf_begin_object OK */

uint __stdcall_softfp pdf_begin_object(uint number)

{
  char *text;
  uint uVar1;
  
  text = DAT_0801d618;
  uVar1 = *(uint *)(DAT_0801d66c + 8);
  format_to_string(DAT_0801d618,DAT_0801d7c0,number);
  pdf_emit_string(text);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string((char *)(BYTE_ARRAY_0801d7c4 + 4));
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  return uVar1;
}


/* @0801d58a pdf_end_object OK */

void __stdcall_softfp pdf_end_object(void)

{
  pdf_emit_string((char *)(BYTE_ARRAY_0801d7c4 + 8));
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string(DAT_0801d7d0);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string(&DAT_0801d7d4);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  return;
}


/* @0801d5bc pdf_begin_stream OK */

uint __stdcall_softfp pdf_begin_stream(uint number)

{
  char *text;
  uint uVar1;
  
  text = DAT_0801d618;
  uVar1 = *(uint *)(DAT_0801d66c + 8);
  format_to_string(DAT_0801d618,DAT_0801d7c0,number);
  pdf_emit_string(text);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  format_to_string(text,DAT_0801d7d8,number + 1);
  pdf_emit_string(text);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string(DAT_0801d7dc);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  return uVar1;
}


/* @0801d60c pdf_emit_bytes OK */

void __stdcall_softfp pdf_emit_bytes(byte *src,uint length)

{
  (**(code **)(DAT_0801d7bc + 0x40))(src);
  return;
}


/* @0801d624 pdf_end_stream OK */

void __stdcall_softfp pdf_end_stream(void)

{
  pdf_emit_string(DAT_0801d7e0);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string(DAT_0801d7d0);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string(&DAT_0801d7d4);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  return;
}


/* @0801d64e pdf_write_xref_entry OK */

void __stdcall_softfp pdf_write_xref_entry(uint offset)

{
  char *text;
  
  text = DAT_0801d7e4;
  format_to_string(DAT_0801d7e4,DAT_0801d7e8,offset);
  pdf_emit_string(text);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  return;
}


/* @0801d670 pdf_prepare_stream_output OK */

void __stdcall_softfp pdf_prepare_stream_output(uint object)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0801d7bc;
  uVar2 = pdf_stream_header_size(*(uint *)(DAT_0801d7bc + 0x30));
  pdf_write_stream_length_objects(object + uVar2);
  if (*(int *)(iVar1 + 4) == 0) {
    *(undefined4 *)(iVar1 + 0x1c) = 0;
    uVar2 = crc_final_complement(*(uint *)(iVar1 + 0x24));
    *(uint *)(iVar1 + 0x24) = uVar2;
  }
  uVar2 = pdf_begin_stream(*(uint *)(iVar1 + 0x30));
  *(uint *)(iVar1 + 0x2c) = uVar2;
  *(undefined4 *)(iVar1 + 0x28) = *(undefined4 *)(iVar1 + 8);
  return;
}


/* @0801d6a8 pdf_stream_header_size OK */

uint __stdcall_softfp pdf_stream_header_size(uint number)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_0801d7bc;
  iVar1 = format_to_string((char *)(DAT_0801d7bc + 0x44),DAT_0801d7c0,number);
  iVar2 = format_to_string((char *)(iVar2 + 0x44),DAT_0801d7d8,number + 1);
  return iVar1 + iVar2 + 0xc;
}


/* @0801d6d8 pdf_write_stream_length_objects OK */

void __stdcall_softfp pdf_write_stream_length_objects(uint offset)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint in_r1;
  int iVar6;
  uint local_20;
  int local_1c;
  int local_18;
  
  iVar1 = DAT_0801d7bc;
  local_20 = in_r1 & 0xffffff00;
  iVar6 = *(int *)(DAT_0801d7bc + 8);
  uVar2 = pdf_stream_header_size(*(uint *)(DAT_0801d7bc + 0x30));
  uVar3 = pdf_stream_trailer_size();
  iVar4 = format_to_string((char *)(iVar1 + 0x44),DAT_0801d7c0,*(undefined4 *)(iVar1 + 0x30));
  iVar5 = format_to_string((char *)(iVar1 + 0x44),DAT_0801d7ec,0);
  local_18 = offset + uVar2 + uVar3 + iVar4 + iVar5 + 0x10;
  uVar2 = pdf_begin_stream(*(uint *)(iVar1 + 0x30));
  iVar4 = local_18;
  *(uint *)(iVar1 + 0x34) = uVar2;
  local_1c = *(int *)(iVar1 + 8);
  for (uVar2 = 0; uVar2 < 0x800 - (iVar6 + iVar4 & 0x7ffU); uVar2 = uVar2 + 1) {
    pdf_emit_bytes((byte *)&local_20,1);
  }
  pdf_emit_string(&DAT_0801d7d4);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  iVar4 = *(int *)(iVar1 + 8) - local_1c;
  pdf_end_stream();
  *(int *)(iVar1 + 0x30) = *(int *)(iVar1 + 0x30) + 1;
  *(undefined4 *)(iVar1 + 0x38) = *(undefined4 *)(iVar1 + 8);
  format_to_string((char *)(iVar1 + 0x44),DAT_0801d7c0);
  pdf_emit_string((char *)(iVar1 + 0x44));
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  format_to_string((char *)(iVar1 + 0x44),DAT_0801d7ec,iVar4 + -2);
  pdf_emit_string((char *)(iVar1 + 0x44));
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string(DAT_0801d7d0);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  pdf_emit_string(&DAT_0801d7d4);
  pdf_emit_string((char *)BYTE_ARRAY_0801d7c4);
  *(int *)(iVar1 + 0x30) = *(int *)(iVar1 + 0x30) + 1;
  return;
}


/* @0801d7f0 pdf_stream_trailer_size OK */

uint __stdcall_softfp pdf_stream_trailer_size(void)

{
  return 0x15;
}


/* @0801d7f4 format_to_string OK */

int __stdcall_softfp format_to_string(char *dest,char *format,...)

{
  int iVar1;
  undefined4 in_r2;
  undefined4 in_r3;
  char *local_1c;
  undefined4 *local_18;
  undefined4 uStack_14;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  local_18 = &uStack_8;
  local_1c = dest;
  uStack_14 = in_r3;
  uStack_8 = in_r2;
  uStack_4 = in_r3;
  iVar1 = format_engine((void *)((int)&DAT_0801d830 + DAT_0801d830),&local_1c,format,&local_18,0);
  *local_1c = '\0';
  if (-1 < iVar1) {
    iVar1 = (int)local_1c - (int)dest;
  }
  return iVar1;
}


/* @0801d834 f32_mul OK */

float __stdcall_softfp f32_mul(float x,float y)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  float fVar7;
  
  fVar7 = (float)(((uint)x ^ (uint)y) & 0x80000000);
  uVar4 = (uint)ABS(x) >> 0x17;
  if (uVar4 == 0) {
    uVar4 = (uint)ABS(y) >> 0x17;
  }
  else {
    uVar2 = (uint)ABS(y) >> 0x17;
    if (uVar2 != 0) {
      if (uVar4 == 0xff) {
        if (((uint)x & 0x7fffff) != 0) {
          return NAN;
        }
        if ((uVar2 == 0xff) && (((uint)y & 0x7fffff) != 0)) {
          return NAN;
        }
        uVar4 = 0x7f800000;
      }
      else if (uVar2 == 0xff) {
        uVar4 = 0x7f800000;
        if (((uint)y & 0x7fffff) != 0) {
          return NAN;
        }
      }
      else {
        iVar5 = uVar4 + uVar2;
        uVar4 = (int)x << 8;
        uVar2 = ((int)y << 8 | 0x80000000U) >> 8;
        uVar1 = uVar2 * ((uVar4 & 0xff00) >> 8);
        uVar3 = uVar2 * ((uVar4 & 0xff0000) >> 0x10) + (uVar1 >> 8);
        uVar2 = (uVar3 >> 8) + uVar2 * ((uVar4 | 0x80000000) >> 0x18);
        if (-1 < (int)uVar2) {
          uVar2 = uVar2 * 2;
          iVar5 = iVar5 + -1;
        }
        iVar6 = iVar5 + -0x7f;
        if (iVar5 < 0x7f) {
          uVar4 = 0;
          if ((iVar6 == -1) &&
             (uVar2 = (int)((uVar2 >> 8) << 9) >> 9, iVar5 = uVar2 + 2,
             0xfffffffd < uVar2 && iVar5 != 0)) {
            uVar4 = iVar5 * 0x800000;
          }
        }
        else if (iVar6 < 0xfe) {
          uVar4 = uVar2 << 0x18 | (uVar1 | uVar3) & 0xff;
          uVar4 = (uVar2 >> 8) + iVar6 * 0x800000 +
                  (uint)(0x80000000 < uVar4 || uVar4 + 0x80000000 < (uint)((uVar2 & 0x100) != 0));
        }
        else {
          uVar4 = 0x7f800000;
        }
      }
      return (float)(uVar4 | (uint)fVar7);
    }
  }
  if (uVar4 == 0xff) {
    return NAN;
  }
  return fVar7;
}


/* @0801d8e4 u32_to_f32 OK */

float __stdcall_softfp u32_to_f32(uint x)

{
  bool bVar1;
  bool bVar2;
  float fVar3;
  int iVar4;
  uint uVar5;
  bool bVar6;
  
  iVar4 = 0x9d;
  fVar3 = 0.0;
  if (x != 0) {
    for (; -1 < (int)x; x = x * 2) {
      iVar4 = iVar4 + -1;
    }
    bVar2 = (x & 0x100) != 0;
    uVar5 = x * 0x1000000;
    bVar1 = CARRY4(x * 0x2000000,(uint)bVar2);
    bVar6 = CARRY4(uVar5,uVar5) || bVar1;
    if (CARRY4(uVar5,uVar5) || bVar1) {
      bVar6 = x * 0x2000000 + (uint)bVar2 != 0;
    }
    fVar3 = (float)((x >> 8) + iVar4 * 0x800000 + (uint)bVar6);
  }
  return fVar3;
}


/* @0801d904 string_length OK */

uint __stdcall_softfp string_length(char *s)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = s + 1;
  do {
    cVar1 = *s;
    s = s + 1;
  } while (cVar1 != '\0');
  return (int)s - (int)pcVar2;
}


/* @0801d93e signed_divmod OK */

/* Return register pair: r0 quotient, r1 remainder. Packed in a 64-bit container for the decompiler.
    */

ulonglong __stdcall_softfp signed_divmod(int dividend,int divisor)

{
  uint uVar1;
  uint uVar2;
  undefined4 extraout_r0;
  undefined4 extraout_r1;
  int iVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  ulonglong uVar10;
  
  if ((dividend | divisor) < 0) {
    if (-1 < dividend) {
      uVar10 = unsigned_divmod(dividend,-divisor);
      return CONCAT44((int)(uVar10 >> 0x20),-(int)uVar10);
    }
    if (divisor < 0) {
      uVar10 = unsigned_divmod(-dividend,-divisor);
      return CONCAT44(-(int)(uVar10 >> 0x20),(int)uVar10);
    }
    if (divisor != 0) {
      uVar10 = unsigned_divmod(-dividend,divisor);
      return CONCAT44(-(int)(uVar10 >> 0x20),-(int)uVar10);
    }
LAB_0801d9ea:
    div32_zero_hook();
    return CONCAT44(extraout_r1,extraout_r0);
  }
  iVar3 = 0;
  uVar4 = (uint)dividend >> 8;
  if (uVar4 < (uint)divisor) {
    if ((uint)divisor <= (uint)dividend >> 4) goto LAB_0801d986;
    if ((uint)dividend >> 1 < (uint)divisor) {
      iVar3 = dividend - divisor;
      if ((uint)divisor > (uint)dividend) {
        iVar3 = dividend;
      }
      return CONCAT44(iVar3,(uint)((uint)divisor <= (uint)dividend));
    }
  }
  else {
    uVar2 = divisor << 8;
    if (uVar2 == 0) goto LAB_0801d9ea;
    iVar3 = -0x1000000;
    if (uVar2 <= uVar4) {
      iVar3 = -0x10000;
      uVar2 = divisor << 0x10;
      if ((uint)(divisor << 0x10) <= uVar4) {
        iVar3 = -0x100;
        uVar2 = divisor << 0x18;
      }
    }
    divisor = uVar2;
    if ((uint)divisor <= (uint)dividend >> 4) goto LAB_0801d986;
  }
  while( true ) {
    bVar7 = (uint)divisor <= (uint)dividend >> 3;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -8;
    }
    bVar5 = (uint)(divisor * 8) <= (uint)dividend;
    bVar8 = (uint)divisor <= uVar4 >> 2;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -4;
    }
    bVar9 = (uint)divisor <= uVar2 >> 1;
    dividend = uVar2;
    if (bVar9) {
      dividend = uVar2 + divisor * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 +
            (uint)(bVar8 && (uint)(divisor * 4) <= uVar4)) * 2 +
            (uint)(bVar9 && (uint)(divisor * 2) <= uVar2);
    bVar7 = (uint)divisor <= (uint)dividend;
    if (bVar7) {
      dividend = dividend - divisor;
    }
    iVar3 = uVar4 * 2 + (uint)bVar7;
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)bVar7)) break;
    divisor = (uint)divisor >> 8;
LAB_0801d986:
    bVar7 = (uint)divisor <= (uint)dividend >> 7;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -0x80;
    }
    bVar5 = (uint)(divisor * 0x80) <= (uint)dividend;
    bVar8 = (uint)divisor <= uVar4 >> 6;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -0x40;
    }
    bVar9 = (uint)divisor <= uVar2 >> 5;
    uVar1 = uVar2;
    if (bVar9) {
      uVar1 = uVar2 + divisor * -0x20;
    }
    bVar6 = (uint)divisor <= uVar1 >> 4;
    dividend = uVar1;
    if (bVar6) {
      dividend = uVar1 + divisor * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 +
             (uint)(bVar8 && (uint)(divisor * 0x40) <= uVar4)) * 2 +
            (uint)(bVar9 && (uint)(divisor * 0x20) <= uVar2)) * 2 +
            (uint)(bVar6 && (uint)(divisor * 0x10) <= uVar1);
  }
  return CONCAT44(dividend,iVar3);
}


/* @0801d944 unsigned_divmod OK */

/* Return register pair: r0 quotient, r1 remainder. Packed in a 64-bit container for the decompiler.
    */

ulonglong __stdcall_softfp unsigned_divmod(uint dividend,uint divisor)

{
  uint uVar1;
  uint uVar2;
  undefined4 extraout_r0;
  undefined4 extraout_r1;
  int iVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  
  iVar3 = 0;
  uVar4 = dividend >> 8;
  if (uVar4 < divisor) {
    if (divisor <= dividend >> 4) goto LAB_0801d986;
    if (dividend >> 1 < divisor) {
      uVar4 = dividend - divisor;
      if (divisor > dividend) {
        uVar4 = dividend;
      }
      return CONCAT44(uVar4,(uint)(divisor <= dividend));
    }
  }
  else {
    uVar2 = divisor << 8;
    if (uVar2 == 0) {
      div32_zero_hook();
      return CONCAT44(extraout_r1,extraout_r0);
    }
    iVar3 = -0x1000000;
    if (uVar2 <= uVar4) {
      iVar3 = -0x10000;
      uVar2 = divisor << 0x10;
      if (divisor << 0x10 <= uVar4) {
        iVar3 = -0x100;
        uVar2 = divisor << 0x18;
      }
    }
    divisor = uVar2;
    if (divisor <= dividend >> 4) goto LAB_0801d986;
  }
  while( true ) {
    bVar7 = divisor <= dividend >> 3;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -8;
    }
    bVar5 = divisor * 8 <= dividend;
    bVar8 = divisor <= uVar4 >> 2;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -4;
    }
    bVar9 = divisor <= uVar2 >> 1;
    dividend = uVar2;
    if (bVar9) {
      dividend = uVar2 + divisor * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 + (uint)(bVar8 && divisor * 4 <= uVar4)) * 2 +
            (uint)(bVar9 && divisor * 2 <= uVar2);
    bVar7 = divisor <= dividend;
    if (bVar7) {
      dividend = dividend - divisor;
    }
    iVar3 = uVar4 * 2 + (uint)bVar7;
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)bVar7)) break;
    divisor = divisor >> 8;
LAB_0801d986:
    bVar7 = divisor <= dividend >> 7;
    uVar4 = dividend;
    if (bVar7) {
      uVar4 = dividend + divisor * -0x80;
    }
    bVar5 = divisor * 0x80 <= dividend;
    bVar8 = divisor <= uVar4 >> 6;
    uVar2 = uVar4;
    if (bVar8) {
      uVar2 = uVar4 + divisor * -0x40;
    }
    bVar9 = divisor <= uVar2 >> 5;
    uVar1 = uVar2;
    if (bVar9) {
      uVar1 = uVar2 + divisor * -0x20;
    }
    bVar6 = divisor <= uVar1 >> 4;
    dividend = uVar1;
    if (bVar6) {
      dividend = uVar1 + divisor * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar5)) * 2 + (uint)(bVar8 && divisor * 0x40 <= uVar4)) *
             2 + (uint)(bVar9 && divisor * 0x20 <= uVar2)) * 2 +
            (uint)(bVar6 && divisor * 0x10 <= uVar1);
  }
  return CONCAT44(dividend,iVar3);
}


/* @0801d9f2 app_SVCall_trap WARN */

void __stdcall_softfp app_SVCall_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0801d9f4 time_zone_offset_seconds OK */

longlong __stdcall_softfp time_zone_offset_seconds(uint epoch)

{
  int iVar1;
  L434_TM *pLVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  ulonglong uVar6;
  longlong lVar7;
  uint local_68;
  int iStack_64;
  undefined8 local_60;
  undefined8 local_58;
  uint local_50;
  undefined8 local_48;
  L434_TM local_40;
  
  mem_fill_aligned(&local_40,0x2c,0);
  iVar1 = DAT_0801dce4;
  local_60 = mul64_low((longlong)*(int *)(DAT_0801dce4 + 0x25c),0x3c);
  uVar6 = mul64_low((longlong)*(int *)(iVar1 + 0x1ac),0x3c);
  if (*(int *)(iVar1 + 0x18) == 1) {
    local_58._0_4_ = (uint)uVar6;
    local_58._4_4_ = (int)(uVar6 >> 0x20);
    local_68 = (uint)local_58 + epoch;
    iStack_64 = local_58._4_4_ + (uint)CARRY4((uint)local_58,epoch);
    if ((*(uint *)(iVar1 + 0x20) >> 0xc & 0xf) < (*(uint *)(iVar1 + 0x1c) >> 0xc & 0xf)) {
      bVar5 = CARRY4((uint)local_60,local_68);
      local_68 = (uint)local_60 + local_68;
      iStack_64 = local_60._4_4_ + iStack_64 + (uint)bVar5;
    }
    local_58 = uVar6;
    pLVar2 = time_breakdown_utc((longlong *)&local_68);
    uVar3 = *(uint *)(iVar1 + 0x1c);
    local_40.mday =
         calendar_rule_day(uVar3 & 0xff,uVar3 >> 8 & 0xf,uVar3 >> 0xc & 0xf,
                           pLVar2->year + DAT_0801dce8 & 0xffff);
    local_40.sec = 0;
    uVar3 = *(uint *)(iVar1 + 0x1c);
    local_40.min = uVar3 >> 0x18;
    local_40.hour = uVar3 >> 0x10 & 0xff;
    local_40.mon = uVar3 >> 0xc & 0xf;
    local_40.year = pLVar2->year;
    local_40.wday = 0;
    local_40.yday = 0;
    local_40.isdst = 0;
    local_48 = time_compose_seconds(&local_40);
    local_50 = *(uint *)(iVar1 + 0x20) >> 0xc;
    if ((local_50 & 0xf) < (*(uint *)(iVar1 + 0x1c) >> 0xc & 0xf)) {
      local_48._4_4_ = (int)((ulonglong)local_48 >> 0x20);
      local_48 = CONCAT44(local_60._4_4_ + local_48._4_4_ +
                          (uint)CARRY4((uint)local_60,(uint)local_48),
                          (uint)local_60 + (uint)local_48);
    }
    local_40.mday =
         calendar_rule_day(*(uint *)(iVar1 + 0x20) & 0xff,*(uint *)(iVar1 + 0x20) >> 8 & 0xf,
                           local_50 & 0xf,pLVar2->year + DAT_0801dce8 & 0xffff);
    local_40.sec = 0;
    uVar3 = *(uint *)(iVar1 + 0x20);
    local_40.min = uVar3 >> 0x18;
    local_40.hour = uVar3 >> 0x10 & 0xff;
    local_40.mon = uVar3 >> 0xc & 0xf;
    local_40.year = pLVar2->year;
    local_40.wday = 0;
    local_40.yday = 0;
    local_40.isdst = 0;
    lVar7 = time_compose_seconds(&local_40);
    uVar3 = (uint)(lVar7 + local_60);
    iVar4 = (int)(lVar7 + local_60 >> 0x20);
    if ((*(uint *)(iVar1 + 0x20) >> 0xc & 0xf) < (*(uint *)(iVar1 + 0x1c) >> 0xc & 0xf)) {
      iVar1 = -(uint)local_60;
      iVar4 = (iVar4 - local_60._4_4_) - (uint)(uVar3 < (uint)local_60);
    }
    else {
      iVar1 = (uint)local_60 * -2;
      iVar4 = (iVar4 - (local_60._4_4_ * 2 + (uint)CARRY4((uint)local_60,(uint)local_60))) -
              (uint)(uVar3 < (uint)local_60 * 2);
    }
    uVar3 = uVar3 + iVar1;
    uVar6 = local_58;
    if ((iVar4 < local_48._4_4_) || ((iVar4 <= local_48._4_4_ && (uVar3 < (uint)local_48)))) {
      if ((local_48._4_4_ < iStack_64) ||
         (((local_48._4_4_ <= iStack_64 && ((uint)local_48 <= local_68)) ||
          ((iStack_64 <= iVar4 && ((iStack_64 < iVar4 || (local_68 < uVar3)))))))) {
        local_58 = CONCAT44(local_60._4_4_ + local_58._4_4_ +
                            (uint)CARRY4((uint)local_60,(uint)local_58),
                            (uint)local_60 + (uint)local_58);
        uVar6 = local_58;
      }
    }
    else if (((local_48._4_4_ <= iStack_64) &&
             (((local_48._4_4_ < iStack_64 || ((uint)local_48 <= local_68)) && (iStack_64 <= iVar4))
             )) && ((iStack_64 < iVar4 || (local_68 < uVar3)))) {
      local_58 = CONCAT44(local_60._4_4_ + local_58._4_4_ +
                          (uint)CARRY4((uint)local_60,(uint)local_58),
                          (uint)local_60 + (uint)local_58);
      uVar6 = local_58;
    }
  }
  local_58 = uVar6;
  return local_58;
}


/* @0801dbc4 format_localized_float OK */

uint __stdcall_softfp format_localized_float(float value,char *dst,uint capacity)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  double value_00;
  uint digits;
  
  digits = 1;
  value_00 = f32_to_f64(value);
  iVar1 = format_decimal_checked(value_00,dst,capacity,digits);
  if (iVar1 < 1) {
    format_to_string(dst,(char *)BYTE_ARRAY_0801ddf8);
    return digits;
  }
  if (*(int *)(DAT_0801dce4 + 0x14) == 1) {
    uVar2 = string_length(dst);
    for (uVar3 = 0; uVar3 < uVar2; uVar3 = uVar3 + 1) {
      if (dst[uVar3] == '.') {
        dst[uVar3] = ',';
        return digits;
      }
    }
  }
  return digits;
}


/* @0801dc10 time_format_compact OK */

void __stdcall_softfp time_format_compact(uint epoch,int offset,char *dst)

{
  L434_TM *tm;
  int local_18;
  int iStack_14;
  
  local_18 = offset + epoch;
  iStack_14 = (offset >> 0x1f) + (uint)CARRY4(offset,epoch);
  tm = time_breakdown_utc((longlong *)&local_18);
  time_strftime(dst,0xf,s__Y_m_d_H_M_S_0801dc94,tm);
  return;
}


/* @0801dc3c time_format_pdf_date OK */

void __stdcall_softfp time_format_pdf_date(uint epoch,int offset,char *dst)

{
  L434_TM *tm;
  uint uVar1;
  int local_18;
  int iStack_14;
  
  local_18 = offset + epoch;
  iStack_14 = (offset >> 0x1f) + (uint)CARRY4(offset,epoch);
  tm = time_breakdown_utc((longlong *)&local_18);
  if (offset == 0) {
    time_strftime(dst,0x14,s__Y_m_d_H_M_SZ_0801dc84,tm);
    return;
  }
  uVar1 = time_strftime(dst,0x14,s__Y_m_d_H_M_S_0801dc94,tm);
  time_format_offset(0,offset,dst + uVar1);
  return;
}


/* @0801dca4 time_format_clock OK */

void __stdcall_softfp time_format_clock(uint epoch,int offset,char *dst)

{
  L434_TM *tm;
  int local_18;
  int iStack_14;
  
  local_18 = offset + epoch;
  iStack_14 = (offset >> 0x1f) + (uint)CARRY4(offset,epoch);
  tm = time_breakdown_utc((longlong *)&local_18);
  if (*DAT_0801dfac == 1) {
    time_strftime(dst,0xc,s__I__M__S__p_0801dcec,tm);
    return;
  }
  time_strftime(dst,9,s__H__M__S_0801dcf8,tm);
  return;
}


/* @0801dd04 time_format_iso8601 OK */

void __stdcall_softfp time_format_iso8601(uint epoch,int offset,char *dst)

{
  L434_TM *tm;
  uint uVar1;
  int local_18;
  int iStack_14;
  
  local_18 = offset + epoch;
  iStack_14 = (offset >> 0x1f) + (uint)CARRY4(offset,epoch);
  tm = time_breakdown_utc((longlong *)&local_18);
  if (offset == 0) {
    time_strftime(dst,0x1e,s__Y__m__dT_H__M__SZ_0801dd4c,tm);
    return;
  }
  uVar1 = time_strftime(dst,0x1e,s__Y__m__dT_H__M__S_0801dd60,tm);
  time_format_offset(1,offset,dst + uVar1);
  return;
}


/* @0801dd74 time_format_offset OK */

void __stdcall_softfp time_format_offset(int iso,int seconds,char *dst)

{
  L434_TM *pLVar1;
  int local_20;
  int iStack_1c;
  
  local_20 = 0;
  iStack_1c = 0;
  time_breakdown_utc((longlong *)&local_20);
  if (seconds == 0) {
    format_to_string(dst,&DAT_0801dfb0);
    return;
  }
  iStack_1c = seconds >> 0x1f;
  if (seconds < 0) {
    local_20 = -seconds;
    iStack_1c = -(uint)(seconds != 0) - iStack_1c;
    pLVar1 = time_breakdown_utc((longlong *)&local_20);
    if (iso == 1) {
      time_strftime(dst,7,s___H__M_0801ddfc,pLVar1);
      return;
    }
    time_strftime(dst,9,s___H__M__0801de04,pLVar1);
    return;
  }
  local_20 = seconds;
  pLVar1 = time_breakdown_utc((longlong *)&local_20);
  if (iso == 1) {
    time_strftime(dst,7,s___H__M_0801de0c,pLVar1);
    return;
  }
  time_strftime(dst,9,s___H__M__0801de14,pLVar1);
  return;
}


/* @0801de1c time_format_duration OK */

void __stdcall_softfp time_format_duration(int duration,char *dst)

{
  int iVar1;
  char *dst_00;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  ulonglong uVar8;
  char local_3c [32];
  int iStack_1c;
  char *local_18;
  
  iStack_1c = duration;
  local_18 = dst;
  mem_fill_aligned(local_3c,0x20,0);
  uVar6 = DAT_0801dfb4;
  uVar8 = unsigned_divmod(duration,DAT_0801dfb4);
  iVar4 = (int)uVar8;
  uVar6 = duration - iVar4 * uVar6;
  uVar8 = unsigned_divmod(uVar6,0xe10);
  iVar7 = (int)uVar8;
  uVar6 = uVar6 + iVar7 * -0xe10;
  uVar8 = unsigned_divmod(uVar6,0x3c);
  iVar2 = (int)uVar8;
  uVar8 = unsigned_divmod(uVar6,0x3c);
  iVar1 = DAT_0801e11c;
  iVar5 = (int)(uVar8 >> 0x20);
  if (iVar4 == 0) {
    if (iVar7 == 0) {
      if (iVar2 != 0) {
        uVar6 = format_to_string(local_3c,(char *)BYTE_ARRAY_0801e120,iVar2);
        string_append_limited((char *)(iVar1 + DAT_0801e12c),local_3c,uVar6,5);
      }
    }
    else {
      uVar6 = format_to_string(local_3c,(char *)BYTE_ARRAY_0801e120,iVar7);
      uVar3 = string_append_limited((char *)(iVar1 + DAT_0801e128),local_3c,uVar6,5);
      iVar4 = format_to_string(local_3c + uVar6 + uVar3,(char *)BYTE_ARRAY_0801dfb8,iVar2);
      string_append_limited((char *)(iVar1 + DAT_0801e12c),local_3c,uVar6 + uVar3 + iVar4,5);
    }
  }
  else {
    uVar6 = format_to_string(local_3c,(char *)BYTE_ARRAY_0801e120,iVar4);
    uVar3 = string_append_limited((char *)(iVar1 + DAT_0801e124),local_3c,uVar6,5);
    iVar4 = format_to_string(local_3c + uVar6 + uVar3,(char *)BYTE_ARRAY_0801dfb8,iVar7);
    uVar3 = uVar6 + uVar3 + iVar4;
    uVar6 = string_append_limited((char *)(iVar1 + DAT_0801e128),local_3c,uVar3,5);
    iVar7 = uVar3 + uVar6;
    iVar4 = format_to_string(local_3c + iVar7,(char *)BYTE_ARRAY_0801dfb8,iVar2);
    string_append_limited((char *)(iVar1 + DAT_0801e12c),local_3c,iVar7 + iVar4,5);
  }
  dst_00 = local_18;
  if (iVar5 == 0) {
    if (local_3c[0] == '\0') {
      uVar6 = format_to_string(local_18,(char *)(BYTE_ARRAY_0801e1de + 2));
      string_append_limited((char *)(iVar1 + DAT_0801e12c),dst_00,uVar6,5);
    }
    else {
      uVar6 = string_length(local_3c);
      string_append_limited(local_3c,dst_00,0,uVar6);
    }
  }
  else if (local_3c[0] == '\0') {
    uVar6 = format_to_string(local_18,(char *)BYTE_ARRAY_0801e120,iVar5);
    string_append_limited((char *)(iVar1 + 0xc50),dst_00,uVar6,5);
  }
  else {
    uVar6 = string_length(local_3c);
    uVar6 = string_append_limited(local_3c,dst_00,0,uVar6);
    iVar4 = format_to_string(dst_00 + uVar6,(char *)BYTE_ARRAY_0801dfb8,iVar5);
    string_append_limited((char *)(iVar1 + 0xc50),dst_00,uVar6 + iVar4,5);
  }
  return;
}


/* @0801dfc0 time_format_calendar OK */

void __stdcall_softfp time_format_calendar(uint epoch,int offset,char *dst)

{
  int iVar1;
  L434_TM *tm;
  uint uVar2;
  uint uVar3;
  char *src;
  char acStack_48 [8];
  char acStack_40 [32];
  int local_20;
  int iStack_1c;
  uint local_18;
  
  iVar1 = DAT_0801e11c;
  src = (char *)(DAT_0801e11c + DAT_0801e1e4);
  local_18 = offset;
  mem_fill_aligned(acStack_40,0x20,0);
  mem_fill_aligned(acStack_48,6,0);
  local_20 = local_18 + epoch;
  iStack_1c = ((int)local_18 >> 0x1f) + (uint)CARRY4(local_18,epoch);
  tm = time_breakdown_utc((longlong *)&local_20);
  switch(tm->mon) {
  case 0:
    break;
  case 1:
    src = (char *)(iVar1 + DAT_0801e1e8);
    break;
  case 2:
    src = (char *)(iVar1 + DAT_0801e1ec);
    break;
  case 3:
    src = (char *)(iVar1 + DAT_0801e1f0);
    break;
  case 4:
    src = (char *)(iVar1 + DAT_0801e1f4);
    break;
  case 5:
    src = (char *)(iVar1 + DAT_0801e1f8);
    break;
  case 6:
    src = (char *)(iVar1 + DAT_0801e1fc);
    break;
  case 7:
    src = (char *)(iVar1 + DAT_0801e200);
    break;
  case 8:
    src = (char *)(iVar1 + DAT_0801e204);
    break;
  case 9:
    src = (char *)(iVar1 + DAT_0801e208);
    break;
  case 10:
    src = (char *)(iVar1 + DAT_0801e20c);
    break;
  case 0xb:
    src = (char *)(iVar1 + DAT_0801e210);
    break;
  default:
    time_strftime(acStack_48,3,(char *)BYTE_ARRAY_0801e214,tm);
    src = acStack_48;
  }
  uVar2 = *(uint *)(iVar1 + 0x1b0);
  if (uVar2 == 1) {
    time_strftime(acStack_40,0xb,s__d__m__Y_0801e230,tm);
    goto LAB_0801e106;
  }
  if (uVar2 != 0) {
    if (uVar2 == 3) {
      time_strftime(acStack_40,0xb,s__m__d__Y_0801e248,tm);
      goto LAB_0801e106;
    }
    if (uVar2 < 3) {
      time_strftime(acStack_40,0xb,s__Y__m__d_0801e23c,tm);
      goto LAB_0801e106;
    }
    if (uVar2 == 5) {
      uVar2 = format_to_string(acStack_40,s__02i__0801e260,tm->mday);
      uVar3 = string_append_limited(src,acStack_40,uVar2,5);
      format_to_string(acStack_40 + uVar2 + uVar3,(char *)BYTE_ARRAY_0801e21c,
                       tm->year + DAT_0801e218);
      goto LAB_0801e106;
    }
    if (uVar2 < 5) {
      uVar2 = string_append_limited(src,acStack_40,0,5);
      format_to_string(acStack_40 + uVar2,s___02i__i_0801e254,tm->mday,tm->year + DAT_0801e218);
      goto LAB_0801e106;
    }
  }
  time_strftime(acStack_40,0xb,s__d__m__Y_0801e224,tm);
LAB_0801e106:
  uVar2 = string_length(acStack_40);
  string_append_limited(acStack_40,dst,0,uVar2);
  return;
}


/* @0801e130 calendar_rule_day OK */

uint __stdcall_softfp calendar_rule_day(uint occurrence,uint weekday,uint month,uint year)

{
  char cVar1;
  uint uVar2;
  byte bVar3;
  undefined1 local_1c;
  undefined1 local_18;
  
  bVar3 = 1;
  local_1c = 1;
  do {
    if (7 < bVar3) {
LAB_0801e184:
      return (uint)local_1c;
    }
    uVar2 = calendar_weekday((uint)bVar3,month,year);
    if ((weekday & 0xff) == uVar2) {
      local_18 = (byte)occurrence;
      if (local_18 < 4) {
        cVar1 = local_18 * '\a';
      }
      else if (bVar3 + 0x1c < 0x20) {
        cVar1 = '\x1c';
      }
      else {
        cVar1 = '\x15';
      }
      local_1c = bVar3 + cVar1;
      goto LAB_0801e184;
    }
    bVar3 = bVar3 + 1;
  } while( true );
}


/* @0801e18a calendar_weekday OK */

uint __stdcall_softfp calendar_weekday(uint day,uint month,int year)

{
  L434_TM *pLVar1;
  longlong local_48;
  L434_TM local_40;
  
  local_48 = 0;
  time_breakdown_utc(&local_48);
  mem_fill_aligned(&local_40,0x2c,0);
  local_40.sec = 0;
  local_40.min = 0;
  local_40.hour = 0xc;
  local_40.year = year + DAT_0801e220;
  local_40.wday = 0;
  local_40.yday = 0;
  local_40.isdst = 0;
  local_40.mday = day;
  local_40.mon = month;
  local_48 = time_compose_seconds(&local_40);
  pLVar1 = time_breakdown_utc(&local_48);
  return pLVar1->wday & 0xff;
}


/* @0801e268 state_load OK */

void __stdcall_softfp state_load(void)

{
  int iVar1;
  
  iVar1 = state_check();
  if (iVar1 == 0) {
    state_reset_with_rtc();
    return;
  }
  state_restore_from_eeprom();
  return;
}


/* @0801e27e state_reset_with_rtc OK */

void __stdcall_softfp state_reset_with_rtc(void)

{
  uint *puVar1;
  int iVar2;
  uint value;
  longlong lVar3;
  
  lVar3 = rtc_read_time((longlong *)0x0);
  value = *(uint *)(DAT_0801e5b4 + *(int *)(DAT_0801e5b8 + 0x10) * 0x180 + 0x110);
  iVar2 = state_check();
  state_init_template();
  puVar1 = DAT_0801e5bc;
  state_update_word_and_crc(DAT_0801e5bc,(uint)lVar3);
  state_update_word_and_crc(puVar1 + 0x41,(uint)lVar3);
  if (iVar2 == 1) {
    state_update_word_and_crc(puVar1 + 0x44,value);
  }
  return;
}


/* @0801e2ce state_check OK */

int __stdcall_softfp state_check(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = DAT_0801e5b8;
  iVar3 = DAT_0801e5b4;
  iVar4 = 1;
  uVar2 = crc32_words((void *)(DAT_0801e5b4 + *(int *)(DAT_0801e5b8 + 0x10) * 0x180),0x17c);
  iVar3 = iVar3 + *(int *)(iVar1 + 0x10) * 0x180;
  if ((*(uint *)(iVar3 + 0x17c) != uVar2) && (*(int *)(iVar3 + 0x178) != DAT_0801e5c0)) {
    iVar4 = 0;
  }
  return iVar4;
}


/* @0801e308 state_snapshot_with_diagnostics OK */

void __stdcall_softfp
state_snapshot_with_diagnostics(uint *snapshot,void *diagnostics,uint first_word)

{
  uint uVar1;
  
  mem_copy_aligned(snapshot,DAT_0801e5bc,0x180);
  *snapshot = first_word;
  uVar1 = crc32_words(snapshot,0x17c);
  snapshot[0x5f] = uVar1;
  mem_copy_aligned(diagnostics,DAT_0801e5c4,0x100);
  return;
}


/* @0801e33a state_update_word_and_crc WARN */

void __stdcall_softfp state_update_word_and_crc(uint *address,uint value)

{
  int iVar1;
  int iVar2;
  void *data;
  uint uVar3;
  int iVar4;
  
  irq_guard_enter();
  data = DAT_0801e5bc;
  if (value != *address) {
    uVar3 = crc32_words(DAT_0801e5bc,0x17c);
    if (uVar3 != *(uint *)((int)data + 0x17c)) {
      diagnostic_record(6,0x17e);
                    /* WARNING: Subroutine does not return */
      fatal_error_loop();
    }
    *address = value;
    uVar3 = crc32_words(data,0x17c);
    *(uint *)((int)data + 0x17c) = uVar3;
    iVar2 = DAT_0801e5b8;
    iVar1 = DAT_0801e5b4;
    if ((uint *)((int)data + 0xf0) < address) {
      uVar3 = crc32_words((void *)(DAT_0801e5b4 + *(int *)(DAT_0801e5b8 + 0x10) * 0x180),0x17c);
      iVar4 = *(int *)(iVar2 + 0x10) * 0x180;
      if (uVar3 != *(uint *)(iVar1 + 0x17c + iVar4)) {
        diagnostic_record(6,0x194);
                    /* WARNING: Subroutine does not return */
        fatal_error_loop();
      }
      eeprom_write_word_with_retry((uint *)((int)address + ((iVar1 + iVar4) - (int)data)),value);
      uVar3 = crc32_words((void *)(iVar1 + *(int *)(iVar2 + 0x10) * 0x180),0x17c);
      iVar1 = DAT_0801e6e0;
      eeprom_write_word_with_retry((uint *)(DAT_0801e6e0 + *(int *)(iVar2 + 0x10) * 0x180),uVar3);
      if (uVar3 != *(uint *)(iVar1 + *(int *)(iVar2 + 0x10) * 0x180)) {
        diagnostic_record(6,0x1a5);
                    /* WARNING: Subroutine does not return */
        fatal_error_loop();
      }
    }
  }
  irq_guard_leave();
  return;
}


/* @0801e404 state_checkpoint_changed_words WARN */

void __stdcall_softfp state_checkpoint_changed_words(void)

{
  int iVar1;
  uint *data;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint *address;
  
  irq_guard_enter();
  data = DAT_0801e5bc;
  state_update_word_and_crc(DAT_0801e5bc + 0x31,*DAT_0801e5bc);
  uVar2 = crc32_words(data,0x17c);
  uVar3 = crc32_words((void *)(DAT_0801e5b4 + *(int *)(DAT_0801e5b8 + 0x10) * 0x180),0x17c);
  iVar1 = DAT_0801e5b4;
  if (uVar2 == data[0x5f]) {
    iVar5 = *(int *)(DAT_0801e5b8 + 0x10) * 0x180;
    if (uVar3 == *(uint *)(DAT_0801e5b4 + 0x17c + iVar5)) {
      address = (uint *)(DAT_0801e5b4 + iVar5);
      for (uVar2 = 1; iVar5 = DAT_0801e5b8, address = address + 1, uVar2 < 0x32; uVar2 = uVar2 + 1)
      {
        uVar3 = read_word_at_index(data,uVar2);
        uVar4 = read_word_at_index((void *)(iVar1 + *(int *)(DAT_0801e5b8 + 0x10) * 0x180),uVar2);
        if (uVar3 != uVar4) {
          eeprom_write_word_with_retry(address,uVar3);
        }
      }
      uVar2 = crc32_words((void *)(iVar1 + *(int *)(DAT_0801e5b8 + 0x10) * 0x180),0x17c);
      iVar1 = DAT_0801e6e0;
      eeprom_write_word_with_retry((uint *)(DAT_0801e6e0 + *(int *)(iVar5 + 0x10) * 0x180),uVar2);
      if (uVar2 != *(uint *)(iVar1 + *(int *)(iVar5 + 0x10) * 0x180)) {
        diagnostic_record(6,0x1ec);
                    /* WARNING: Subroutine does not return */
        fatal_error_loop();
      }
      irq_guard_leave();
      return;
    }
  }
  diagnostic_record(6,0x1ce);
                    /* WARNING: Subroutine does not return */
  fatal_error_loop();
}


/* @0801e4ec stats_update_sample_counters OK */

void __stdcall_softfp stats_update_sample_counters(uint sample,uint timestamp)

{
  int iVar1;
  int iVar2;
  uint value;
  uint value_00;
  double dVar3;
  double value_01;
  
  value_00 = sample & 0xfff;
  iVar2 = sample_classify_range(sample);
  iVar1 = DAT_0801e5bc;
  state_update_word_and_crc((uint *)(DAT_0801e5bc + 0x28),timestamp);
  state_update_word_and_crc((uint *)(iVar1 + 4),*(int *)(iVar1 + 4) + 1);
  if (iVar2 != 0) {
    state_update_word_and_crc((uint *)(iVar1 + 8),*(int *)(iVar1 + 8) + 1);
  }
  if ((int)((sample >> 0xd) << 0x1f) < 0) {
    state_update_word_and_crc((uint *)(iVar1 + 0xc),*(int *)(iVar1 + 0xc) + 1);
    if (iVar2 != 0) {
      state_update_word_and_crc((uint *)(iVar1 + 0x10),*(int *)(iVar1 + 0x10) + 1);
    }
    if (value_00 < *(uint *)(iVar1 + 0x18)) {
      state_update_word_and_crc((uint *)(iVar1 + 0x18),value_00);
      state_update_word_and_crc((uint *)(iVar1 + 0x24),timestamp);
    }
    if (*(uint *)(iVar1 + 0x14) < value_00) {
      state_update_word_and_crc((uint *)(iVar1 + 0x14),value_00);
      state_update_word_and_crc((uint *)(iVar1 + 0x20),timestamp);
    }
    dVar3 = u32_to_f64_entry(value_00);
    value_01 = u32_to_f64_entry(*(uint *)(iVar1 + 0x1c));
    dVar3 = stats_add_value(value_01,dVar3);
    value = f64_trunc_u32_sat(dVar3);
    state_update_word_and_crc((uint *)(iVar1 + 0x1c),value);
    stats_add_mkt_sample(value_00);
  }
  return;
}


/* @0801e5c8 stats_update_zone_durations OK */

void __stdcall_softfp stats_update_zone_durations(uint sample,uint timestamp)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  double x;
  uint local_170 [2];
  double local_168;
  undefined4 local_160;
  undefined4 uStack_15c;
  int local_158;
  uint local_154;
  uint local_150 [79];
  
  mem_zero_aligned(local_170,0x158);
  if ((*DAT_0801e868 & 1) != 0) {
    local_170[0] = timestamp;
    x = u32_to_f64_entry(sample & 0xfff);
    local_168 = f64_div(x,(double)((ulonglong)DAT_0801e86c << 0x20));
    puVar1 = DAT_0801e870;
    local_160 = *DAT_0801e870;
    uStack_15c = DAT_0801e870[1];
    local_154 = *(uint *)(DWORD_0801e924 + 0x30);
    for (uVar2 = 0; uVar2 < 7; uVar2 = uVar2 + 1) {
      local_150[uVar2 * 0xb] = 0;
      local_150[uVar2 * 0xb + 1] = *(uint *)(DWORD_0801e924 + 0x34 + uVar2 * 4);
      iVar3 = DWORD_0801e924 + uVar2 * 4;
      local_150[uVar2 * 0xb + 2] = *(uint *)(iVar3 + 0x50);
      local_150[uVar2 * 0xb + 3] = *(uint *)(iVar3 + 0x6c);
      local_150[uVar2 * 0xb + 4] = *(uint *)(iVar3 + 0x88);
      if (*(int *)(iVar3 + 0x128) == 1) {
        local_150[uVar2 * 0xb + 5] = 1;
      }
      else {
        local_150[uVar2 * 0xb + 5] = 0;
      }
    }
    update_threshold_durations((uint *)DWORD_0801e928,local_170);
    *puVar1 = local_160;
    puVar1[1] = uStack_15c;
    if (local_158 == 1) {
      state_latch_first_fault_time();
    }
    state_update_word_and_crc(DAT_0801e954,local_154);
    for (uVar2 = 0; uVar2 < 7; uVar2 = uVar2 + 1) {
      iVar3 = DWORD_0801e924 + uVar2 * 4;
      state_update_word_and_crc((uint *)(iVar3 + 0x34),local_150[uVar2 * 0xb + 1]);
      state_update_word_and_crc((uint *)(iVar3 + 0x50),local_150[uVar2 * 0xb + 2]);
      state_update_word_and_crc((uint *)(iVar3 + 0x6c),local_150[uVar2 * 0xb + 3]);
      state_update_word_and_crc((uint *)(iVar3 + 0x88),local_150[uVar2 * 0xb + 4]);
      if ((local_150[uVar2 * 0xb + 5] == 1) && (*(uint *)(iVar3 + 0xa4) == 0)) {
        state_update_word_and_crc((uint *)(iVar3 + 0x128),1);
        state_update_word_and_crc((uint *)(iVar3 + 0xa4),local_150[uVar2 * 0xb]);
      }
    }
  }
  return;
}


/* @0801e6e4 stats_check_mkt_alarm OK */

void __stdcall_softfp stats_check_mkt_alarm(void)

{
  dword dVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  double dVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  
  iVar4 = DAT_0801e958;
  dVar1 = DWORD_0801e924;
  if ((int)((uint)*(byte *)(DAT_0801e958 + 0x1b8) << 0x1d) < 0) {
    fVar2 = stats_mkt_temperature(0,*(uint *)(DWORD_0801e924 + 0xc));
    dVar5 = f32_to_f64(fVar2);
    dVar5 = f64_mul(dVar5,(double)((ulonglong)DAT_0801e86c << 0x20));
    dVar5 = round_decimal_places(dVar5,0);
    fVar2 = f64_to_f32(dVar5);
    uVar6 = f32_trunc_i64_sat(fVar2);
    uVar6 = mul64_low(uVar6,100);
    uVar7 = mul64_low((ulonglong)*(uint *)(iVar4 + 0x250),100);
    iVar3 = i64_ge(uVar7,uVar6);
    if (iVar3 == 0) {
      state_update_word_and_crc((uint *)(dVar1 + 0x148),1);
      state_latch_first_fault_time();
      return;
    }
    uVar7 = mul64_low((ulonglong)*(uint *)(iVar4 + 0x254),100);
    iVar4 = i64_le(uVar7,uVar6);
    if (iVar4 == 0) {
      state_update_word_and_crc((uint *)(dVar1 + 0x14c),1);
      state_latch_first_fault_time();
    }
  }
  return;
}


/* @0801e780 stats_check_elapsed_limit OK */

void __stdcall_softfp stats_check_elapsed_limit(void)

{
  dword dVar1;
  uint *puVar2;
  uint y;
  int iVar3;
  
  puVar2 = DAT_0801e958;
  dVar1 = DWORD_0801e924;
  y = mul32_low(*DAT_0801e958,*(uint *)(DWORD_0801e924 + 0xc));
  iVar3 = u32_ge(puVar2[0x93],y);
  if (((int)((uint)(byte)puVar2[0x6e] << 0x1e) < 0) && (iVar3 == 0)) {
    state_update_word_and_crc((uint *)(dVar1 + 0x144),1);
    state_latch_first_fault_time();
  }
  return;
}


/* @0801e7ba stats_mkt_temperature OK */

float __stdcall_softfp stats_mkt_temperature(int convert_unit,uint count)

{
  float kelvin;
  double dVar1;
  
  dVar1 = u32_to_f64_entry(*(uint *)(DAT_0801e958 + 0x24));
  dVar1 = mkt_finish(count,*DAT_0801eaf8,dVar1);
  kelvin = f64_to_f32(dVar1);
  if (convert_unit == 1) {
    kelvin = kelvin_to_selected_unit(kelvin);
  }
  return kelvin;
}


/* @0801e7e4 sample_classify_range OK */

int __stdcall_softfp sample_classify_range(uint sample)

{
  uint uVar1;
  ushort local_c;
  
  uVar1 = *(uint *)(DAT_0801e958 + 0x28);
  local_c = (ushort)sample;
  if ((local_c >> 0xe & 1) == 0) {
    if (uVar1 < DAT_0801ea80) {
      uVar1 = DAT_0801ea80;
    }
    if (uVar1 <= (sample & 0xfff)) {
      uVar1 = *(uint *)(DAT_0801e958 + 0x2c);
      if (DAT_0801eafc < *(uint *)(DAT_0801e958 + 0x2c)) {
        uVar1 = DAT_0801eafc;
      }
      if ((sample & 0xfff) <= uVar1) {
        return 0;
      }
      return 2;
    }
  }
  else {
    if (uVar1 < DAT_0801ea80) {
      uVar1 = DAT_0801ea80;
    }
    if (uVar1 < (sample & 0xfff)) {
      uVar1 = *(uint *)(DAT_0801e958 + 0x2c);
      if (DAT_0801eafc < *(uint *)(DAT_0801e958 + 0x2c)) {
        uVar1 = DAT_0801eafc;
      }
      if ((sample & 0xfff) < uVar1) {
        return 0;
      }
      return 2;
    }
  }
  return 1;
}


/* @0801e848 sample10_to_display_unit OK */

float __stdcall_softfp sample10_to_display_unit(uint code)

{
  float fVar1;
  
  fVar1 = u32_to_f32(code);
  fVar1 = f32_div(fVar1,DAT_0801eb7c);
  fVar1 = kelvin_to_selected_unit(fVar1);
  return fVar1;
}


/* @0801e85a sample10_float_to_selected_unit OK */

float __stdcall_softfp sample10_float_to_selected_unit(float tenths)

{
  float fVar1;
  
  fVar1 = f32_div(tenths,DAT_0801eb7c);
  fVar1 = kelvin_to_selected_unit(fVar1);
  return fVar1;
}


/* @0801e874 state_init_template WARN */

void __stdcall_softfp state_init_template(void)

{
  dword dVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  uint value;
  uint *address;
  uint uVar6;
  
  uVar4 = DAT_0801eb88;
  iVar3 = DAT_0801eb84;
  puVar2 = DAT_0801eb80;
  address = (uint *)(DAT_0801eb84 + DAT_0801eb80[4] * 0x180);
  *DAT_0801eb80 = 0;
  puVar2[1] = uVar4;
  puVar2[2] = 0;
  puVar2[3] = 0;
  stats_init_zone_limits();
  mem_copy_aligned((void *)DWORD_0801e924,DAT_0801eb8c,0x180);
  for (uVar6 = 0; dVar1 = DWORD_0801e924, uVar6 < 0x5f; uVar6 = uVar6 + 1) {
    uVar5 = read_word_at_index((void *)(iVar3 + puVar2[4] * 0x180),uVar6);
    value = *(uint *)((int)DAT_0801eb8c + uVar6 * 4);
    if (value != uVar5) {
      eeprom_write_word_with_retry(address,value);
    }
    address = address + 1;
  }
  uVar6 = crc32_words((void *)DWORD_0801e924,0x17c);
  uVar5 = crc32_words((void *)(iVar3 + puVar2[4] * 0x180),0x17c);
  if (uVar6 == uVar5) {
    *(uint *)(dVar1 + 0x17c) = uVar6;
    eeprom_write_word_with_retry((uint *)(iVar3 + puVar2[4] * 0x180 + 0x17c),uVar6);
    return;
  }
  diagnostic_record(6,DAT_0801ec30);
                    /* WARNING: Subroutine does not return */
  fatal_error_loop();
}


/* @0801e92c state_latch_first_fault_time OK */

void __stdcall_softfp state_latch_first_fault_time(void)

{
  uint *address;
  
  address = DAT_0801ec64 + 0x48;
  if (*address == 0) {
    state_update_word_and_crc(DAT_0801ec64 + 0x49,*DAT_0801ec64);
  }
  state_update_word_and_crc(address,1);
  return;
}


/* @0801e95c state_restore_from_eeprom OK */

void __stdcall_softfp state_restore_from_eeprom(void)

{
  double *pdVar1;
  undefined4 uVar2;
  uint *base;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  longlong lVar6;
  double dVar7;
  ushort local_28 [2];
  uint local_24;
  int local_20;
  uint *local_1c;
  
  mem_fill_bytes(local_28,2,0);
  base = DAT_0801eb90;
  local_24 = 0;
  mem_fill_aligned(DAT_0801eb90,0x180,0);
  pdVar1 = DAT_0801eb80;
  iVar3 = DAT_0801eb84 + *(int *)(DAT_0801eb80 + 2) * 0x180;
  if (*(int *)(iVar3 + 0xc4) == 0) {
    base[6] = 0xffffffff;
    iVar3 = profile_check_crc();
    base[0x30] = -(uint)(iVar3 == 0) >> 0x1f;
    puVar4 = (uint *)(DAT_0801eb84 + *(int *)(pdVar1 + 2) * 0x180 + 0xf0);
    uVar5 = 0x3c;
  }
  else {
    puVar4 = (uint *)(iVar3 + 4);
    uVar5 = 1;
  }
  for (; local_20 = DAT_0801ec68, puVar4 < (uint *)(DAT_0801ec68 + *(int *)(pdVar1 + 2) * 0x180);
      puVar4 = puVar4 + 1) {
    write_word_at_index(base,uVar5,*puVar4);
    uVar5 = uVar5 + 1;
  }
  local_1c = base;
  uVar5 = crc32_words(base,0x17c);
  base[0x5f] = uVar5;
  uVar5 = crc32_words((void *)(DAT_0801eb84 + *(int *)(pdVar1 + 2) * 0x180),0x17c);
  eeprom_write_word_with_retry((uint *)(local_20 + *(int *)(pdVar1 + 2) * 0x180),uVar5);
  iVar3 = log_read_last_entry(local_28,&local_24);
  uVar2 = DAT_0801eb88;
  if (iVar3 == 1) {
    lVar6 = rtc_read_time((longlong *)0x0);
    if ((lVar6 < 0x100000000) && ((lVar6 < 0 || ((uint)lVar6 < local_24)))) {
      rtc_set_from_epoch(local_24);
    }
    dVar7 = thousandths_to_f64((ulonglong)(local_28[0] & 0xfff));
    *pdVar1 = dVar7;
    dVar7 = f32_to_f64((float)base[0xb]);
    pdVar1[1] = dVar7;
  }
  else {
    *(undefined4 *)pdVar1 = 0;
    *(undefined4 *)((int)pdVar1 + 4) = uVar2;
    *(undefined4 *)(pdVar1 + 1) = 0;
    *(undefined4 *)((int)pdVar1 + 0xc) = 0;
  }
  stats_init_zone_limits();
  lVar6 = rtc_read_time((longlong *)0x0);
  state_update_word_and_crc(local_1c,(uint)lVar6);
  return;
}


/* @0801ea84 stats_replay_log_since_checkpoint OK */

void __stdcall_softfp stats_replay_log_since_checkpoint(void)

{
  int iVar1;
  int iVar2;
  uint in_r2;
  uint local_10;
  uint local_c;
  
  local_10 = in_r2;
  mem_fill_bytes(&local_10,2,0);
  local_c = 0;
  iVar1 = log_iterate_sample(1,(ushort *)&local_10,&local_c);
  do {
    if (iVar1 != 1) break;
    if ((*(uint *)(DAT_0801eb84 + *(int *)(DAT_0801ec6c + 0x10) * 0x180 + 0xc4) < local_c) &&
       (stats_update_sample_counters(local_10,local_c), (int)((local_10 >> 0xd) << 0x1f) < 0)) {
      stats_update_zone_durations(local_10,local_c);
      stats_check_elapsed_limit();
    }
    iVar1 = log_iterate_sample(0,(ushort *)&local_10,&local_c);
    iVar2 = usb_check_disconnect_latch();
  } while (iVar2 != 1);
  stats_check_mkt_alarm();
  return;
}


/* @0801eaf2 state_read_word_11c OK */

uint __stdcall_softfp state_read_word_11c(void)

{
  return *DAT_0801ec70;
}


/* @0801eb00 stats_init_zone_limits OK */

void __stdcall_softfp stats_init_zone_limits(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  ulonglong uVar4;
  
  puVar1 = DAT_0801ec78;
  *DAT_0801ec78 = *DAT_0801ec74;
  puVar1[1] = (uint)(*DAT_0801ec7c == 1);
  puVar1[2] = 1;
  for (uVar3 = 0; puVar2 = DAT_0801ec78, puVar1 = DAT_0801ec74, uVar3 < 7; uVar3 = uVar3 + 1) {
    uVar4 = mul64_low((ulonglong)(uint)DAT_0801ec74[uVar3 * 5 + 0x70],100);
    *(ulonglong *)(puVar2 + uVar3 * 6 + 4) = uVar4;
    puVar2[uVar3 * 6 + 6] = puVar1[uVar3 * 5 + 0x71];
    puVar2[uVar3 * 6 + 7] = puVar1[uVar3 * 5 + 0x72];
    puVar2[uVar3 * 6 + 8] = (uint)(puVar1[uVar3 * 5 + 0x73] == 1);
    puVar2[uVar3 * 6 + 9] = (uint)(puVar1[uVar3 * 5 + 0x74] == 1);
  }
  return;
}


/* @0801eb94 stats_add_mkt_sample OK */

void __stdcall_softfp stats_add_mkt_sample(uint tenths)

{
  int iVar1;
  double energy;
  double dVar2;
  double dVar3;
  
  iVar1 = DAT_0801ec6c;
  energy = u32_to_f64_entry(*(uint *)(DAT_0801ec74 + 0x24));
  dVar3 = *(double *)(iVar1 + 8);
  dVar2 = u32_to_f64_entry(tenths);
  dVar2 = f64_div(dVar2,(double)((ulonglong)DAT_0801ec80 << 0x20));
  dVar3 = mkt_accumulate(dVar2,dVar3,energy);
  *(double *)(iVar1 + 8) = dVar3;
  stats_store_mkt_sum();
  return;
}


/* @0801ebd2 stats_store_mkt_sum WARN */

void __stdcall_softfp stats_store_mkt_sum(void)

{
  void *data;
  float y;
  uint uVar1;
  float y_00;
  char in_CY;
  
  y = f64_to_f32(*DAT_0801ec84);
  irq_guard_enter();
  data = DAT_0801ec64;
  f32_compare_flags(*(float *)((int)DAT_0801ec64 + 0x2c),y);
  if ((in_CY == '\0') || (f32_compare_flags(y,y_00), in_CY == '\0')) {
    uVar1 = crc32_words(data,0x17c);
    if (uVar1 != *(uint *)((int)data + 0x17c)) {
      diagnostic_record(6,DAT_0801ec88);
                    /* WARNING: Subroutine does not return */
      fatal_error_loop();
    }
    *(float *)((int)data + 0x2c) = y;
    uVar1 = crc32_words(data,0x17c);
    *(uint *)((int)data + 0x17c) = uVar1;
  }
  irq_guard_leave();
  return;
}


/* @0801ec34 kelvin_to_selected_unit OK */

float __stdcall_softfp kelvin_to_selected_unit(float kelvin)

{
  float fVar1;
  double dVar2;
  
  dVar2 = f32_to_f64(kelvin);
  if (*(int *)(DAT_0801ec74 + 0x10) == 0) {
    dVar2 = kelvin_to_celsius(4,dVar2);
    fVar1 = f64_to_f32(dVar2);
    return fVar1;
  }
  dVar2 = kelvin_to_fahrenheit(4,dVar2);
  fVar1 = f64_to_f32(dVar2);
  return fVar1;
}


/* @0801ec8c round_to_thousandths OK */

longlong __stdcall_softfp round_to_thousandths(double value)

{
  double dVar1;
  longlong lVar2;
  
  dVar1 = f64_mul((double)((ulonglong)DAT_0801ecc0 << 0x20),value);
  dVar1 = round_decimal_places(dVar1,0);
  lVar2 = f64_trunc_i64_sat(dVar1);
  return lVar2;
}


/* @0801ecae thousandths_to_f64 OK */

double __stdcall_softfp thousandths_to_f64(longlong value)

{
  double dVar1;
  
  dVar1 = i64_to_f64(value);
  dVar1 = f64_div(dVar1,(double)((ulonglong)DAT_0801ecc0 << 0x20));
  return dVar1;
}


/* @0801ecc4 accumulate_threshold_durations OK */

void __stdcall_softfp accumulate_threshold_durations(uint *config,uint *state)

{
  uint extraout_r2;
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  longlong lVar6;
  undefined8 local_28;
  uint local_20;
  int iStack_1c;
  
  local_28 = round_to_thousandths(*(double *)(state + 2));
  lVar6 = round_to_thousandths(*(double *)(state + 4));
  bVar5 = (uint *)0xfffffff7 < state;
  bVar4 = (double *)(state + 2) == (double *)0x0;
  f64_reverse_compare_flags(*(double *)(state + 2),(double)CONCAT44(DAT_0801ed14,DAT_0801ed10));
  bVar5 = !bVar5;
  if (bVar5 || bVar4) {
    local_28 = CONCAT44(extraout_r2 >> 1,extraout_r2);
  }
  uVar2 = 0;
  while( true ) {
    local_20 = (uint)lVar6;
    iStack_1c = (int)((ulonglong)lVar6 >> 0x20);
    if (3 < uVar2) break;
    if (config[uVar2 * 6 + 9] == 1) {
      uVar1 = (config + uVar2 * 6 + 4)[1];
      if (((int)uVar1 <= (int)local_28._4_4_) &&
         (((int)uVar1 < (int)local_28._4_4_ || (config[uVar2 * 6 + 4] < (uint)local_28)))) {
        state[uVar2 * 0xb + 0xb] = state[uVar2 * 0xb + 0xb] + *config;
        if (uVar2 != 0) {
          if (((int)local_28._4_4_ <= (int)config[5]) &&
             (((int)local_28._4_4_ < (int)config[5] || ((uint)local_28 <= config[4])))) {
            state[10] = 0;
          }
        }
        if (1 < uVar2) {
          if (((int)local_28._4_4_ <= (int)config[0xb]) &&
             (((int)local_28._4_4_ < (int)config[0xb] || ((uint)local_28 <= config[10])))) {
            state[0x15] = 0;
          }
        }
        if (2 < uVar2) {
          if (((int)local_28._4_4_ <= (int)config[0x11]) &&
             (((int)local_28._4_4_ < (int)config[0x11] || ((uint)local_28 <= config[0x10])))) {
            state[0x20] = 0;
          }
        }
        if ((uVar2 == 3) && (config[1] == 1)) {
          if ((iStack_1c <= (int)config[0x1d]) &&
             ((iStack_1c < (int)config[0x1d] || (local_20 < config[0x1c])))) {
            if (((int)config[0x17] <= (int)local_28._4_4_) &&
               (((int)config[0x17] < (int)local_28._4_4_ || (config[0x16] < (uint)local_28)))) {
              state[0x2b] = 0;
            }
          }
        }
        if (!bVar5 && !bVar4) {
          state[0x36] = 0;
          state[0x41] = 0;
          state[0x4c] = 0;
        }
        if (state[uVar2 * 0xb + 10] == 0) {
          state[uVar2 * 0xb + 0xc] = state[uVar2 * 0xb + 0xc] + 1;
        }
        uVar1 = state[uVar2 * 0xb + 10] + *config;
        state[uVar2 * 0xb + 10] = uVar1;
        if (state[uVar2 * 0xb + 9] < uVar1) {
          state[uVar2 * 0xb + 9] = uVar1;
        }
      }
      if (bVar5 || bVar4) {
        state[uVar2 * 0xb + 0xf] = state[uVar2 * 0xb + 0xf] + *config;
        state[uVar2 * 0xb + 0xe] = state[uVar2 * 0xb + 0xe] + *config;
      }
      else {
        state[uVar2 * 0xb + 0xe] = 0;
      }
    }
    uVar2 = uVar2 + 1;
  }
  if (((int)config[0x1d] <= (int)local_28._4_4_) &&
     (((int)config[0x1d] < (int)local_28._4_4_ || (config[0x1c] <= (uint)local_28)))) {
    if (((int)local_28._4_4_ <= (int)config[0x17]) &&
       (((int)local_28._4_4_ < (int)config[0x17] || ((uint)local_28 <= config[0x16])))) {
      state[7] = state[7] + *config;
      state[10] = 0;
      state[0x15] = 0;
      state[0x20] = 0;
      state[0x2b] = 0;
      state[0x36] = 0;
      state[0x41] = 0;
      state[0x4c] = 0;
    }
  }
  if (bVar5 || bVar4) {
    local_28._0_4_ = 1;
    local_28._4_4_ = -0x80000000;
  }
  for (uVar2 = 4; uVar2 < 7; uVar2 = uVar2 + 1) {
    if (config[uVar2 * 6 + 9] == 1) {
      uVar1 = (config + uVar2 * 6 + 4)[1];
      if (((int)local_28._4_4_ <= (int)uVar1) &&
         (((int)local_28._4_4_ < (int)uVar1 || ((uint)local_28 < config[uVar2 * 6 + 4])))) {
        state[uVar2 * 0xb + 0xb] = state[uVar2 * 0xb + 0xb] + *config;
        if (!bVar5 && !bVar4) {
          state[10] = 0;
          state[0x15] = 0;
          state[0x20] = 0;
          state[0x2b] = 0;
        }
        if ((uVar2 == 4) && (config[1] == 1)) {
          if (((int)config[0x17] <= iStack_1c) &&
             (((int)config[0x17] < iStack_1c || (config[0x16] < local_20)))) {
            if (((int)local_28._4_4_ <= (int)config[0x1d]) &&
               (((int)local_28._4_4_ < (int)config[0x1d] || ((uint)local_28 < config[0x1c])))) {
              state[0x36] = 0;
            }
          }
        }
        if (uVar2 < 5) {
          if (((int)config[0x23] <= (int)local_28._4_4_) &&
             (((int)config[0x23] < (int)local_28._4_4_ || (config[0x22] <= (uint)local_28)))) {
            state[0x41] = 0;
          }
        }
        if (uVar2 < 6) {
          if (((int)config[0x29] <= (int)local_28._4_4_) &&
             (((int)config[0x29] < (int)local_28._4_4_ || (config[0x28] <= (uint)local_28)))) {
            state[0x4c] = 0;
          }
        }
        if (state[uVar2 * 0xb + 10] == 0) {
          state[uVar2 * 0xb + 0xc] = state[uVar2 * 0xb + 0xc] + 1;
        }
        uVar1 = state[uVar2 * 0xb + 10] + *config;
        state[uVar2 * 0xb + 10] = uVar1;
        if (state[uVar2 * 0xb + 9] < uVar1) {
          state[uVar2 * 0xb + 9] = uVar1;
        }
      }
      if (bVar5 || bVar4) {
        state[uVar2 * 0xb + 0xf] = state[uVar2 * 0xb + 0xf] + *config;
        state[uVar2 * 0xb + 0xe] = state[uVar2 * 0xb + 0xe] + *config;
      }
      else {
        state[uVar2 * 0xb + 0xe] = 0;
      }
    }
  }
  if (config[1] == 1) {
    sync_three_counter_maxima(state);
  }
  bVar5 = true;
  uVar2 = 0;
  do {
    if (6 < uVar2) {
      if (bVar5) {
        state[6] = 0;
      }
      state[4] = state[2];
      state[5] = state[3];
      return;
    }
    if (config[uVar2 * 6 + 9] == 1) {
      uVar1 = 0;
      if (config[uVar2 * 6 + 8] == 1) {
        local_28 = (ulonglong)state[uVar2 * 0xb + 0xb];
        if ((config[uVar2 * 6 + 6] < state[uVar2 * 0xb + 0xf]) &&
           (state[uVar2 * 0xb + 0xb] <= state[uVar2 * 0xb + 0xf])) {
          uVar1 = 1;
        }
      }
      else {
        local_28 = (ulonglong)state[uVar2 * 0xb + 10];
        if (config[uVar2 * 6 + 6] < state[uVar2 * 0xb + 0xe]) {
          uVar1 = 1;
        }
      }
      bVar4 = false;
      if (config[uVar2 * 6 + 6] < (uint)local_28) {
        local_28 = 0x100000000;
      }
      if (config[uVar2 * 6 + 7] < state[uVar2 * 0xb + 0xc]) {
        state[uVar2 * 0xb + 0x11] = 1;
      }
      uVar3 = state[uVar2 * 0xb + 0xd];
      if ((uVar3 == 0) && (uVar1 == 1)) {
        state[uVar2 * 0xb + 0xd] = 0;
      }
      else {
        state[uVar2 * 0xb + 0xd] = local_28._4_4_;
      }
      if ((uVar3 == 0) && (state[uVar2 * 0xb + 0xd] == 0)) {
        state[uVar2 * 0xb + 0x10] = uVar1;
      }
      else {
        state[uVar2 * 0xb + 0x10] = 0;
      }
      if (config[2] == 0) {
        if ((state[uVar2 * 0xb + 0xd] == 1) || (state[uVar2 * 0xb + 0x11] == 1)) goto LAB_0801efb6;
        uVar1 = state[uVar2 * 0xb + 0x10];
joined_r0x0801efb4:
        if (uVar1 == 1) goto LAB_0801efb6;
      }
      else {
        if (state[uVar2 * 0xb + 0xd] != 1) {
          uVar1 = state[uVar2 * 0xb + 0x11];
          goto joined_r0x0801efb4;
        }
LAB_0801efb6:
        bVar4 = true;
        bVar5 = false;
      }
      if (bVar4) {
        if (state[uVar2 * 0xb + 8] == 0) {
          state[uVar2 * 0xb + 8] = *state;
        }
        state[uVar2 * 0xb + 0xd] = 1;
        state[6] = 1;
        state[uVar2 * 0xb + 0x12] = state[uVar2 * 0xb + 10];
        bVar5 = false;
      }
      else {
        state[uVar2 * 0xb + 0xd] = 0;
      }
    }
    uVar2 = uVar2 + 1;
  } while( true );
}


/* @0801f09a sync_three_counter_maxima OK */

void __stdcall_softfp sync_three_counter_maxima(uint *state)

{
  uint uVar1;
  
  uVar1 = state[0x2b];
  if (state[0x36] < uVar1) {
    state[0x36] = uVar1;
  }
  else {
    state[0x2b] = state[0x36];
  }
  if (state[0x37] < state[0x2c]) {
    state[0x37] = state[0x2c];
  }
  else {
    state[0x2c] = state[0x37];
  }
  if (state[0x38] < state[0x2d]) {
    state[0x38] = state[0x2d];
    return;
  }
  state[0x2d] = state[0x38];
  return;
}


/* @0801f0c8 update_threshold_durations OK */

void __stdcall_softfp update_threshold_durations(uint *config,uint *state)

{
  accumulate_threshold_durations(config,state);
  return;
}


/* @0801f0d0 i64_ge WARN */

/* WARNING: Removing unreachable block (ram,0x0801f0d6) */

int __stdcall_softfp i64_ge(longlong x,longlong y)

{
  if (x < y) {
    return 0;
  }
  return 1;
}


/* @0801f0e2 i64_le WARN */

/* WARNING: Removing unreachable block (ram,0x0801f0e8) */

int __stdcall_softfp i64_le(longlong x,longlong y)

{
  if (y < x) {
    return 0;
  }
  return 1;
}


/* @0801f0f4 mul32_low OK */

uint __stdcall_softfp mul32_low(uint x,uint y)

{
  return x * y;
}


/* @0801f0fa u32_ge OK */

int __stdcall_softfp u32_ge(uint x,uint y)

{
  return (int)(char)((byte)~(byte)(-(uint)(x < y) >> 0x18) >> 7);
}


/* @0801f106 app_PendSV_trap WARN */

void __stdcall_softfp app_PendSV_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0801f108 i64_to_f64 OK */

double __stdcall_softfp i64_to_f64(longlong x)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  bool bVar7;
  double dVar8;
  
  iVar5 = (int)((ulonglong)x >> 0x20);
  uVar3 = (uint)x;
  if (x < 0) {
    dVar8 = u64_to_f64_after_test(CONCAT44(-(uint)(uVar3 != 0) - iVar5,-uVar3));
    return (double)((ulonglong)dVar8 | 0x8000000000000000);
  }
  if (iVar5 != 0) {
    iVar5 = 0x440;
    if (-1 < x) {
      do {
        uVar3 = (uint)x;
        iVar5 = iVar5 + -1;
        iVar4 = (int)((ulonglong)x >> 0x20) * 2 + (uint)CARRY4(uVar3,uVar3);
        x = CONCAT44(iVar4,uVar3 * 2);
      } while (-1 < iVar4);
    }
    iVar4 = (int)x;
    uVar3 = (uint)((ulonglong)x >> 0xb);
    bVar2 = (x & 0x800U) != 0;
    uVar6 = iVar4 * 0x200000;
    bVar1 = CARRY4(iVar4 * 0x400000,(uint)bVar2);
    bVar7 = CARRY4(uVar6,uVar6) || bVar1;
    if (CARRY4(uVar6,uVar6) || bVar1) {
      bVar7 = iVar4 * 0x400000 + (uint)bVar2 != 0;
    }
    return (double)CONCAT44((int)(((ulonglong)x >> 0xb) >> 0x20) + (iVar5 + -3) * 0x100000 +
                            (uint)CARRY4(uVar3,(uint)bVar7),uVar3 + bVar7);
  }
  dVar8 = u32_to_f64(uVar3);
  return dVar8;
}


/* @0801f122 u64_to_f64 OK */

double __stdcall_softfp u64_to_f64(ulonglong x)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  bool bVar7;
  double dVar8;
  
  if ((int)(x >> 0x20) != 0) {
    iVar5 = 0x440;
    if (-1 < (longlong)x) {
      do {
        uVar3 = (uint)x;
        iVar5 = iVar5 + -1;
        iVar4 = (int)(x >> 0x20) * 2 + (uint)CARRY4(uVar3,uVar3);
        x = CONCAT44(iVar4,uVar3 * 2);
      } while (-1 < iVar4);
    }
    iVar4 = (int)x;
    uVar3 = (uint)(x >> 0xb);
    bVar2 = (x & 0x800) != 0;
    uVar6 = iVar4 * 0x200000;
    bVar1 = CARRY4(iVar4 * 0x400000,(uint)bVar2);
    bVar7 = CARRY4(uVar6,uVar6) || bVar1;
    if (CARRY4(uVar6,uVar6) || bVar1) {
      bVar7 = iVar4 * 0x400000 + (uint)bVar2 != 0;
    }
    return (double)CONCAT44((int)((x >> 0xb) >> 0x20) + (iVar5 + -3) * 0x100000 +
                            (uint)CARRY4(uVar3,(uint)bVar7),uVar3 + bVar7);
  }
  dVar8 = u32_to_f64((uint)x);
  return dVar8;
}


/* @0801f124 u64_to_f64_after_test OK */

double __stdcall_softfp u64_to_f64_after_test(ulonglong x)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  char in_ZR;
  bool bVar7;
  double dVar8;
  
  if (in_ZR == '\0') {
    iVar5 = 0x440;
    if (-1 < (longlong)x) {
      do {
        uVar3 = (uint)x;
        iVar5 = iVar5 + -1;
        iVar4 = (int)(x >> 0x20) * 2 + (uint)CARRY4(uVar3,uVar3);
        x = CONCAT44(iVar4,uVar3 * 2);
      } while (-1 < iVar4);
    }
    iVar4 = (int)x;
    uVar3 = (uint)(x >> 0xb);
    bVar2 = (x & 0x800) != 0;
    uVar6 = iVar4 * 0x200000;
    bVar1 = CARRY4(iVar4 * 0x400000,(uint)bVar2);
    bVar7 = CARRY4(uVar6,uVar6) || bVar1;
    if (CARRY4(uVar6,uVar6) || bVar1) {
      bVar7 = iVar4 * 0x400000 + (uint)bVar2 != 0;
    }
    return (double)CONCAT44((int)((x >> 0xb) >> 0x20) + (iVar5 + -3) * 0x100000 +
                            (uint)CARRY4(uVar3,(uint)bVar7),uVar3 + bVar7);
  }
  dVar8 = u32_to_f64((uint)x);
  return dVar8;
}


/* @0801f15c u32_to_f64_entry OK */

double __stdcall_softfp u32_to_f64_entry(uint x)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0x41d;
  iVar1 = 0;
  iVar2 = 0;
  if (x != 0) {
    for (; -1 < (int)x; x = x * 2) {
      iVar3 = iVar3 + -1;
    }
    iVar1 = x << 0x15;
    iVar2 = (x >> 0xb) + iVar3 * 0x100000;
  }
  return (double)CONCAT44(iVar2,iVar1);
}


/* @0801f15e u32_to_f64 OK */

double __stdcall_softfp u32_to_f64(uint x)

{
  int iVar1;
  int in_r1;
  int iVar2;
  
  iVar2 = 0x41d;
  iVar1 = 0;
  if (x != 0) {
    for (; -1 < (int)x; x = x * 2) {
      iVar2 = iVar2 + -1;
    }
    iVar1 = x << 0x15;
    in_r1 = (x >> 0xb) + iVar2 * 0x100000;
  }
  return (double)CONCAT44(in_r1,iVar1);
}


/* @0801f17c i32_to_f64 OK */

double __stdcall_softfp i32_to_f64(int x)

{
  int iVar1;
  int iVar2;
  int iVar3;
  double dVar4;
  
  if (x < 0) {
    dVar4 = u32_to_f64(-x);
    return (double)((ulonglong)dVar4 | 0x8000000000000000);
  }
  iVar3 = 0x41d;
  iVar1 = 0;
  iVar2 = 0;
  if (x != 0) {
    for (; -1 < x; x = x * 2) {
      iVar3 = iVar3 + -1;
    }
    iVar1 = x << 0x15;
    iVar2 = ((uint)x >> 0xb) + iVar3 * 0x100000;
  }
  return (double)CONCAT44(iVar2,iVar1);
}


/* @0801f190 mkt_accumulate OK */

double __stdcall_softfp mkt_accumulate(double temperature,double sum,double energy)

{
  double dVar1;
  
  dVar1 = mkt_accumulate_offset(temperature,sum,energy,(double)CONCAT44(DAT_0801f308,DAT_0801f304));
  return dVar1;
}


/* @0801f1ac mkt_finish_offset OK */

double __stdcall_softfp mkt_finish_offset(uint count,double sum,double energy,double offset)

{
  double dVar1;
  double dVar2;
  
  dVar1 = f64_div(energy,*DAT_0801f30c);
  dVar2 = u32_to_f64_entry(count);
  dVar2 = f64_div(sum,dVar2);
  dVar2 = f64_ln(dVar2);
  dVar1 = f64_div(dVar1,dVar2);
  dVar1 = f64_sub(-dVar1,offset);
  return dVar1;
}


/* @0801f1f6 mkt_finish OK */

double __stdcall_softfp mkt_finish(uint count,double sum,double energy)

{
  double dVar1;
  
  dVar1 = mkt_finish_offset(count,sum,energy,(double)CONCAT44(DAT_0801f308,DAT_0801f304));
  return dVar1;
}


/* @0801f214 round_decimal_places OK */

double __stdcall_softfp round_decimal_places(double value,int places)

{
  double y;
  double x;
  double y_00;
  double *pdVar1;
  int iVar2;
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  bool bVar3;
  bool bVar4;
  double dVar5;
  longlong x_00;
  
  pdVar1 = (double *)(DAT_0801f2fc + places * 8);
  y_00 = *pdVar1;
  x = *pdVar1;
  dVar5 = *pdVar1;
  if (9 < places) {
    places = 9;
  }
  iVar2 = DAT_0801f2fc + places * 8;
  pdVar1 = (double *)(iVar2 + 0x50);
  iVar2 = *(int *)(iVar2 + 0x54);
  y = *pdVar1;
  bVar3 = false;
  bVar4 = (int)((ulonglong)value >> 0x20) == 0;
  f64_reverse_compare_flags(-*pdVar1,value);
  if (bVar3 && !bVar4) {
    bVar4 = iVar2 == 0;
    f64_reverse_compare_flags(value,y);
    if (bVar3 && !bVar4) {
      dVar5 = 0.0;
    }
    else {
      dVar5 = f64_mul(x,value);
      dVar5 = f64_add(dVar5,(double)((ulonglong)DAT_0801f310 << 0x20));
    }
  }
  else {
    dVar5 = f64_mul(dVar5,(double)CONCAT44(extraout_r3,extraout_r2));
    dVar5 = f64_add(dVar5,(double)((ulonglong)DAT_0801f300 << 0x20));
  }
  x_00 = f64_trunc_i64_sat(dVar5);
  dVar5 = i64_to_f64(x_00);
  dVar5 = f64_div(dVar5,y_00);
  return dVar5;
}


/* @0801f296 stats_add_value OK */

double __stdcall_softfp stats_add_value(double value,double sum)

{
  double dVar1;
  
  dVar1 = f64_add(sum,value);
  return dVar1;
}


/* @0801f2aa stats_mean OK */

double __stdcall_softfp stats_mean(uint count,double sum)

{
  double dVar1;
  
  dVar1 = u32_to_f64_entry(count);
  dVar1 = f64_div(sum,dVar1);
  return dVar1;
}


/* @0801f2c2 mkt_accumulate_offset OK */

double __stdcall_softfp
mkt_accumulate_offset(double temperature,double sum,double energy,double offset)

{
  double dVar1;
  
  dVar1 = f64_add(temperature,offset);
  dVar1 = f64_mul(dVar1,*DAT_0801f30c);
  dVar1 = f64_div(energy,dVar1);
  dVar1 = f64_exp(-dVar1);
  dVar1 = f64_add(dVar1,sum);
  return dVar1;
}


/* @0801f314 f64_to_f32 OK */

float __stdcall_softfp f64_to_f32(double x)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar2 = (uint)((ulonglong)x >> 0x20);
  uVar3 = SUB84(x,0);
  if (0xffe00000 < uVar2 * 2) {
    return (float)((int)(uVar2 * 2) >> 0x15);
  }
  uVar4 = (uVar2 & 0x7fffffff) >> 0x14;
  uVar5 = uVar4 - 0x380;
  if (0x37f < uVar4 && uVar5 != 0) {
    if (uVar5 < 0xff) {
      uVar4 = (uVar2 << 0xc | uVar3 >> 0x14) >> 9;
      bVar1 = ((ulonglong)x & 0x20000000) != 0;
      if ((CARRY4(uVar3 * 8,uVar3 * 8) || CARRY4(uVar3 * 0x10,(uint)bVar1)) &&
          uVar3 * 0x10 + (uint)bVar1 != 0) {
        uVar4 = uVar4 + 1;
      }
      return (float)(uVar4 + (uVar5 * 0x800000 | uVar2 & 0x80000000));
    }
    return (float)((((int)uVar2 >> 0x1f) * -0x100 + 0xff) * 0x800000);
  }
  if (uVar5 == 0) {
    uVar3 = (int)(uVar2 << 0xc | uVar3 >> 10) >> 9;
    if (0xfffffffd < uVar3 && uVar3 + 2 != 0) {
      return (float)((uVar3 + 2) * 0x800000 | uVar3 << 0x1f & uVar2);
    }
  }
  return (float)(uVar2 & 0x80000000);
}


/* @0801f376 f32_div OK */

float __stdcall_softfp f32_div(float x,float y)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  float fVar8;
  bool bVar9;
  
  fVar8 = (float)(((uint)x ^ (uint)y) & 0x80000000);
  uVar5 = (uint)ABS(x) >> 0x17;
  if (uVar5 == 0) {
    if ((uint)ABS(y) >> 0x17 == 0) {
      return NAN;
    }
    if ((uint)ABS(y) >> 0x17 != 0xff) {
      return fVar8;
    }
joined_r0x0801f3e2:
    if (((uint)y & 0x7fffff) != 0) {
      return NAN;
    }
    return fVar8;
  }
  uVar3 = (uint)ABS(y) >> 0x17;
  if (uVar3 == 0) {
    if ((uVar5 == 0xff) && (((uint)x & 0x7fffff) != 0)) {
      return NAN;
    }
  }
  else {
    if (uVar5 != 0xff) {
      if (uVar3 == 0xff) goto joined_r0x0801f3e2;
      iVar6 = uVar5 - uVar3;
      uVar4 = ((int)x << 8 | 0x80000000U) >> 1;
      uVar3 = ((int)y << 8 | 0x80000000U) >> 1;
      uVar2 = 0x100;
      uVar5 = uVar4 - uVar3;
      if (uVar4 < uVar3) {
        iVar6 = iVar6 + -1;
        uVar5 = uVar5 * 2 + uVar3;
      }
      do {
        uVar5 = uVar5 * 2;
        bVar9 = uVar3 <= uVar5;
        if (bVar9) {
          uVar5 = uVar5 - uVar3;
        }
        uVar4 = uVar2 * 2;
        bVar1 = CARRY4(uVar2,uVar2);
        uVar2 = uVar2 * 2 + (uint)bVar9;
      } while (!bVar1 && !CARRY4(uVar4,(uint)bVar9));
      iVar7 = iVar6 + 0x7f;
      if (iVar7 == 0 || iVar6 < -0x7f) {
        uVar5 = 0;
        if ((iVar7 == 0) &&
           (uVar3 = (int)(uVar2 * 0x100) >> 9, iVar6 = uVar3 + 2, 0xfffffffd < uVar3 && iVar6 != 0))
        {
          uVar5 = iVar6 * 0x800000;
        }
      }
      else if (iVar7 < 0xff) {
        uVar5 = (uVar2 >> 1) + iVar7 * 0x800000 + (uint)((uVar2 & 1) != 0);
      }
      else {
        uVar5 = 0x7f800000;
      }
      goto LAB_0801f3ca;
    }
    if (((uint)x & 0x7fffff) != 0) {
      return NAN;
    }
    if (uVar3 == 0xff) {
      return NAN;
    }
  }
  uVar5 = 0x7f800000;
LAB_0801f3ca:
  return (float)(uVar5 | (uint)fVar8);
}


/* @0801f41a app_WWDG_trap WARN */

void __stdcall_softfp app_WWDG_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0801f41c log_page_address OK */

L434_LogPage * __stdcall_softfp log_page_address(uint index)

{
  return PTR_log_pages_0801f600 + index;
}


/* @0801f424 log_append_sample_to_page OK */

void __stdcall_softfp log_append_sample_to_page(ushort sample,uint timestamp)

{
  ushort uVar1;
  L434_LogPage *data;
  ushort *puVar2;
  uint uVar3;
  int iVar4;
  L434_LogPage *address;
  ulonglong uVar5;
  
  data = PTR_DAT_0801f610;
  if ((*DAT_0801f608 == DAT_0801f60c) || (*DAT_0801f604 < 0xdc)) {
    address = PTR_log_pages_0801f600 + *DAT_0801f604;
    puVar2 = &PTR_DAT_0801f610->count;
    if (*puVar2 == 0) {
      flash_erase_with_retry((uint)address);
      flash_erase_with_retry((uint)(address->samples + 0x38));
      data->marker = DAT_0801f614;
      data->sequence = *(uint *)(DAT_0801f604 + 2);
      data->start_time = timestamp;
      data->interval = *DAT_0801f618;
      data->start_reading = *DAT_0801f61c;
      for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1) {
        flash_write_word_with_retry
                  ((uint *)(address->samples + uVar3 * 2 + -8),
                   *(uint *)(data->samples + uVar3 * 2 + -8));
      }
    }
    data->samples[*puVar2] = sample;
    uVar3 = *puVar2 + 1;
    *puVar2 = (ushort)uVar3;
    if (-1 < (int)(uVar3 * -0x80000000)) {
      flash_write_word_with_retry
                ((uint *)(address->samples + ((uVar3 & 0xffff) - 2)),
                 *(uint *)((int)data->samples + (((uVar3 & 0xffff) * 2 + 0xc & 0xfffffffc) - 0x10)))
      ;
    }
    if (0x6d < *puVar2) {
      data->end_reading = *DAT_0801f61c;
      uVar1 = (ushort)DAT_0801f620;
      data->marker_a = uVar1;
      data->marker_b = uVar1;
      data->close_code = 0x55;
      data->footer_marker = DAT_0801f624;
      uVar3 = crc32_words(data,0xfc);
      data->crc = uVar3;
      for (uVar3 = 0x3b; uVar3 < 0x40; uVar3 = uVar3 + 1) {
        flash_write_word_with_retry
                  ((uint *)(address->samples + uVar3 * 2 + -8),
                   *(uint *)(data->samples + uVar3 * 2 + -8));
      }
      log_clear_page_buffer();
      puVar2 = DAT_0801f604;
      *(int *)(DAT_0801f604 + 2) = *(int *)(DAT_0801f604 + 2) + 1;
      uVar1 = *puVar2;
      *puVar2 = uVar1 + 1;
      iVar4 = *DAT_0801f608;
      if (iVar4 == DAT_0801f60c) {
        uVar5 = unsigned_divmod((uint)(ushort)(uVar1 + 1),0xdc);
        *puVar2 = (ushort)(uVar5 >> 0x20);
      }
      if (iVar4 != DAT_0801f784) {
        state_checkpoint_changed_words();
      }
    }
  }
  return;
}


/* @0801f51e log_check_page_limit OK */

int __stdcall_softfp log_check_page_limit(void)

{
  int iVar1;
  
  iVar1 = 1;
  if ((*DAT_0801f608 == DAT_0801f60c) || (*DAT_0801f604 < 0xdc)) {
    iVar1 = 0;
  }
  return iVar1;
}


/* @0801f536 log_init_pages OK */

void __stdcall_softfp log_init_pages(void)

{
  L434_LogPage *pLVar1;
  uint uVar2;
  L434_LogPage *address;
  
  pLVar1 = PTR_log_pages_0801f600;
  if ((PTR_log_pages_0801f600->marker == DAT_0801f614) && (PTR_log_pages_0801f600->sequence != 0)) {
    *(uint *)(DAT_0801f604 + 2) = PTR_log_pages_0801f600->sequence + 0xdc;
  }
  else {
    *(undefined4 *)(DAT_0801f604 + 2) = 1;
  }
  for (uVar2 = 0; uVar2 < 0xdc; uVar2 = uVar2 + 1) {
    address = pLVar1 + uVar2;
    if ((address->marker == DAT_0801f614) && (pLVar1[uVar2].sequence != 0)) {
      flash_erase_with_retry((uint)address);
      flash_erase_with_retry((uint)(address->samples + 0x38));
    }
  }
  log_clear_page_buffer();
  *DAT_0801f604 = 0;
  return;
}


/* @0801f58e log_get_page_index OK */

ushort __stdcall_softfp log_get_page_index(void)

{
  return *DAT_0801f604;
}


/* @0801f594 log_get_pending_count OK */

ushort __stdcall_softfp log_get_pending_count(void)

{
  return *DAT_0801f844;
}


/* @0801f59a log_scan_pages OK */

void __stdcall_softfp log_scan_pages(void)

{
  bool bVar1;
  ushort *puVar2;
  L434_LogPage *pLVar3;
  
  bVar1 = false;
  log_clear_page_buffer();
  puVar2 = DAT_0801f604;
  *DAT_0801f604 = 0;
  puVar2[2] = 1;
  puVar2[3] = 0;
  while( true ) {
    if (0xdb < *puVar2) {
      return;
    }
    pLVar3 = PTR_log_pages_0801f600 + *puVar2;
    if (((pLVar3->marker == DAT_0801f614) && (pLVar3->sequence != 0)) &&
       (*(int *)pLVar3->samples != 0)) {
      if (pLVar3->count == 0) {
        log_finalize_partial_page((ushort)DAT_0801f848);
        bVar1 = true;
      }
      else if (*(uint *)(puVar2 + 2) <= pLVar3->sequence) {
        *(uint *)(puVar2 + 2) = pLVar3->sequence + 1;
      }
    }
    else {
      bVar1 = true;
    }
    if (bVar1) break;
    *puVar2 = *puVar2 + 1;
  }
  return;
}


/* @0801f628 log_iterate_sample OK */

int __stdcall_softfp log_iterate_sample(int restart,ushort *sample,uint *timestamp)

{
  ushort uVar1;
  bool bVar2;
  ushort *puVar3;
  L434_LogPage *pLVar4;
  int iVar5;
  uint uVar6;
  ulonglong uVar7;
  
  puVar3 = DAT_0801f84c;
  bVar2 = false;
  if (restart == 1) {
    uVar6 = 0;
    DAT_0801f84c[1] = 0;
    if (*DAT_0801f850 == DAT_0801f854) {
      for (; uVar6 < 0xdc; uVar6 = uVar6 + 1 & 0xffff) {
        uVar7 = unsigned_divmod(uVar6 + 1,0xdc);
        iVar5 = (int)(uVar7 >> 0x20);
        if (PTR_log_pages_0801f858[iVar5].marker == 0) {
          bVar2 = true;
        }
        else if (PTR_log_pages_0801f858[iVar5].sequence < PTR_log_pages_0801f858[uVar6].sequence) {
          uVar7 = unsigned_divmod(uVar6 + 1 & 0xffff,0xdc);
          puVar3[1] = (ushort)(uVar7 >> 0x20);
          bVar2 = true;
        }
        if (bVar2) break;
      }
    }
    puVar3[2] = 0;
    *puVar3 = 0;
    *(undefined4 *)(puVar3 + 4) = *(undefined4 *)(DAT_0801f94c + (uint)puVar3[1] * 0x100);
  }
  if ((puVar3[2] == 0) &&
     (puVar3[6] = 0, pLVar4 = PTR_log_pages_0801f858, puVar3[7] = 0, *puVar3 < 0xdc)) {
    if ((PTR_log_pages_0801f858[puVar3[1]].marker == DAT_0801f964) &&
       (*(int *)PTR_log_pages_0801f858[puVar3[1]].samples != 0)) {
      uVar6 = crc32_words(PTR_log_pages_0801f858 + puVar3[1],0xfc);
      uVar1 = puVar3[1];
      if (((uVar6 == pLVar4[uVar1].crc) && (*(uint *)(puVar3 + 4) == pLVar4[uVar1].sequence)) &&
         (pLVar4[uVar1].count != 0)) {
        puVar3[6] = 1;
        puVar3[7] = 0;
      }
    }
  }
  pLVar4 = PTR_log_pages_0801f858;
  iVar5 = *(int *)(puVar3 + 6);
  if (iVar5 == 1) {
    uVar6 = (uint)puVar3[1];
    uVar1 = puVar3[2];
    *sample = PTR_log_pages_0801f858[uVar6].samples[uVar1];
    *timestamp = pLVar4[uVar6].start_time + (uint)uVar1 * pLVar4[uVar6].interval;
    puVar3[2] = uVar1 + 1;
    if (pLVar4[uVar6].count <= (ushort)(uVar1 + 1)) {
      puVar3[1] = (ushort)(uVar6 + 1);
      if (*DAT_0801f850 == DAT_0801f854) {
        uVar7 = unsigned_divmod(uVar6 + 1 & 0xffff,0xdc);
        puVar3[1] = (ushort)(uVar7 >> 0x20);
      }
      puVar3[2] = 0;
      *puVar3 = *puVar3 + 1;
      *(int *)(puVar3 + 4) = *(int *)(puVar3 + 4) + 1;
    }
  }
  else {
    uVar1 = *sample;
    *sample = (ushort)(uVar1 & 0xf000);
    uVar6 = DAT_0801f968 & uVar1 & 0xf000;
    *sample = (ushort)uVar6;
    uVar6 = DAT_0801f96c & uVar6;
    *sample = (ushort)uVar6;
    uVar6 = DAT_0801f970 & uVar6;
    *sample = (ushort)uVar6;
    uVar6 = uVar6 & 0x7fff;
    *sample = (ushort)uVar6;
    *timestamp = uVar6;
  }
  return iVar5;
}


/* @0801f788 log_read_last_entry OK */

int __stdcall_softfp log_read_last_entry(ushort *sample,uint *timestamp)

{
  ushort uVar1;
  bool bVar2;
  L434_LogPage *pLVar3;
  int iVar4;
  uint uVar5;
  ulonglong uVar6;
  ushort local_24;
  int local_20;
  
  pLVar3 = PTR_log_pages_0801f858;
  bVar2 = false;
  local_20 = 0;
  local_24 = 0;
  for (uVar5 = 0; uVar5 < 0xdc; uVar5 = uVar5 + 1 & 0xffff) {
    uVar6 = unsigned_divmod(uVar5 + 1,0xdc);
    iVar4 = (int)(uVar6 >> 0x20);
    if ((pLVar3[iVar4].marker == 0) || (pLVar3[iVar4].sequence < pLVar3[uVar5].sequence)) {
      uVar6 = unsigned_divmod(uVar5,0xdc);
      local_24 = (ushort)(uVar6 >> 0x20);
      bVar2 = true;
    }
    if (bVar2) break;
  }
  pLVar3 = pLVar3 + local_24;
  if ((pLVar3->marker == DAT_0801f964) && (pLVar3->count != 0)) {
    local_20 = 1;
  }
  if (local_20 == 1) {
    *sample = pLVar3->samples[pLVar3->count - 1];
    *timestamp = pLVar3->start_time + (uint)pLVar3->count * pLVar3->interval;
  }
  else {
    uVar1 = *sample;
    *sample = (ushort)(uVar1 & 0xf000);
    uVar5 = DAT_0801f968 & uVar1 & 0xf000;
    *sample = (ushort)uVar5;
    uVar5 = DAT_0801f96c & uVar5;
    *sample = (ushort)uVar5;
    uVar5 = DAT_0801f970 & uVar5;
    *sample = (ushort)uVar5;
    uVar5 = uVar5 & 0x7fff;
    *sample = (ushort)uVar5;
    *timestamp = uVar5;
  }
  return local_20;
}


/* @0801f85c log_finalize_partial_page OK */

void __stdcall_softfp log_finalize_partial_page(ushort close_code)

{
  ushort uVar1;
  ushort *puVar2;
  L434_LogPage *pLVar3;
  ushort *puVar4;
  L434_LogPage *pLVar5;
  uint uVar6;
  ulonglong uVar7;
  
  puVar2 = DAT_0801f974;
  if ((int)((uint)*DAT_0801f974 << 0x1f) < 0) {
    uVar1 = *DAT_0801f974 + 1;
    *DAT_0801f974 = uVar1;
    flash_write_word_with_retry
              ((uint *)(PTR_log_pages_0801f97c[*DAT_0801f980].samples + (uVar1 - 2)),
               *(uint *)((int)PTR_DAT_0801f978->samples +
                        (((uint)uVar1 * 2 + 0xc & 0xfffffffc) - 0x10)));
  }
  pLVar3 = PTR_log_pages_0801f97c;
  if (*DAT_0801f980 < 0xdc) {
    pLVar5 = PTR_log_pages_0801f97c + *DAT_0801f980;
    if ((((pLVar5->marker == DAT_0801f964) && (pLVar5->sequence != 0)) &&
        (*(int *)pLVar5->samples != 0)) && (pLVar5->count == 0)) {
      *puVar2 = 0;
      for (uVar6 = 0; (uVar6 < 0x6e && ((pLVar5->samples[uVar6] & 0xfff) != 0)); uVar6 = uVar6 + 1)
      {
        *puVar2 = *puVar2 + 1;
      }
      puVar2[1] = *DAT_0801f984;
      uVar1 = (ushort)DAT_0801f988;
      puVar2[2] = uVar1;
      puVar2[3] = uVar1;
      puVar2[4] = close_code;
      *(undefined4 *)(puVar2 + 6) = DAT_0801f98c;
      for (uVar6 = 0x3b; puVar4 = DAT_0801f980, uVar6 < 0x3f; uVar6 = uVar6 + 1) {
        flash_write_word_with_retry
                  ((uint *)(pLVar5->samples + uVar6 * 2 + -8),
                   *(uint *)(PTR_DAT_0801f978->samples + uVar6 * 2 + -8));
      }
      uVar6 = crc32_words(pLVar3 + *DAT_0801f980,0xfc);
      *(uint *)(puVar2 + 8) = uVar6;
      flash_write_word_with_retry(&pLVar3[*puVar4].crc,uVar6);
      log_clear_page_buffer();
      *(uint *)(puVar4 + 2) = pLVar3[*puVar4].sequence + 1;
      uVar1 = *puVar4 + 1;
      *puVar4 = uVar1;
      if (*DAT_0801f990 == DAT_0801f994) {
        uVar7 = unsigned_divmod((uint)uVar1,0xdc);
        *puVar4 = (ushort)(uVar7 >> 0x20);
      }
    }
  }
  return;
}


/* @0801f950 log_clear_page_buffer OK */

void __stdcall_softfp log_clear_page_buffer(void)

{
  L434_LogPage *pLVar1;
  uint uVar2;
  
  pLVar1 = PTR_DAT_0801f978;
  for (uVar2 = 0; uVar2 < 0x40; uVar2 = uVar2 + 1) {
    (pLVar1->samples + uVar2 * 2 + -8)[0] = 0;
    (pLVar1->samples + uVar2 * 2 + -8)[1] = 0;
  }
  return;
}


/* @0801f998 plot_copy_point_and_compare OK */

void __stdcall_softfp plot_copy_point_and_compare(void *series,void *point,void *previous)

{
  undefined4 extraout_r0;
  undefined4 extraout_r1;
  float x;
  char cVar1;
  
  mem_copy_aligned(previous,point,0x14);
  cVar1 = *(int *)series != 0;
  if (*(int *)series == 1) {
    f32_compare_flags(*(float *)((int)series + 8),*(float *)point);
    if (cVar1 == '\0') {
      *(undefined4 *)previous = extraout_r0;
      return;
    }
    f32_compare_flags(x,*(float *)((int)series + 4));
    if (cVar1 == '\0') {
      *(undefined4 *)previous = extraout_r1;
    }
  }
  return;
}


/* @0801f9cc plot_dispatch_series_point OK */

void __stdcall_softfp
plot_dispatch_series_point(void *series,void *points,uint *index,uint mode,void *last_point)

{
  uint uVar1;
  
  if ((mode == 3) && (*(int *)((int)series + 0x2c) != 0)) {
    uVar1 = *index;
    *index = uVar1 + 1;
    *(uint *)((int)points + 0x4c) = uVar1;
    (**(code **)((int)series + 0x2c))((int)points + 0x38,*(undefined4 *)((int)series + 0x20));
  }
  if (*(int *)((int)series + 0x30) != 0) {
    uVar1 = *index;
    if (*(uint *)((int)points + 0x20) < *(uint *)((int)points + 4)) {
      *index = uVar1 + 1;
      *(uint *)((int)points + 0x30) = uVar1;
      uVar1 = *index;
      *index = uVar1 + 1;
      *(uint *)((int)points + 0x14) = uVar1;
      (**(code **)((int)series + 0x30))((int)points + 0x1c,*(undefined4 *)((int)series + 0x20));
      (**(code **)((int)series + 0x30))(points,*(undefined4 *)((int)series + 0x20));
    }
    else {
      *index = uVar1 + 1;
      *(uint *)((int)points + 0x14) = uVar1;
      uVar1 = *index;
      *index = uVar1 + 1;
      *(uint *)((int)points + 0x30) = uVar1;
      (**(code **)((int)series + 0x30))(points,*(undefined4 *)((int)series + 0x20));
      (**(code **)((int)series + 0x30))((int)points + 0x1c,*(undefined4 *)((int)series + 0x20));
    }
  }
  if ((last_point != (void *)0x0) && (*(int *)((int)series + 0x34) != 0)) {
    uVar1 = *index;
    *index = uVar1 + 1;
    *(uint *)((int)last_point + 0x14) = uVar1;
    (**(code **)((int)series + 0x34))(last_point,*(undefined4 *)((int)series + 0x20));
  }
  return;
}


/* @0801fa6a plot_run_callbacks OK */

int __stdcall_softfp plot_run_callbacks(void *series)

{
  void *series_00;
  int iVar1;
  uint x;
  int iVar2;
  uint x_00;
  int iVar3;
  uint x_01;
  int iVar4;
  char cVar5;
  double dVar6;
  double dVar7;
  uint local_cc;
  uint local_c8;
  int local_c4;
  int local_c0;
  uint local_bc;
  float local_b8 [2];
  uint local_b0;
  double local_a0;
  float local_98 [3];
  int local_8c;
  int local_88;
  int local_80;
  float local_7c [3];
  int local_70;
  int local_6c;
  int local_64;
  undefined1 auStack_60 [24];
  int local_48;
  undefined1 auStack_44 [4];
  uint local_40;
  undefined1 auStack_30 [24];
  void *local_18;
  
  if (*(uint *)((int)series + 0x14) < *(uint *)((int)series + 0x18)) {
    if (*(uint *)((int)series + 0x1c) - 0x20 < DAT_0801fd18) {
      if ((*(uint *)((int)series + 0x1c) & 1) == 0) {
        local_18 = series;
        if ((*(code **)((int)series + 0x24) == (code *)0x0) ||
           (iVar1 = (**(code **)((int)series + 0x24))
                              (*(uint *)((int)series + 0x14),*(uint *)((int)series + 0x18),
                               *(undefined4 *)((int)series + 0x20)), iVar1 != 0)) {
          if (*(int *)((int)local_18 + 0x28) != 0) {
            x_00 = *(uint *)((int)local_18 + 0x14);
            x = (*(int *)((int)local_18 + 0x18) - x_00) + 1;
            x_01 = *(uint *)((int)local_18 + 0x1c);
            if (x < x_01) {
              local_a0 = (double)((ulonglong)DAT_0801fd1c << 0x20);
            }
            else {
              dVar6 = u32_to_f64_entry(x);
              dVar7 = u32_to_f64_entry(x_01);
              local_a0 = f64_div(dVar6,dVar7);
            }
            dVar6 = u32_to_f64_entry(x_00);
            dVar7 = f64_mul((double)((ulonglong)DAT_0801fd20 << 0x20),local_a0);
            dVar6 = f64_add(dVar7,dVar6);
            local_bc = f64_trunc_u32_sat(dVar6);
            local_c0 = 0;
            local_c4 = 0;
            local_c8 = 0;
            iVar1 = 0;
            local_cc = 3;
            mem_fill_aligned(local_98,0x54,0);
            mem_fill_aligned(auStack_30,0x18,0);
            while (series_00 = local_18, iVar4 = local_c0, iVar3 = local_c4,
                  local_cc <= *(uint *)((int)local_18 + 0x1c)) {
              while (iVar3 == 0) {
                iVar2 = (**(code **)((int)series_00 + 0x28))
                                  (auStack_44,*(undefined4 *)((int)series_00 + 0x20));
                if (iVar2 == 0) {
                  iVar4 = 1;
                  break;
                }
                if ((*(uint *)((int)series_00 + 0x14) <= local_40) &&
                   (local_40 <= *(uint *)((int)series_00 + 0x18))) {
                  plot_copy_point_and_compare(series_00,auStack_44,local_b8);
                  mem_copy_aligned(auStack_30,local_b8,0x18);
                  iVar3 = 1;
                }
              }
              local_c4 = iVar3;
              local_c0 = iVar4;
              if (iVar4 == 1) break;
              if (local_bc < local_40) {
                local_18 = series_00;
                plot_dispatch_series_point(series_00,local_98,&local_c8,local_cc,(void *)0x0);
                if (local_cc == *(int *)((int)local_18 + 0x1c) - 3U) {
                  local_cc = local_cc + 1;
                  local_bc = *(uint *)((int)local_18 + 0x18);
                }
                else {
                  local_cc = local_cc + 2;
                  dVar6 = u32_to_f64_entry(*(uint *)((int)local_18 + 0x14));
                  dVar7 = u32_to_f64_entry(local_cc);
                  dVar7 = f64_mul(dVar7,local_a0);
                  dVar6 = f64_add(dVar7,dVar6);
                  local_bc = f64_trunc_u32_sat(dVar6);
                }
                mem_fill_aligned(local_98,0x54,0);
                iVar1 = 0;
              }
              else {
                local_18 = series_00;
                if (local_48 == 0) {
                  mem_copy_aligned(auStack_60,local_b8,0x18);
                  local_48 = 1;
                }
                if (iVar1 == 0) {
                  if (local_b0 == 1) {
                    if (*(int *)((int)local_18 + 0xc) == 0) {
                      if (local_80 == 0) {
                        mem_copy_aligned(local_98,local_b8,0x18);
                      }
                      if (local_64 == 0) {
                        mem_copy_aligned(local_7c,local_b8,0x18);
                      }
                    }
                    else {
LAB_0801fc98:
                      iVar1 = 1;
                      mem_copy_aligned(local_98,local_b8,0x18);
                      mem_copy_aligned(local_7c,local_b8,0x18);
                    }
                  }
                  else if (local_b0 != 0) {
                    cVar5 = 2 < local_b0;
                    if (local_b0 == 3) {
                      if (*(int *)((int)local_18 + 0x10) != 0) goto LAB_0801fc98;
                      if (local_80 == 0) {
                        mem_copy_aligned(local_98,local_b8,0x18);
                      }
                      if (local_64 == 0) {
                        mem_copy_aligned(local_7c,local_b8,0x18);
                      }
                    }
                    else if (!(bool)cVar5) {
                      f32_compare_flags(local_b8[0],local_98[0]);
                      iVar3 = local_88;
                      iVar4 = local_8c;
                      if ((cVar5 == '\0') || (cVar5 = true, local_80 == 0)) {
                        local_80 = 1;
                        mem_copy_aligned(local_98,local_b8,0x18);
                        if (iVar4 == 1) {
                          local_8c = 1;
                        }
                        cVar5 = iVar3 != 0;
                        if (iVar3 == 1) {
                          local_88 = 1;
                        }
                      }
                      f32_compare_flags(local_7c[0],local_b8[0]);
                      iVar3 = local_6c;
                      iVar4 = local_70;
                      if ((cVar5 == '\0') || (local_64 == 0)) {
                        local_64 = 1;
                        mem_copy_aligned(local_7c,local_b8,0x18);
                        if (iVar4 == 1) {
                          local_70 = 1;
                        }
                        if (iVar3 == 1) {
                          local_6c = 1;
                        }
                      }
                    }
                  }
                }
                local_c4 = 0;
              }
            }
            local_18 = series_00;
            plot_dispatch_series_point(series_00,local_98,&local_c8,local_cc,auStack_30);
          }
          if (*(code **)((int)local_18 + 0x38) != (code *)0x0) {
            (**(code **)((int)local_18 + 0x38))(*(undefined4 *)((int)local_18 + 0x20));
          }
          iVar1 = 0;
        }
        else {
          iVar1 = 4;
        }
      }
      else {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 2;
    }
  }
  else {
    iVar1 = 1;
  }
  return iVar1;
}


/* @0801fd24 f32_reverse_compare_flags OK */

void __stdcall_softfp f32_reverse_compare_flags(float x,float y)

{
  uint uVar1;
  
  if (((uint)((int)x * 2) < 0xff000001) && ((uint)((int)y * 2) < 0xff000001)) {
    uVar1 = (uint)x | (uint)y;
    if ((CARRY4(uVar1,uVar1)) && ((uVar1 & 0x7fffffff) != 0)) {
      return;
    }
  }
  return;
}


/* @0801fd4c f32_to_f64 OK */

double __stdcall_softfp f32_to_f64(float x)

{
  float fVar1;
  uint uVar2;
  
  fVar1 = (float)((int)x * 2);
  if ((uint)fVar1 < 0xff000000) {
    if (0x1000000 < (uint)fVar1 || (int)x * -2 == -0x1000000) {
      return (double)CONCAT44(((uint)ABS(x) >> 3) + 0x38000000 | (uint)x & 0x80000000,(int)x << 0x1d
                             );
    }
    uVar2 = (uint)x & 0x80000000;
  }
  else {
    if (fVar1 != -1.7014118e+38) {
      fVar1 = ABS(x);
    }
    uVar2 = (uint)fVar1 >> 4 | (uint)x;
  }
  return (double)((ulonglong)uVar2 << 0x20);
}


/* @0801fd7e app_FLASH_trap WARN */

void __stdcall_softfp app_FLASH_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0801fd80 diagnostic_load_or_init OK */

void __stdcall_softfp diagnostic_load_or_init(void)

{
  if (*DAT_0801ffc4 != DAT_0801ffc8) {
    diagnostic_init();
    return;
  }
  *DAT_0801ffcc = (char)DAT_0801ffc4[2];
  return;
}


/* @0801fd9c diagnostic_record OK */

void __stdcall_softfp diagnostic_record(uint event_code,uint detail)

{
  undefined1 uVar1;
  char cVar2;
  void *data;
  undefined4 uVar3;
  uint *address;
  uint uVar4;
  uint uVar5;
  longlong lVar6;
  undefined4 local_1c;
  
  uVar3 = DAT_0801ffd8;
  uVar5 = 0;
  irq_guard_enter();
  if (*DAT_0801ffcc == '\0') {
    *DAT_0801ffcc = (char)event_code;
  }
  data = DAT_0801ffc4;
  uVar4 = 0;
  while ((uVar4 < 0x1b && (*(byte *)((int)DAT_0801ffc4 + uVar4 * 8 + 8) != event_code))) {
    uVar4 = uVar4 + 1 & 0xff;
  }
  if (uVar4 < 0x1b) {
    uVar1 = *(undefined1 *)((int)DAT_0801ffc4 + uVar4 * 8 + 8);
    local_1c = CONCAT31((int3)((uint)uVar3 >> 8),uVar1);
    cVar2 = *(char *)((int)DAT_0801ffc4 + uVar4 * 8 + 9);
    if (cVar2 != -1) {
      local_1c._0_2_ = CONCAT11(cVar2 + '\x01',uVar1);
    }
    local_1c = CONCAT22(*(undefined2 *)((int)DAT_0801ffc4 + uVar4 * 8 + 10),(undefined2)local_1c);
    eeprom_write_changed_word((uint *)((int)DAT_0801ffc4 + uVar4 * 8 + 8),local_1c);
  }
  else {
    while ((uVar5 < 0x1b && (*(char *)((int)DAT_0801ffc4 + uVar5 * 8 + 8) != '\0'))) {
      uVar5 = uVar5 + 1 & 0xff;
    }
    if (uVar5 < 0x1b) {
      lVar6 = rtc_read_time((longlong *)0x0);
      local_1c._0_2_ = CONCAT11(1,(char)event_code);
      local_1c = CONCAT22((short)detail,(undefined2)local_1c);
      eeprom_write_changed_word((uint *)((int)data + uVar5 * 8 + 4),(uint)lVar6);
      eeprom_write_changed_word((uint *)((int)data + uVar5 * 8 + 8),local_1c);
    }
  }
  address = (uint *)((int)data + (event_code >> 5) * 4 + 0xdc);
  uVar4 = *address;
  uVar5 = 1 << (event_code & 0x1f) | uVar4;
  if (uVar5 != uVar4) {
    eeprom_write_changed_word(address,uVar5);
  }
  uVar5 = crc32_words(data,0xfc);
  eeprom_write_changed_word((uint *)((int)data + 0xfc),uVar5);
  if ((((event_code != 6) && (event_code != 200)) && (event_code != 0x10)) &&
     (((event_code != 2 && (*DAT_0801ffd0 != 4)) && (*DAT_0801ffd0 != 5)))) {
    state_latch_first_fault_time();
  }
  irq_guard_leave();
  return;
}


/* @0801fe9c diagnostic_display_first_error OK */

void __stdcall_softfp diagnostic_display_first_error(void)

{
  ushort uVar1;
  uint code;
  
  uVar1 = 0;
  while( true ) {
    if (0x1a < uVar1) {
      return;
    }
    code = (uint)*(byte *)(DAT_0801ffc4 + (uint)uVar1 * 8 + 8);
    if (((code != 0) && (code != 200)) && (code != 2)) break;
    uVar1 = uVar1 + 1;
  }
  lcd_clear_symbol(5);
  lcd_show_error_code(code);
  return;
}


/* @0801fed2 diagnostic_init OK */

void __stdcall_softfp diagnostic_init(void)

{
  uint *data;
  uint uVar1;
  byte bVar2;
  
  bVar2 = 0;
  *DAT_0801ffcc = 0;
  data = DAT_0801ffc4;
  eeprom_write_changed_word(DAT_0801ffc4,DAT_0801ffc8);
  for (uVar1 = 0; uVar1 < 0x1b; uVar1 = uVar1 + 1) {
    eeprom_write_changed_word(data + uVar1 * 2 + 1,0);
    eeprom_write_changed_word(data + uVar1 * 2 + 2,0);
  }
  for (; bVar2 < 8; bVar2 = bVar2 + 1) {
    eeprom_write_changed_word(data + bVar2 + 0x37,0);
  }
  uVar1 = crc32_words(data,0xfc);
  eeprom_write_changed_word(data + 0x3f,uVar1);
  return;
}


/* @0801ff38 diagnostic_get_timestamp OK */

uint __stdcall_softfp diagnostic_get_timestamp(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  while( true ) {
    iVar3 = DAT_0801ffc4 + iVar2 * 8;
    cVar1 = *(char *)(iVar3 + 8);
    if ((cVar1 != -0x38) && (cVar1 != '\x02')) break;
    iVar2 = iVar2 + 1;
  }
  return *(uint *)(iVar3 + 4);
}


/* @0801ff52 diagnostic_get_code OK */

uint __stdcall_softfp diagnostic_get_code(void)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  while ((uVar1 = (uint)*(byte *)(DAT_0801ffc4 + iVar2 * 8 + 8), uVar1 == 200 || (uVar1 == 2))) {
    iVar2 = iVar2 + 1;
  }
  return uVar1;
}


/* @0801ff6a diagnostic_has_code OK */

uint __stdcall_softfp diagnostic_has_code(uint event_code)

{
  ushort uVar1;
  
  uVar1 = 0;
  while( true ) {
    if (0x1a < uVar1) {
      return 0;
    }
    if (event_code == *(byte *)(DAT_0801ffc4 + (uint)uVar1 * 8 + 8)) break;
    uVar1 = uVar1 + 1;
  }
  return 1;
}


/* @0801ff96 diagnostic_get_count OK */

uint __stdcall_softfp diagnostic_get_count(uint event_code)

{
  ushort uVar1;
  int iVar2;
  
  uVar1 = 0;
  while( true ) {
    if (0x1a < uVar1) {
      return 0;
    }
    iVar2 = DAT_0801ffc4 + (uint)uVar1 * 8;
    if (event_code == *(byte *)(iVar2 + 8)) break;
    uVar1 = uVar1 + 1;
  }
  return (uint)*(byte *)(iVar2 + 9);
}


/* @0801ffdc eeprom_write_changed_word OK */

void __stdcall_softfp eeprom_write_changed_word(uint *address,uint value)

{
  irq_guard_enter();
  if (value != *address) {
    eeprom_unlock();
    eeprom_program(2,address,value);
    eeprom_lock();
  }
  irq_guard_leave();
  return;
}


/* @08020004 eeprom_write_word_with_retry WARN */

void __stdcall_softfp eeprom_write_word_with_retry(uint *address,uint value)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  irq_guard_enter();
  if (value != *address) {
    do {
      eeprom_unlock();
      iVar1 = eeprom_program(2,address,value);
      eeprom_lock();
      uVar2 = uVar2 + 1;
      if (iVar1 == 0) break;
      delay_ticks(5);
    } while (uVar2 < 4);
    if (iVar1 != 0) {
      diagnostic_record(8,0x8b);
                    /* WARNING: Subroutine does not return */
      fatal_error_loop();
    }
  }
  irq_guard_leave();
  return;
}


/* @08020054 flash_write_word_with_retry WARN */

void __stdcall_softfp flash_write_word_with_retry(uint *dst,uint value)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  irq_guard_enter();
  do {
    flash_program_unlock();
    iVar1 = flash_program_operation(2,dst,value);
    flash_program_lock();
    eeprom_lock();
    uVar2 = uVar2 + 1;
    if (iVar1 == 0) break;
    delay_ticks(5);
  } while (uVar2 < 4);
  if (iVar1 == 0) {
    if (*dst != value) {
      diagnostic_record(7,0x118);
    }
    irq_guard_leave();
    return;
  }
  diagnostic_record(7,0x10e);
                    /* WARNING: Subroutine does not return */
  fatal_error_loop();
}


/* @080200b4 flash_erase_with_retry WARN */

void __stdcall_softfp flash_erase_with_retry(uint address)

{
  int iVar1;
  uint uVar2;
  uint local_20;
  uint local_1c;
  uint local_18;
  undefined4 uStack_14;
  
  local_1c = DAT_0802011c;
  uStack_14 = DAT_08020124;
  uVar2 = 0;
  local_20 = 0;
  local_18 = address;
  irq_guard_enter();
  do {
    flash_program_unlock();
    iVar1 = flash_erase_pages(&local_1c,&local_20);
    flash_program_lock();
    eeprom_lock();
    uVar2 = uVar2 + 1;
    if ((iVar1 == 0) || (delay_ticks(5), local_20 == 0xffffffff)) break;
  } while (uVar2 < 4);
  if (iVar1 == 0) {
    irq_guard_leave();
    return;
  }
  diagnostic_record(7,0x187);
                    /* WARNING: Subroutine does not return */
  fatal_error_loop();
}


/* @08020128 mem_copy_aligned OK */

void __stdcall_softfp mem_copy_aligned(void *dst,void *src,uint count)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  bool bVar6;
  
  while (uVar1 = count - 0x10, 0xf < count) {
    uVar2 = *(undefined4 *)src;
    uVar3 = *(undefined4 *)((int)src + 4);
    uVar4 = *(undefined4 *)((int)src + 8);
    uVar5 = *(undefined4 *)((int)src + 0xc);
    src = (void *)((int)src + 0x10);
    *(undefined4 *)dst = uVar2;
    *(undefined4 *)((int)dst + 4) = uVar3;
    *(undefined4 *)((int)dst + 8) = uVar4;
    *(undefined4 *)((int)dst + 0xc) = uVar5;
    dst = (void *)((int)dst + 0x10);
    count = uVar1;
  }
  if ((uVar1 & 8) != 0) {
    uVar2 = *(undefined4 *)src;
    uVar3 = *(undefined4 *)((int)src + 4);
    src = (void *)((int)src + 8);
    *(undefined4 *)dst = uVar2;
    *(undefined4 *)((int)dst + 4) = uVar3;
    dst = (void *)((int)dst + 8);
  }
  if ((int)(count << 0x1d) < 0) {
    uVar2 = *(undefined4 *)src;
    src = (void *)((int)src + 4);
    *(undefined4 *)dst = uVar2;
    dst = (void *)((int)dst + 4);
  }
  bVar6 = (int)(count * -0x80000000) < 0;
  if ((uVar1 & 2) != 0) {
    *(undefined2 *)dst = *(undefined2 *)src;
    src = (void *)((int)src + 2);
    dst = (void *)((int)dst + 2);
    bVar6 = count * -0x80000000 != 0;
  }
  if (bVar6) {
    *(undefined1 *)dst = *(undefined1 *)src;
  }
  return;
}


/* @0802015c mem_copy_bytes OK */

void __stdcall_softfp mem_copy_bytes(void *dst,void *src,uint count)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  
  if ((((uint)src & 3) == 0) && (((uint)dst & 3) == 0)) {
    while (uVar2 = count - 0x10, 0xf < count) {
      uVar3 = *(undefined4 *)src;
      uVar4 = *(undefined4 *)((int)src + 4);
      uVar5 = *(undefined4 *)((int)src + 8);
      uVar6 = *(undefined4 *)((int)src + 0xc);
      src = (void *)((int)src + 0x10);
      *(undefined4 *)dst = uVar3;
      *(undefined4 *)((int)dst + 4) = uVar4;
      *(undefined4 *)((int)dst + 8) = uVar5;
      *(undefined4 *)((int)dst + 0xc) = uVar6;
      dst = (void *)((int)dst + 0x10);
      count = uVar2;
    }
    if ((uVar2 & 8) != 0) {
      uVar3 = *(undefined4 *)src;
      uVar4 = *(undefined4 *)((int)src + 4);
      src = (void *)((int)src + 8);
      *(undefined4 *)dst = uVar3;
      *(undefined4 *)((int)dst + 4) = uVar4;
      dst = (void *)((int)dst + 8);
    }
    if ((int)(count << 0x1d) < 0) {
      uVar3 = *(undefined4 *)src;
      src = (void *)((int)src + 4);
      *(undefined4 *)dst = uVar3;
      dst = (void *)((int)dst + 4);
    }
    bVar7 = (int)(count * -0x80000000) < 0;
    if ((uVar2 & 2) != 0) {
      *(undefined2 *)dst = *(undefined2 *)src;
      src = (void *)((int)src + 2);
      dst = (void *)((int)dst + 2);
      bVar7 = count * -0x80000000 != 0;
    }
    if (bVar7) {
      *(undefined1 *)dst = *(undefined1 *)src;
    }
    return;
  }
  for (; count != 0; count = count - 1) {
    uVar1 = *(undefined1 *)src;
    src = (void *)((int)src + 1);
    *(undefined1 *)dst = uVar1;
    dst = (void *)((int)dst + 1);
  }
  return;
}


/* @08020176 app_RCC_CRS_trap WARN */

void __stdcall_softfp app_RCC_CRS_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08020178 app_crc_clock_disable OK */

void __stdcall_softfp app_crc_clock_disable(void)

{
  *DAT_08020298 = DAT_0802029c & *DAT_08020298;
  return;
}


/* @08020184 crc_initial_ones OK */

uint __stdcall_softfp crc_initial_ones(void)

{
  return 0xffffffff;
}


/* @0802018a crc_final_complement OK */

uint __stdcall_softfp crc_final_complement(uint crc)

{
  return crc ^ 0xffffffff;
}


/* @08020194 crc_update_bytes OK */

uint __stdcall_softfp crc_update_bytes(byte *data,uint size,uint seed)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  byte *pbVar4;
  uint uVar5;
  
  irq_guard_enter();
  puVar1 = DAT_08020298;
  *DAT_08020298 = *DAT_08020298 | 0x1000;
  puVar2 = DAT_080202a0;
  DAT_080202a0[2] = 1;
  puVar2[5] = DAT_080202a4;
  puVar2[2] = 0xa0;
  puVar2[4] = seed;
  puVar2[4] = *puVar2;
  for (uVar5 = 0; uVar5 < size >> 2; uVar5 = uVar5 + 1) {
    pbVar4 = data + uVar5 * 4;
    *puVar2 = (uint)pbVar4[3] |
              (uint)pbVar4[2] << 8 | (uint)pbVar4[1] << 0x10 | (uint)*pbVar4 << 0x18;
  }
  uVar3 = size & 3;
  if (uVar3 != 0) {
    if (uVar3 == 1) {
      *(byte *)puVar2 = data[uVar5 * 4];
    }
    if (uVar3 == 2) {
      *(ushort *)puVar2 = CONCAT11(data[uVar5 * 4],(data + uVar5 * 4)[1]);
    }
    if (uVar3 == 3) {
      pbVar4 = data + uVar5 * 4;
      *(ushort *)puVar2 = CONCAT11(*pbVar4,pbVar4[1]);
      *(byte *)puVar2 = pbVar4[2];
    }
  }
  uVar5 = *puVar2;
  *puVar1 = DAT_0802029c & *puVar1;
  irq_guard_leave();
  return uVar5;
}


/* @08020238 crc32_words OK */

uint __stdcall_softfp crc32_words(void *data,uint bytes)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  irq_guard_enter();
  puVar1 = DAT_08020298;
  *DAT_08020298 = *DAT_08020298 | 0x1000;
  puVar2 = DAT_080202a0;
  DAT_080202a0[2] = 1;
  puVar2[5] = DAT_080202a4;
  puVar2[2] = 0;
  puVar2[4] = 0xffffffff;
  for (uVar4 = 0; uVar4 < bytes >> 2; uVar4 = uVar4 + 1) {
    uVar3 = read_word_at_index(data,uVar4);
    *puVar2 = uVar3;
  }
  uVar4 = *puVar2;
  *puVar1 = DAT_0802029c & *puVar1;
  irq_guard_leave();
  return uVar4;
}


/* @080202a8 read_byte_at_index OK */

byte __stdcall_softfp read_byte_at_index(byte *data,uint index)

{
  return data[index];
}


/* @080202ac read_word_at_index OK */

uint __stdcall_softfp read_word_at_index(void *base,uint index)

{
  return *(uint *)((int)base + index * 4);
}


/* @080202b2 write_word_at_index OK */

void __stdcall_softfp write_word_at_index(void *base,uint index,uint value)

{
  *(uint *)((int)base + index * 4) = value;
  return;
}


/* @080202b8 usb_select_media OK */

void __stdcall_softfp usb_select_media(void)

{
  longlong *plVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  longlong *plVar5;
  longlong lVar6;
  
  plVar1 = DAT_080204e8;
  *(undefined4 *)((int)DAT_080204e8 + 0x1c) = 0;
  lVar6 = rtc_read_time((longlong *)0x0);
  *plVar1 = lVar6;
  plVar5 = plVar1 + 1;
  *(undefined4 *)(plVar1 + 5) = 0;
  *(undefined4 *)((int)plVar1 + 0x2c) = 0;
  pdf_reset_stream_cache();
  if ((int)plVar1[4] == 1) {
    if (*DAT_080204ec == 2) {
      *(undefined4 *)((int)plVar1 + 0x24) = 0;
    }
    else if (*(int *)((int)plVar1 + 0x1c) == 1) {
      *(undefined4 *)((int)plVar1 + 0x24) = 0;
    }
    else {
      uVar3 = pdf_prepare_usb_report();
      *(uint *)((int)plVar1 + 0x24) = uVar3;
    }
  }
  iVar2 = DAT_080204f4;
  if (*(int *)((int)plVar1 + 0x1c) == 0) {
    if ((*DAT_080204f0 == 2) || (*(int *)(DAT_080204f4 + 600) == 1)) {
      *(undefined4 *)(plVar1 + 3) = 0;
      *(undefined4 *)((int)plVar1 + 0x14) = 0;
      *(undefined4 *)plVar5 = 0x200;
      *(undefined4 *)((int)plVar1 + 0xc) = 0x100;
      *(undefined4 *)(plVar1 + 2) = 0x10;
      config_parser_init();
      *(undefined4 *)(plVar1 + 6) = 1;
      if ((*DAT_080204f0 == 5) && (*DAT_080204f8 == 1)) {
        *(undefined4 *)(plVar1 + 4) = 0;
        return;
      }
      *(undefined4 *)(plVar1 + 4) = 1;
      return;
    }
    if (*(int *)(DAT_080204f4 + 0x34) == 1) {
      pcVar4 = string_find_substring((char *)(DAT_080204f4 + 0x38),s__autorun__080204fc);
      if (pcVar4 == (char *)0x0) {
        *(undefined4 *)(plVar1 + 5) = 0;
      }
      else {
        *(undefined4 *)(plVar1 + 5) = 1;
      }
      pcVar4 = string_find_substring((char *)(iVar2 + 0x38),s__internetshortcut__08020508);
      if (pcVar4 == (char *)0x0) {
        *(undefined4 *)((int)plVar1 + 0x2c) = 0;
      }
      else {
        *(undefined4 *)((int)plVar1 + 0x2c) = 1;
      }
    }
    if (*(int *)(iVar2 + 0x30) == 0) {
      *(undefined4 *)(plVar1 + 3) = 1;
      *(undefined4 *)((int)plVar1 + 0x14) = 1;
      *(undefined4 *)plVar5 = 0x800;
      *(undefined4 *)((int)plVar1 + 0xc) = 0x80;
      *(undefined4 *)(plVar1 + 2) = 4;
    }
    else {
      *(undefined4 *)(plVar1 + 3) = 0;
      *(undefined4 *)((int)plVar1 + 0x14) = 1;
      *(undefined4 *)plVar5 = 0x200;
      *(undefined4 *)((int)plVar1 + 0xc) = 0x100;
      *(undefined4 *)(plVar1 + 2) = 0x10;
    }
    *(undefined4 *)(plVar1 + 6) = 0;
    *(undefined4 *)(plVar1 + 4) = 0;
  }
  return;
}


/* @0802039a usb_mark_disconnected OK */

void __stdcall_softfp usb_mark_disconnected(void)

{
  *(undefined4 *)(DAT_080204e8 + 0x1c) = 1;
  return;
}


/* @080203a2 usb_check_disconnect_latch OK */

int __stdcall_softfp usb_check_disconnect_latch(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_080204e8;
  iVar2 = app_read_connection_flag();
  if (iVar2 == 0) {
    *(undefined4 *)(iVar1 + 0x1c) = 1;
  }
  return *(int *)(iVar1 + 0x1c);
}


/* @080203b6 usb_set_report_pending OK */

void __stdcall_softfp usb_set_report_pending(void)

{
  *(undefined4 *)(DAT_080204e8 + 0x20) = 1;
  return;
}


/* @080203be usb_read_blocks OK */

void __stdcall_softfp usb_read_blocks(byte *data,uint block,ushort count)

{
  undefined2 in_register_0000002a;
  uint uVar1;
  
  uVar1 = 0;
  if (*(int *)(DAT_080204e8 + 0x18) == 1) {
    for (; (int)uVar1 < CONCAT22(in_register_0000002a,count); uVar1 = uVar1 + 1 & 0xffff) {
      usb_read_iso_sector(data + uVar1 * 0x800,block + uVar1);
    }
  }
  else {
    for (; (int)uVar1 < CONCAT22(in_register_0000002a,count); uVar1 = uVar1 + 1 & 0xffff) {
      usb_read_fat_sector(data + uVar1 * 0x200,block + uVar1);
    }
  }
  return;
}


/* @080203f8 usb_write_blocks OK */

void __stdcall_softfp usb_write_blocks(byte *data,uint block,ushort count)

{
  undefined2 in_register_0000002a;
  uint uVar1;
  
  if ((*(int *)(DAT_080204e8 + 0x18) != 1) && (*(int *)(DAT_080204e8 + 0x14) == 0)) {
    for (uVar1 = 0; (int)uVar1 < CONCAT22(in_register_0000002a,count); uVar1 = uVar1 + 1 & 0xffff) {
      usb_dispatch_config_sector(data + uVar1 * 0x200,block + uVar1);
    }
  }
  return;
}


/* @08020428 usb_render_autorun_or_url OK */

void __stdcall_softfp usb_render_autorun_or_url(byte *dst,int kind)

{
  int iVar1;
  byte *pbVar2;
  char *pcVar3;
  char *pcVar4;
  uint count;
  uint count_00;
  char *pcVar5;
  char *local_e8;
  char acStack_e0 [200];
  byte *local_18;
  
  local_18 = dst;
  mem_fill_aligned(acStack_e0,0xc2,0);
  iVar1 = DAT_080204f4;
  pcVar3 = string_find_substring((char *)(DAT_080204f4 + 0x38),s__autorun__080204fc);
  pcVar4 = string_find_substring((char *)(iVar1 + 0x38),s__internetshortcut__08020508);
  local_e8 = (char *)0x0;
  pcVar5 = (char *)(iVar1 + 0x137);
  if (kind == 0) {
    local_e8 = pcVar3;
    if (pcVar3 < pcVar4) {
      pcVar5 = pcVar4;
    }
  }
  else if (kind == 1) {
    local_e8 = pcVar4;
    if (pcVar4 < pcVar3) {
      pcVar5 = pcVar3;
    }
  }
  else {
    pcVar5 = (char *)0x0;
  }
  if ((local_e8 != (char *)0x0) && (pcVar5 != (char *)0x0)) {
    pcVar3 = string_find_substring(local_e8,s__PDF__0802051c);
    pbVar2 = local_18;
    if (pcVar3 == (char *)0x0) {
      mem_copy_bytes(local_18,local_e8,(int)pcVar5 - (int)local_e8);
    }
    else {
      count = (int)pcVar3 - (int)local_e8;
      mem_copy_bytes(local_18,local_e8,count);
      pbVar2[count] = 0x22;
      count_00 = pdf_format_filename(0,acStack_e0);
      mem_copy_bytes(pbVar2 + count + 1,acStack_e0,count_00);
      pbVar2[count + 1 + count_00] = 0x22;
      mem_copy_bytes(pbVar2 + count + 1 + count_00 + 1,pcVar3 + 5,
                     (uint)(pcVar5 + (-5 - (int)pcVar3)));
    }
  }
  return;
}


/* @08020524 usb_read_fat_sector OK */

void __stdcall_softfp usb_read_fat_sector(byte *buffer,uint lba)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  mem_fill_bytes(buffer,0x200,0);
  iVar1 = DAT_080207e4;
  if (lba == 0) {
    format_to_string(DAT_080207e0,s_Ready_0802061c);
    fat_build_mbr(buffer);
    return;
  }
  if (lba != 2) {
    if (lba < 2) {
      fat_build_boot_sector(buffer);
      return;
    }
    if (lba == 4) {
      fat_build_root_directory(buffer);
      return;
    }
    if (3 < lba) {
      if (0x23 < lba) {
        if (*(int *)(DAT_080207e4 + 0x30) == 1) {
          if (lba - 0x24 < 0xc) {
            fat_render_device_info(lba,(char *)buffer);
          }
          if (lba - 0x30 < 8) {
            fat_read_response_sector(lba,buffer);
          }
          uVar4 = 0x38;
        }
        else {
          uVar4 = 0x24;
          iVar2 = *(int *)(DAT_080207e4 + 0x28);
          if (iVar2 == 1) {
            uVar4 = 0x25;
          }
          iVar3 = *(int *)(DAT_080207e4 + 0x2c);
          if (iVar3 == 1) {
            uVar4 = uVar4 + 1;
          }
          if ((iVar2 == 1) && (iVar3 == 1)) {
            if (lba == 0x24) {
              usb_render_autorun_or_url(buffer,0);
            }
            if (lba == 0x25) {
              usb_render_autorun_or_url(buffer,1);
            }
          }
          else if (((iVar2 == 1) || (iVar3 == 1)) && (lba == 0x24)) {
            if (iVar2 == 1) {
              usb_render_autorun_or_url(buffer,0);
            }
            else {
              usb_render_autorun_or_url(buffer,1);
            }
          }
        }
        if ((uVar4 <= lba) && (lba < uVar4 + ((uint)(*(int *)(iVar1 + 0x24) + DAT_080207e8) >> 9)))
        {
          pdf_read_report_sector(lba - uVar4,buffer);
        }
      }
      return;
    }
  }
  fat_build_allocation_table(buffer);
  return;
}


/* @08020624 usb_dispatch_config_sector OK */

void __stdcall_softfp usb_dispatch_config_sector(byte *buffer,uint lba)

{
  if (0xb < lba - 0x24) {
    return;
  }
  config_parse(buffer,0x200);
  return;
}


/* @08020638 fat_build_mbr OK */

void __stdcall_softfp fat_build_mbr(byte *sector)

{
  sector[0x1c0] = 1;
  sector[0x1c2] = 1;
  sector[0x1c4] = 4;
  sector[0x1c5] = 4;
  sector[0x1c6] = 1;
  sector[0x1ca] = 0;
  sector[0x1cb] = 1;
  sector[0x1fe] = 0x55;
  sector[0x1ff] = 0xaa;
  return;
}


/* @08020662 fat_build_boot_sector OK */

void __stdcall_softfp fat_build_boot_sector(byte *sector)

{
  int iVar1;
  
  iVar1 = *DAT_080207ec + DAT_080207ec[5];
  mem_copy_bytes(sector,DAT_080207f0,0x3e);
  sector[0x13] = 0;
  sector[0x14] = 1;
  sector[0x27] = (byte)iVar1;
  sector[0x28] = (byte)((uint)iVar1 >> 8);
  sector[0x29] = (byte)((uint)iVar1 >> 0x10);
  sector[0x2a] = (byte)((uint)iVar1 >> 0x18);
  sector[0x1fe] = 0x55;
  sector[0x1ff] = 0xaa;
  return;
}


/* @080206ac fat_render_device_info OK */

void __stdcall_softfp fat_render_device_info(uint sector,char *dst)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 in_r3;
  longlong lVar6;
  byte *pbVar7;
  byte *local_1c;
  char *local_18;
  
  if (sector != 0x24) {
    return;
  }
  local_18 = dst;
  iVar2 = format_to_string(dst,s_Application_Program_s_080207f8,BYTE_ARRAY_080207f4,in_r3,dst);
  local_1c = BYTE_ARRAY_080207f4;
  iVar3 = format_to_string(local_18 + iVar2,s_UID___08X_08X_08X_s_08020810,DAT_080207ec[5],
                           DAT_080207ec[1],*DAT_080207ec);
  uVar4 = chip_revision_id();
  iVar5 = format_to_string(local_18 + iVar2 + iVar3,s_REVID___04X_s_08020824,uVar4,
                           BYTE_ARRAY_080207f4);
  iVar5 = iVar2 + iVar3 + iVar5;
  lVar6 = rtc_read_time((longlong *)0x0);
  iVar3 = format_to_string(local_18 + iVar5,s_UTC___u_s_08020834,(int)lVar6,BYTE_ARRAY_080207f4);
  iVar2 = DAT_080209e0;
  iVar5 = iVar5 + iVar3;
  local_1c = BYTE_ARRAY_080207f4;
  iVar3 = format_to_string(local_18 + iVar5,s_Firmware___s_compiled__s__s_s_08020840,DAT_080209e0,
                           DAT_080209e0 + 0x10,DAT_080209e0 + 0x20);
  iVar5 = iVar5 + iVar3;
  iVar3 = format_to_string(local_18 + iVar5,s_Compiler___d_s_08020860,DAT_080209e4,
                           BYTE_ARRAY_080207f4);
  iVar5 = iVar5 + iVar3;
  iVar3 = format_to_string(local_18 + iVar5,s_Hardware___s_s_08020870,iVar2 + 0x30,
                           BYTE_ARRAY_080207f4);
  iVar5 = iVar5 + iVar3;
  iVar3 = format_to_string(local_18 + iVar5,s_LNr___s_s_08020880,iVar2 + 0x40,BYTE_ARRAY_080207f4);
  puVar1 = DAT_080209e8;
  iVar5 = iVar5 + iVar3;
  iVar3 = format_to_string(local_18 + iVar5,s_Family___s__u_s_0802088c,iVar2 + 0xa0,DAT_080209e8[2],
                           BYTE_ARRAY_080207f4);
  iVar5 = iVar5 + iVar3;
  iVar2 = format_to_string(local_18 + iVar5,s_Type___s__u_s_0802089c,iVar2 + 0xb8,puVar1[8],
                           BYTE_ARRAY_080207f4);
  iVar5 = iVar5 + iVar2;
  pbVar7 = BYTE_ARRAY_080207f4;
  iVar2 = format_to_string(local_18 + iVar5,s_ID___04u_07u_s_080208ac,*puVar1,puVar1[1],
                           BYTE_ARRAY_080207f4);
  iVar5 = iVar5 + iVar2;
  iVar2 = device_info_lse_constant_one();
  device_info_lse_noop();
  local_1c = (byte *)CONCAT22(local_1c._2_2_,DAT_080208bc);
  if (iVar2 == 1) {
    format_to_string((char *)&local_1c,(char *)BYTE_ARRAY_080209ec);
  }
  iVar2 = format_to_string(local_18 + iVar5,s_LSE___s_s_080208c0,&local_1c,BYTE_ARRAY_080207f4,
                           pbVar7);
  format_to_string(local_18 + iVar5 + iVar2,s__s>__s_s_080208cc,BYTE_ARRAY_080207f4,DAT_080207e0,
                   BYTE_ARRAY_080207f4);
  return;
}


/* @080208d8 fat_read_response_sector OK */

void __stdcall_softfp fat_read_response_sector(uint sector,byte *dst)

{
  byte bVar1;
  uint uVar2;
  byte *data;
  uint uVar3;
  uint index;
  
  for (uVar3 = 0; uVar3 < 0x200; uVar3 = uVar3 + 1) {
    index = (sector - 0x30) * 0x200 + uVar3;
    uVar2 = usb_response_size();
    if (index < uVar2) {
      data = usb_response_data();
      bVar1 = read_byte_at_index(data,index);
      dst[uVar3] = bVar1;
    }
  }
  return;
}


/* @08020908 fat_build_allocation_table OK */

void __stdcall_softfp fat_build_allocation_table(byte *dst)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  ushort uVar8;
  
  iVar1 = DAT_08020bf8;
  iVar6 = 2;
  if (*(int *)(DAT_08020bf8 + 0x30) == 1) {
    mem_copy_bytes(dst,DAT_080209f0,0x21);
    iVar6 = 0x16;
  }
  else if ((*(int *)(DAT_08020bf8 + 0x28) == 1) && (*(int *)(DAT_08020bf8 + 0x2c) == 1)) {
    mem_copy_bytes(dst,BYTE_ARRAY_08020a00,6);
    iVar6 = 4;
  }
  else if ((*(int *)(DAT_08020bf8 + 0x28) == 1) || (*(int *)(DAT_08020bf8 + 0x2c) == 1)) {
    mem_copy_bytes(dst,BYTE_ARRAY_08020a00 + 8,5);
    iVar6 = 3;
  }
  else {
    mem_copy_bytes(dst,BYTE_ARRAY_08020a00 + 0x10,3);
  }
  if (*DAT_08020bfc != 2) {
    for (uVar3 = 0; uVar7 = (uint)(*(int *)(iVar1 + 0x24) + DAT_080209f8) >> 9, uVar3 < uVar7;
        uVar3 = uVar3 + 1 & 0xffff) {
      uVar5 = iVar6 + uVar3;
      uVar4 = uVar5 + ((uVar5 & 0xffff) >> 1) & 0xffff;
      uVar7 = uVar7 - 1;
      uVar2 = (ushort)(uVar5 + 1);
      if ((int)((uVar5 + 1) * -0x80000000) < 0) {
        uVar8 = (ushort)dst[uVar4 + 1] * 0x100 + (ushort)dst[uVar4] & 0xf000;
        if (uVar3 < uVar7) {
          uVar2 = uVar2 & 0xfff;
        }
        else {
          uVar2 = (ushort)DAT_080209fc;
        }
      }
      else {
        uVar8 = dst[uVar4] & 0xf;
        if (uVar3 < uVar7) {
          uVar2 = uVar2 * 0x10;
        }
        else {
          uVar2 = (ushort)DAT_080209f4;
        }
      }
      dst[uVar4] = (byte)uVar8 | (byte)uVar2;
      dst[uVar4 + 1] = (byte)(uVar8 >> 8) | (byte)(uVar2 >> 8);
    }
  }
  return;
}


/* @08020a14 fat_build_root_directory OK */

void __stdcall_softfp fat_build_root_directory(byte *sector)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  byte *pbVar6;
  int iVar7;
  ulonglong uVar8;
  byte abStack_f6 [18];
  undefined4 local_e4;
  byte local_e0 [204];
  
  mem_fill_aligned(local_e0 + 4,0xc2,0);
  local_e0[0] = 2;
  local_e0[1] = 0;
  local_e0[2] = 0;
  local_e0[3] = 0;
  mem_copy_bytes(sector,DAT_08020d7c,0x20);
  iVar7 = 0x20;
  if (*(int *)(DAT_08020bf8 + 0x30) == 1) {
    sector[6] = 0x20;
    sector[7] = 0x43;
    sector[8] = 0x4f;
    sector[9] = 0x4e;
    sector[10] = 0x46;
  }
  fat_stamp_entry(sector,1);
  if (*(int *)(DAT_08020bf8 + 0x30) == 1) {
    mem_copy_bytes(sector + 0x20,DAT_08020d80,0x20);
    sector[0x3a] = 2;
    sector[0x3b] = 0;
    fat_stamp_entry(sector + 0x20,0);
    sector[0x3c] = 0;
    sector[0x3d] = 0x18;
    sector[0x3e] = 0;
    sector[0x3f] = 0;
    mem_copy_bytes(sector + 0x40,DAT_08020d84,0x20);
    sector[0x5a] = 0xe;
    sector[0x5b] = 0;
    fat_stamp_entry(sector + 0x40,0);
    sector[0x5c] = 0;
    sector[0x5d] = 0x10;
    sector[0x5e] = 0;
    sector[0x5f] = 0;
    iVar7 = 0x60;
    local_e0[0] = 0x16;
    local_e0[1] = 0;
    local_e0[2] = 0;
    local_e0[3] = 0;
  }
  else {
    iVar4 = *(int *)(DAT_08020bf8 + 0x28);
    if ((iVar4 == 1) && (*(int *)(DAT_08020bf8 + 0x2c) == 1)) {
      mem_copy_bytes(sector + 0x20,DAT_08020e18,0x20);
      sector[0x3a] = 2;
      sector[0x3b] = 0;
      fat_stamp_entry(sector + 0x20,0);
      mem_copy_bytes(sector + 0x40,DAT_08020e1c,0x20);
      sector[0x5a] = 3;
      sector[0x5b] = 0;
      fat_stamp_entry(sector + 0x40,0);
      iVar7 = 0x60;
      local_e0[0] = 4;
      local_e0[1] = 0;
      local_e0[2] = 0;
      local_e0[3] = 0;
    }
    else if ((iVar4 == 1) || (*(int *)(DAT_08020bf8 + 0x2c) == 1)) {
      if (iVar4 == 1) {
        mem_copy_bytes(sector + 0x20,DAT_08020e18,0x20);
      }
      else {
        mem_copy_bytes(sector + 0x20,DAT_08020e1c,0x20);
      }
      sector[0x3a] = 2;
      sector[0x3b] = 0;
      fat_stamp_entry(sector + 0x20,0);
      iVar7 = 0x40;
      local_e0[0] = 3;
      local_e0[1] = 0;
      local_e0[2] = 0;
      local_e0[3] = 0;
    }
  }
  if (*DAT_08020bfc != 2) {
    uVar1 = pdf_format_filename(1,(char *)(local_e0 + 4));
    uVar1 = uVar1 & 0xff;
    if (0xc < uVar1) {
      uVar8 = unsigned_divmod(uVar1,0x1a);
      abStack_f6[0xe] = (byte)uVar8;
      uVar8 = unsigned_divmod(uVar1,0x1a);
      local_e4 = (uint)(uVar8 >> 0x21) & 0xff;
      pbVar6 = sector + iVar7;
      *pbVar6 = 0x40;
      if (local_e4 != 0) {
        *pbVar6 = abStack_f6[0xe] + 1 | 0x40;
        mem_fill_bytes(pbVar6 + 1,10,0xff);
        pbVar6[0xb] = 0xf;
        pbVar6[0xc] = 0;
        pbVar6[0xd] = 0x50;
        mem_fill_bytes(pbVar6 + 0xe,0xc,0xff);
        mem_fill_bytes(pbVar6 + 0x1a,2,0);
        mem_fill_bytes(pbVar6 + 0x1c,4,0xff);
        uVar5 = local_e4;
        for (uVar3 = 0; uVar3 < uVar5 + 1; uVar3 = uVar3 + 1) {
          iVar4 = iVar7 + uVar3 * 2;
          if (uVar3 < 5) {
            if (uVar3 == uVar5) {
              sector[iVar4 + 1] = 0;
              sector[iVar4 + 2] = 0;
            }
            else {
              local_e4 = uVar1 + (uVar3 - uVar5) * 2;
              sector[iVar4 + 1] = local_e0[local_e4 + 4];
              sector[iVar4 + 2] = local_e0[local_e4 + 5];
            }
          }
          else if (uVar3 < 0xb) {
            if (uVar3 == uVar5) {
              sector[iVar4 + 4] = 0;
              sector[iVar4 + 5] = 0;
            }
            else {
              local_e4 = uVar1 + (uVar3 - uVar5) * 2;
              sector[iVar4 + 4] = local_e0[local_e4 + 4];
              sector[iVar4 + 5] = local_e0[local_e4 + 5];
            }
          }
          else if (uVar3 == uVar5) {
            sector[iVar4 + 6] = 0;
            sector[iVar4 + 7] = 0;
          }
          else {
            local_e4 = uVar1 + (uVar3 - uVar5) * 2;
            sector[iVar4 + 6] = local_e0[local_e4 + 4];
            sector[iVar4 + 7] = local_e0[local_e4 + 5];
          }
        }
        iVar7 = iVar7 + 0x20;
      }
      for (uVar5 = (uint)abStack_f6[0xe]; uVar5 != 0; uVar5 = uVar5 - 1 & 0xff) {
        iVar4 = uVar5 * 0x1a;
        pbVar6 = sector + iVar7;
        *pbVar6 = (byte)uVar5 | *pbVar6;
        pbVar6[1] = abStack_f6[iVar4];
        pbVar6[2] = abStack_f6[iVar4 + 1];
        pbVar6[3] = abStack_f6[iVar4 + 2];
        pbVar6[4] = abStack_f6[iVar4 + 3];
        pbVar6[5] = abStack_f6[iVar4 + 4];
        pbVar6[6] = abStack_f6[iVar4 + 5];
        pbVar6[7] = abStack_f6[iVar4 + 6];
        pbVar6[8] = abStack_f6[iVar4 + 7];
        pbVar6[9] = abStack_f6[iVar4 + 8];
        pbVar6[10] = abStack_f6[iVar4 + 9];
        pbVar6[0xb] = 0xf;
        pbVar6[0xc] = 0;
        pbVar6[0xd] = 0x50;
        pbVar6[0xe] = abStack_f6[iVar4 + 10];
        pbVar6[0xf] = abStack_f6[iVar4 + 0xb];
        pbVar6[0x10] = abStack_f6[iVar4 + 0xc];
        pbVar6[0x11] = abStack_f6[iVar4 + 0xd];
        pbVar6[0x12] = abStack_f6[iVar4 + 0xe];
        pbVar6[0x13] = abStack_f6[iVar4 + 0xf];
        pbVar6[0x14] = abStack_f6[iVar4 + 0x10];
        pbVar6[0x15] = abStack_f6[iVar4 + 0x11];
        pbVar6[0x16] = *(byte *)((int)&local_e4 + iVar4);
        pbVar6[0x17] = *(byte *)((int)&local_e4 + iVar4 + 1);
        pbVar6[0x18] = *(byte *)((int)&local_e4 + iVar4 + 2);
        pbVar6[0x19] = *(byte *)((int)&local_e4 + iVar4 + 3);
        pbVar6[0x1a] = 0;
        pbVar6[0x1b] = 0;
        pbVar6[0x1c] = local_e0[iVar4];
        pbVar6[0x1d] = local_e0[iVar4 + 1];
        pbVar6[0x1e] = local_e0[iVar4 + 2];
        pbVar6[0x1f] = local_e0[iVar4 + 3];
        iVar7 = iVar7 + 0x20;
      }
    }
    pbVar6 = sector + iVar7;
    mem_copy_bytes(pbVar6,s_LIBERO_PDF__08020d88,0x20);
    if (0xc < uVar1) {
      pbVar6[6] = 0x7e;
      pbVar6[7] = 0x31;
    }
    fat_stamp_entry(pbVar6,0);
    pbVar6[0x1a] = (byte)local_e0._0_4_;
    pbVar6[0x1b] = SUB41(local_e0._0_4_,1);
    uVar2 = *(undefined4 *)(DAT_08021014 + 0x24);
    pbVar6[0x1c] = (byte)uVar2;
    pbVar6[0x1d] = (byte)((uint)uVar2 >> 8);
    pbVar6[0x1e] = (byte)((uint)uVar2 >> 0x10);
    pbVar6[0x1f] = (byte)((uint)uVar2 >> 0x18);
  }
  return;
}


/* @08020da8 fat_stamp_entry OK */

void __stdcall_softfp fat_stamp_entry(byte *entry,int mode)

{
  byte bVar1;
  byte bVar3;
  L434_TM *pLVar4;
  byte bVar6;
  int iVar5;
  uint uVar7;
  byte bVar2;
  
  pLVar4 = time_breakdown_utc(DAT_08021014);
  iVar5 = (pLVar4->min & 0x3fU) << 5;
  bVar2 = (byte)((uint)iVar5 >> 8) | (byte)(((pLVar4->hour & 0x1fU) << 0xb) >> 8);
  bVar1 = (byte)((uint)pLVar4->sec >> 1) & 0x1f | (byte)iVar5;
  if (pLVar4->year < 0x50) {
    bVar6 = 0;
  }
  else {
    bVar6 = (byte)((uint)((pLVar4->year + -0x50) * 0x200) >> 8);
  }
  uVar7 = (pLVar4->mon + 1) * 0x20 & 0x1e0;
  bVar6 = (byte)(uVar7 >> 8) | bVar6;
  bVar3 = (byte)pLVar4->mday & 0x1f | (byte)uVar7;
  entry[0x16] = bVar1;
  entry[0x17] = bVar2;
  entry[0x18] = bVar3;
  entry[0x19] = bVar6;
  if (mode == 0) {
    entry[0xe] = bVar1;
    entry[0xf] = bVar2;
    entry[0x10] = bVar3;
    entry[0x11] = bVar6;
  }
  return;
}


/* @08020e20 usb_read_iso_sector OK */

void __stdcall_softfp usb_read_iso_sector(byte *buffer,uint lba)

{
  mem_fill_bytes(buffer,0x800,0);
  switch(lba) {
  case 0x10:
    iso_build_primary_volume_descriptor(buffer);
    return;
  case 0x11:
    iso_build_supplementary_descriptor(buffer);
    return;
  case 0x12:
    iso_volume_descriptor_terminator(buffer);
    return;
  case 0x14:
    mem_copy_bytes(buffer,iso_directory_template,0xc);
    return;
  case 0x16:
    mem_copy_bytes(buffer,iso_directory_template + 0xc,0xc);
    return;
  case 0x18:
    mem_copy_bytes(buffer,iso_directory_template + 0x18,0xc);
    return;
  case 0x1a:
    mem_copy_bytes(buffer,iso_directory_template + 0x24,0xc);
    return;
  case 0x1c:
    iso_build_primary_root_directory(buffer);
    return;
  case 0x1d:
    iso_build_supplementary_root_directory(buffer);
    return;
  case 0x1e:
    usb_render_autorun_or_url(buffer,0);
    return;
  case 0x1f:
    usb_render_autorun_or_url(buffer,1);
    return;
  }
  if ((0x1f < lba) && (lba < ((uint)(*(int *)(DAT_08021014 + 0x24) + DAT_08021018) >> 0xb) + 0x20))
  {
    pdf_read_report_sector(lba - 0x20,buffer);
  }
  return;
}


/* @08020f10 iso_build_primary_volume_descriptor OK */

void __stdcall_softfp iso_build_primary_volume_descriptor(byte *sector)

{
  int iVar1;
  byte *pbVar2;
  
  mem_copy_bytes(sector,DAT_0802101c,0xc0);
  mem_fill_bytes(sector + 0xbe,DAT_0802126c,0x20);
  iso_recording_time7(sector + 0xae);
  mem_copy_bytes(sector + 0x1be,s_ELPRO_BUCHS_AG_08020f74,0xe);
  iso_volume_time17((char *)(sector + DAT_08021270));
  iso_volume_time17((char *)(sector + DAT_08021274));
  mem_fill_bytes(sector + DAT_08021278,0x10,0x30);
  iVar1 = DAT_0802127c;
  pbVar2 = sector + DAT_0802127c;
  *pbVar2 = 0;
  iso_volume_time17((char *)(sector + iVar1 + 1));
  pbVar2[0x12] = 1;
  pbVar2[0x13] = 0;
  return;
}


/* @08020f84 iso_build_supplementary_descriptor OK */

void __stdcall_softfp iso_build_supplementary_descriptor(byte *sector)

{
  void *pvVar1;
  uint uVar2;
  byte *pbVar3;
  
  pvVar1 = DAT_08021280;
  mem_copy_bytes(sector,DAT_08021280,0xc0);
  for (uVar2 = 0; uVar2 < 0x136; uVar2 = uVar2 + 1) {
    sector[uVar2 * 2 + 0xc1] = 0x20;
  }
  mem_fill_bytes(sector + DAT_08021284,0x200,0x20);
  iso_recording_time7(sector + 0xae);
  mem_copy_bytes(sector + 0x1be,BYTE_ARRAY_08021020,0x1d);
  mem_copy_bytes(sector + DAT_08021288,(void *)((int)pvVar1 + 0xc0),0x25);
  iso_volume_time17((char *)(sector + DAT_08021270));
  iso_volume_time17((char *)(sector + DAT_08021274));
  mem_fill_bytes(sector + DAT_08021278,0x10,0x30);
  pbVar3 = sector + DAT_0802127c;
  *pbVar3 = 0;
  iso_volume_time17((char *)(sector + 0x360));
  pbVar3[0x12] = 1;
  pbVar3[0x13] = 0;
  return;
}


/* @08021040 iso_volume_descriptor_terminator OK */

void __stdcall_softfp iso_volume_descriptor_terminator(byte *dst)

{
  mem_copy_bytes(dst,BYTE_ARRAY_0802104c,8);
  return;
}


/* @08021054 iso_build_primary_root_directory OK */

void __stdcall_softfp iso_build_primary_root_directory(byte *dst)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  void *pvVar4;
  uint uVar5;
  byte *pbVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  byte local_dc [200];
  
  mem_fill_aligned(local_dc,0xc2,0);
  pvVar4 = DAT_080213b8;
  mem_copy_bytes(dst,DAT_080213b8,0x8c);
  iso_recording_time7(dst + 0x12);
  iso_recording_time7(dst + 0x5a);
  iso_recording_time7(dst + 0x61);
  iso_recording_time7(dst + 0x68);
  mem_copy_bytes(dst + 0x8c,(void *)((int)pvVar4 + 0x8c),0x68);
  iso_recording_time7(dst + 0x9e);
  iso_recording_time7(dst + 0xdf);
  iso_recording_time7(dst + 0xe6);
  iso_recording_time7(dst + 0xed);
  iVar10 = DAT_080213bc;
  iVar9 = 0xf4;
  if ((*(int *)(DAT_080213bc + 0x28) == 1) && (*(int *)(DAT_080213bc + 0x2c) == 1)) {
    mem_copy_bytes(dst + 0xf4,(void *)((int)pvVar4 + 0xf4),0x84);
    iso_recording_time7(dst + 0x106);
    iso_recording_time7(dst + 0x163);
    iso_recording_time7(dst + 0x16a);
    iso_recording_time7(dst + 0x171);
    mem_copy_bytes(dst + 0x178,(void *)((int)pvVar4 + 0x178),0x84);
    iso_recording_time7(dst + 0x18a);
    iso_recording_time7(dst + 0x1e7);
    iso_recording_time7(dst + 0x1ee);
    iso_recording_time7(dst + 0x1f5);
    iVar9 = 0x1fc;
  }
  if ((*(int *)(iVar10 + 0x28) == 1) || (*(int *)(iVar10 + 0x2c) == 1)) {
    if (*(int *)(iVar10 + 0x28) == 1) {
      mem_copy_bytes(dst + iVar9,(void *)((int)pvVar4 + 0xf4),0x84);
    }
    else {
      mem_copy_bytes(dst + iVar9,(void *)((int)pvVar4 + 0x178),0x84);
    }
    iso_recording_time7(dst + 0x106);
    iso_recording_time7(dst + 0x163);
    iso_recording_time7(dst + 0x16a);
    iso_recording_time7(dst + 0x171);
    iVar9 = iVar9 + 0x84;
  }
  mem_copy_bytes(dst + iVar9,(void *)((int)pvVar4 + 0x1fc),0x34);
  if ((*(int *)(iVar10 + 0x28) == 1) && (*(int *)(iVar10 + 0x2c) == 1)) {
    iVar9 = 0x1fc;
  }
  else if ((*(int *)(iVar10 + 0x28) == 1) || (*(int *)(iVar10 + 0x2c) == 1)) {
    iVar9 = 0x178;
  }
  else {
    iVar9 = 0xf4;
  }
  uVar5 = pdf_format_filename(1,(char *)local_dc);
  pbVar6 = dst + iVar9;
  uVar7 = *(undefined4 *)(iVar10 + 0x24);
  pbVar6[10] = (byte)uVar7;
  bVar1 = (byte)((uint)uVar7 >> 8);
  pbVar6[0xb] = bVar1;
  bVar2 = (byte)((uint)uVar7 >> 0x10);
  pbVar6[0xc] = bVar2;
  bVar3 = (byte)((uint)uVar7 >> 0x18);
  pbVar6[0xd] = bVar3;
  pbVar6[0xe] = bVar3;
  pbVar6[0xf] = bVar2;
  pbVar6[0x10] = bVar1;
  pbVar6[0x11] = (byte)uVar7;
  iso_recording_time7(pbVar6 + 0x12);
  pbVar6[0x30] = (char)uVar5 + 5;
  for (uVar8 = 0; uVar8 < (uVar5 & 0xff); uVar8 = uVar8 + 2 & 0xff) {
    dst[iVar9 + 0x33 + uVar8] = local_dc[uVar8 + 1];
    (dst + iVar9 + 0x33 + uVar8)[1] = local_dc[uVar8];
  }
  iVar10 = iVar9 + 0x33 + (uVar5 & 0xff);
  mem_copy_bytes(dst + iVar10,(void *)((int)pvVar4 + 0x230),0x48);
  iso_recording_time7(dst + iVar10 + 0x31);
  iso_recording_time7(dst + iVar10 + 0x31 + 7);
  iso_recording_time7(dst + iVar10 + 0x3f);
  *pbVar6 = ((char)iVar10 + 'F') - (char)iVar9;
  return;
}


/* @0802128c iso_build_supplementary_root_directory OK */

void __stdcall_softfp iso_build_supplementary_root_directory(byte *dst)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  byte local_d8 [196];
  
  mem_fill_aligned(local_d8,0xc2,0);
  mem_copy_bytes(dst,DAT_080213c0,0x68);
  iso_recording_time7(dst + 0x12);
  iso_recording_time7(dst + 0x34);
  uVar5 = pdf_format_filename(1,(char *)local_d8);
  uVar7 = uVar5 & 0xff;
  dst[0x44] = (byte)uVar5 + 0x22;
  iVar4 = DAT_080213bc;
  uVar6 = *(undefined4 *)(DAT_080213bc + 0x24);
  dst[0x4e] = (byte)uVar6;
  bVar1 = (byte)((uint)uVar6 >> 8);
  dst[0x4f] = bVar1;
  bVar2 = (byte)((uint)uVar6 >> 0x10);
  dst[0x50] = bVar2;
  bVar3 = (byte)((uint)uVar6 >> 0x18);
  dst[0x51] = bVar3;
  dst[0x52] = bVar3;
  dst[0x53] = bVar2;
  dst[0x54] = bVar1;
  dst[0x55] = (byte)uVar6;
  iso_recording_time7(dst + 0x56);
  dst[100] = (byte)uVar5;
  for (uVar5 = 0; uVar5 < uVar7; uVar5 = uVar5 + 2 & 0xff) {
    dst[uVar5 + 0x65] = local_d8[uVar5 + 1];
    dst[uVar5 + 0x66] = local_d8[uVar5];
  }
  iVar8 = uVar7 + 0x65;
  dst[iVar8] = 0;
  if (*(int *)(iVar4 + 0x28) != 0) {
    mem_copy_bytes(dst + uVar7 + 0x66,DAT_080213c4,0x38);
    iso_recording_time7(dst + uVar7 + 0x78);
    iVar8 = uVar7 + 0x9d;
    dst[iVar8] = 0;
  }
  if (*(int *)(iVar4 + 0x2c) != 0) {
    mem_copy_bytes(dst + iVar8 + 1,DAT_080213c8,0x38);
    iso_recording_time7(dst + iVar8 + 0x13);
    (dst + iVar8 + 1)[0x37] = 0;
  }
  return;
}


/* @0802136a iso_recording_time7 OK */

void __stdcall_softfp iso_recording_time7(byte *dst)

{
  L434_TM *pLVar1;
  
  pLVar1 = time_breakdown_utc(DAT_080213bc);
  *dst = (byte)pLVar1->year;
  dst[1] = (char)pLVar1->mon + 1;
  dst[2] = (byte)pLVar1->mday;
  dst[3] = (byte)pLVar1->hour;
  dst[4] = (byte)pLVar1->min;
  dst[5] = (byte)pLVar1->sec;
  dst[6] = 0;
  return;
}


/* @08021394 iso_volume_time17 OK */

void __stdcall_softfp iso_volume_time17(char *dst)

{
  L434_TM *tm;
  
  tm = time_breakdown_utc(DAT_080213bc);
  time_strftime(dst,0xf,s__Y_m_d_H_M_S_080213cc,tm);
  dst[0xe] = '0';
  dst[0xf] = '0';
  dst[0x10] = '\0';
  return;
}


/* @080213dc format_engine WARN */

/* WARNING: Possible PIC construction at 0x08021a48: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08021ea8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08021ec8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08022002: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08021988: Changing call to branch */
/* WARNING: Possible PIC construction at 0x080218c4: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08021842: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x080218c4) */
/* WARNING: Removing unreachable block (ram,0x08021988) */
/* WARNING: Removing unreachable block (ram,0x08022002) */
/* WARNING: Removing unreachable block (ram,0x08021ec8) */
/* WARNING: Removing unreachable block (ram,0x08021ea8) */
/* WARNING: Removing unreachable block (ram,0x08021a48) */
/* WARNING: Removing unreachable block (ram,0x08021842) */

int __stdcall_softfp format_engine(void *emit,void *stream,char *format,void *arguments,int mode)

{
  code *pcVar1;
  char *pcVar2;
  byte *pbVar3;
  ushort uVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  int *piVar7;
  void *src;
  uint uVar8;
  undefined4 uVar9;
  uint uVar10;
  byte *pbVar11;
  double *pdVar12;
  int iVar13;
  byte bVar14;
  short sVar15;
  short sVar16;
  byte *pbVar17;
  int iVar18;
  uint *puVar19;
  short sVar20;
  int iVar21;
  int iVar22;
  double dVar23;
  double y;
  ulonglong uVar24;
  ulonglong uVar25;
  byte local_f0;
  byte bStack_ef;
  uint local_ec;
  uint uStack_e8;
  uint uStack_e4;
  void *local_e0;
  byte *local_dc;
  byte *local_d8;
  uint local_d4;
  uint local_d0;
  uint local_cc;
  int local_c8;
  int local_c4;
  uint local_c0;
  int local_bc;
  uint local_b8;
  int local_b4;
  ushort local_b0;
  byte bStack_ae;
  char cStack_ad;
  char cStack_a9;
  uint local_a8;
  int iStack_a4;
  undefined8 uStack_a0;
  byte local_98 [60];
  int iStack_5c;
  uint uStack_58;
  byte *local_54;
  byte bStack_50;
  byte abStack_4f [6];
  byte abStack_49 [33];
  uint uStack_28;
  uint uStack_24;
  code *local_20;
  byte *local_1c;
  int *local_18;
  
  cStack_ad = (char)mode;
  local_bc = 0;
  local_54 = abStack_4f;
  local_e0 = stream;
  pcVar1 = emit;
  local_1c = (byte *)format;
  local_18 = arguments;
  do {
    while( true ) {
      local_20 = pcVar1;
      if (*local_1c == 0) {
        return local_bc;
      }
      if (*local_1c == 0x25) break;
      local_e0 = (void *)(*local_20)(local_e0);
      if (local_e0 == (void *)0x0) {
        return -1;
      }
      local_bc = local_bc + 1;
      local_1c = local_1c + 1;
      pcVar1 = local_20;
    }
    local_d4 = 0;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0;
    local_c0 = 0;
    local_b0 = 0;
    local_a8 = 1;
    local_ec = 8;
    pbVar3 = local_1c;
LAB_08021448:
    pbVar17 = pbVar3 + 1;
    bVar14 = *pbVar17;
    if (bVar14 == 0x20) {
      uVar4 = 1;
LAB_08021446:
      local_b0 = uVar4 | local_b0;
      pbVar3 = pbVar17;
      goto LAB_08021448;
    }
    if (bVar14 == 0x23) {
      uVar4 = 8;
      goto LAB_08021446;
    }
    if (bVar14 == 0x2b) {
      local_b0 = local_b0 | 2;
      pbVar3 = pbVar17;
      goto LAB_08021448;
    }
    if (bVar14 == 0x2d) {
      uVar4 = 4;
      goto LAB_08021446;
    }
    if (bVar14 == 0x30) {
      uVar4 = 0x10;
      goto LAB_08021446;
    }
    if (bVar14 == 0x2a) {
      local_b4 = *(int *)*local_18;
      *local_18 = (int)((int *)*local_18 + 1);
      if (local_b4 < 0) {
        local_b4 = -local_b4;
        local_b0 = local_b0 | 4;
      }
      pbVar17 = pbVar3 + 2;
    }
    else {
      local_b4 = 0;
      for (; *pbVar17 - 0x30 < 10; pbVar17 = pbVar17 + 1) {
        if (local_b4 < (int)DWORD_0802162c) {
          local_b4 = local_b4 * 10 + (uint)*pbVar17 + -0x30;
        }
      }
    }
    if (*pbVar17 == 0x2e) {
      bVar14 = pbVar17[1];
      if (bVar14 == 0x2a) {
        local_b8 = *(uint *)*local_18;
        *local_18 = (int)((uint *)*local_18 + 1);
        pbVar17 = pbVar17 + 2;
      }
      else {
        if (bVar14 == 0x2d) {
          iVar18 = 0x2d;
          pbVar17 = pbVar17 + 2;
        }
        else {
          iVar18 = 0;
          pbVar17 = pbVar17 + 1;
        }
        local_b8 = 0;
        for (; *pbVar17 - 0x30 < 10; pbVar17 = pbVar17 + 1) {
          if ((iVar18 == 0) && ((int)local_b8 < (int)DWORD_0802162c)) {
            local_b8 = (local_b8 * 10 + (uint)*pbVar17) - 0x30;
          }
        }
      }
    }
    else {
      local_b8 = 0xffffffff;
    }
    bVar14 = *pbVar17;
    pcVar2 = string_find_char((char *)((int)&DWORD_08021624 + DWORD_08021624),(uint)bVar14);
    uVar8 = local_b8;
    if (pcVar2 == (char *)0x0) {
      bVar14 = 0;
    }
    else {
      pbVar17 = pbVar17 + 1;
    }
    bStack_ae = bVar14;
    if (bVar14 == 0x68) {
      if (*pbVar17 == 0x68) {
        bStack_ae = 0x62;
LAB_08021560:
        pbVar17 = pbVar17 + 1;
      }
    }
    else if ((bVar14 == 0x6c) && (*pbVar17 == 0x6c)) {
      bStack_ae = 0x71;
      goto LAB_08021560;
    }
    local_d8 = local_98;
    local_f0 = *pbVar17;
    local_1c = pbVar17 + 1;
    uVar10 = (uint)local_f0;
    if (uVar10 == 0x25) {
      local_98[0] = 0x25;
      local_d4 = local_a8;
      goto SUB_08022030;
    }
    if (uVar10 - 0x45 < 3) {
LAB_0802198a:
      pdVar12 = (double *)(*local_18 + 7U & 0xfffffff8);
      *local_18 = (int)pdVar12;
      uStack_e8 = *(uint *)pdVar12;
      uStack_e4 = *(uint *)((int)pdVar12 + 4);
      uStack_a0 = *pdVar12;
      *local_18 = (int)(pdVar12 + 1);
      if ((int)uStack_e4 < 0) {
        bVar14 = 0x2d;
LAB_080219c2:
        local_98[local_d4] = bVar14;
        local_d4 = local_d4 + 1;
      }
      else {
        if ((local_b0 & 2) != 0) {
          bVar14 = 0x2b;
          goto LAB_080219c2;
        }
        if ((int)((uint)local_b0 << 0x1f) < 0) {
          bVar14 = 0x20;
          goto LAB_080219c2;
        }
      }
      local_dc = local_98 + local_d4;
      if ((int)local_b8 < 0) {
        uVar8 = 6;
LAB_080219f6:
        local_b8 = uVar8;
      }
      else if ((local_b8 == 0) && (uVar8 = local_a8, (local_f0 | 0x20) == 0x67)) goto LAB_080219f6;
      iVar18 = (int)(uStack_e4 << 1) >> 0x15;
      if ((iVar18 == -1) && ((uStack_e4 & 0xfffff) != 0)) {
        if (uVar10 - 0x61 < 0x1a) {
          src = (void *)((int)&DWORD_08021b00 + DWORD_08021b00);
        }
        else {
          src = (void *)((int)&DWORD_08021b04 + DWORD_08021b04);
        }
      }
      else {
        if ((iVar18 != -1) || ((uStack_e4 & 0xfffff) != 0)) {
          uVar8 = DAT_08021c6c & uStack_e4;
          iVar18 = 0;
          if (uVar8 < 0x100000) {
            uStack_28 = 0;
            uStack_24 = uVar8 ^ uStack_e4;
          }
          else {
            uStack_24 = DWORD_08021c54 | DWORD_08021c50 & uStack_e4;
            uStack_28 = uStack_e8;
            uVar25 = signed_divmod(DWORD_08021c60 * (DAT_08021c58 + (uVar8 >> 0x14)),DWORD_08021c64)
            ;
            iVar18 = (int)uVar25;
          }
          dVar23 = uStack_a0;
          uStack_e8 = uStack_28;
          uStack_e4 = uStack_24;
          if (((DAT_08021c6c & uStack_24) == 0) && ((DAT_08021c68 & uStack_28) == 0)) {
            iVar18 = 0;
            pbVar17 = &bStack_50;
            iVar22 = 0;
          }
          else {
            uVar8 = 7 - iVar18;
            iStack_5c = iVar18;
            if (uVar8 == 0 || 7 < iVar18) {
              y = f64_scale_pow10((double)((ulonglong)DWORD_08021c70 << 0x20),-uVar8);
              dVar23 = f64_div(ABS(dVar23),y);
            }
            else {
              dVar23 = f64_scale_pow10(ABS(uStack_a0),uVar8);
            }
            bStack_ef = local_f0 | 0x20;
            if (bStack_ef == 0x66) {
              iVar18 = iStack_5c + 10;
            }
            else {
              iVar18 = 6;
            }
            iVar18 = local_b8 + iVar18;
            if (0x14 < iVar18) {
              iVar18 = 0x14;
            }
            bStack_50 = 0x30;
            pbVar3 = abStack_4f;
            while (0 < iVar18) {
              while( true ) {
                uStack_a0 = dVar23;
                iStack_a4 = iVar18;
                uVar8 = f64_trunc_u32_sat(uStack_a0);
                iVar18 = 4;
                pbVar17 = pbVar3 + 8;
                uStack_58 = uVar8;
                do {
                  pbVar3 = pbVar17;
                  uVar25 = unsigned_divmod(uVar8,10);
                  uVar24 = unsigned_divmod(uVar8,10);
                  pbVar3[-1] = (char)(uVar25 >> 0x20) + 0x30;
                  uVar25 = unsigned_divmod((uint)uVar24,10);
                  uVar24 = unsigned_divmod((uint)uVar24,10);
                  uVar8 = (uint)uVar24;
                  pbVar3[-2] = (char)(uVar25 >> 0x20) + 0x30;
                  iVar18 = iVar18 + -1;
                  pbVar17 = pbVar3 + -2;
                } while (iVar18 != 0);
                pbVar3 = pbVar3 + 6;
                iVar18 = iStack_a4 + -8;
                iStack_a4 = iVar18;
                dVar23 = uStack_a0;
                if (iVar18 < 1) break;
                dVar23 = u32_to_f64_entry(uStack_58);
                dVar23 = f64_sub(uStack_a0,dVar23);
                dVar23 = f64_mul(dVar23,(double)((ulonglong)DWORD_08021c74 << 0x20));
                iVar18 = iStack_a4;
              }
            }
            iVar13 = (int)pbVar3 - (int)local_54;
            iVar18 = iStack_5c;
            pbVar3 = &bStack_50;
            while (pbVar17 = pbVar3 + 1, *pbVar17 == 0x30) {
              iVar13 = iVar13 + -1;
              iVar18 = iVar18 + -1;
              pbVar3 = pbVar17;
            }
            if (bStack_ef == 0x66) {
              uVar8 = iVar18 + 1;
            }
            else {
              uVar8 = local_a8;
              if (bStack_ef != 0x65) {
                uVar8 = 0;
              }
            }
            iVar21 = local_b8 + uVar8;
            if (iVar13 < iVar21) {
              iVar21 = iVar13 + -1;
            }
            iVar22 = iVar21;
            if (-1 < iVar21) {
              if ((iVar21 < iVar13) && (0x34 < pbVar17[iVar21])) {
                bVar14 = 0x39;
              }
              else {
                bVar14 = 0x30;
              }
              for (pbVar11 = pbVar3 + iVar21; iVar21 = iVar21 + -1, *pbVar11 == bVar14;
                  pbVar11 = pbVar11 + -1) {
                iVar22 = iVar22 + -1;
              }
              if (bVar14 == 0x39) {
                pbVar17[iVar21] = pbVar17[iVar21] + 1;
              }
              if (iVar21 < 0) {
                iVar22 = iVar22 + 1;
                iVar18 = iVar18 + 1;
                pbVar17 = pbVar3;
              }
            }
          }
          bStack_ef = local_f0;
          sVar20 = (short)iVar22;
          if (sVar20 < 1) {
            sVar20 = (short)local_a8;
            pbVar17 = (byte *)((int)&DWORD_08021c4c + DWORD_08021c4c);
          }
          bVar14 = (byte)local_b0;
          sVar15 = (short)iVar18;
          uVar8 = local_b8;
          if ((local_f0 | 0x20) == 0x66) {
LAB_08021ca8:
            sVar15 = sVar15 + 1;
            if (sVar15 < 1) {
              local_dc[local_d0] = 0x30;
              if ((0 < (int)uVar8) || (uVar10 = local_d0 + 1, (bVar14 & local_ec) != 0)) {
                local_dc[local_d0 + 1] = 0x2e;
                uVar10 = local_d0 + 2;
              }
              local_d0 = uVar10;
              if ((int)uVar8 < -(int)sVar15) {
                sVar15 = -(short)uVar8;
              }
              local_c4 = -(int)sVar15;
              iVar18 = uVar8 + (int)sVar15;
              if (iVar18 < sVar20) {
                sVar20 = (short)iVar18;
              }
              uVar8 = (uint)sVar20;
              local_cc = uVar8;
              mem_copy_bytes(local_dc + local_d0,pbVar17,uVar8);
              local_c0 = iVar18 - uVar8;
            }
            else if (sVar20 < sVar15) {
              mem_copy_bytes(local_dc + local_d0,pbVar17,(int)sVar20);
              local_d0 = local_d0 + (int)sVar20;
              local_c4 = (int)sVar15 - (int)sVar20;
              local_c0 = uVar8;
              if ((0 < (int)uVar8) || (((byte)local_b0 & local_ec) != 0)) {
                local_dc[local_d0] = 0x2e;
                local_cc = local_cc + 1;
              }
            }
            else {
              mem_copy_bytes(local_dc + local_d0,pbVar17,(int)sVar15);
              iVar18 = local_d0 + (int)sVar15;
              if ((0 < (int)uVar8) || (local_d0 = iVar18, ((byte)local_b0 & local_ec) != 0)) {
                local_d0 = iVar18 + 1;
                local_dc[iVar18] = 0x2e;
              }
              sVar16 = sVar20 - sVar15;
              if ((int)uVar8 < (int)(short)(sVar20 - sVar15)) {
                sVar16 = (short)uVar8;
              }
              mem_copy_bytes(local_dc + local_d0,pbVar17 + sVar15,(int)sVar16);
              local_d0 = local_d0 + (int)sVar16;
              local_c4 = uVar8 - (int)sVar16;
            }
          }
          else {
            if ((local_f0 | 0x20) == 0x67) {
              if ((-5 < sVar15) && ((int)sVar15 < (int)local_b8)) {
                if (((bVar14 & local_ec) == 0) && ((int)sVar20 < (int)local_b8)) {
                  uVar8 = (int)sVar20;
                }
                uVar8 = uVar8 - (int)(short)(sVar15 + 1);
                if ((int)uVar8 < 0) {
                  uVar8 = 0;
                }
                goto LAB_08021ca8;
              }
              if (((int)sVar20 < (int)local_b8) && ((bVar14 & local_ec) == 0)) {
                uVar8 = (int)sVar20;
              }
              uVar8 = uVar8 - 1;
              if ((int)uVar8 < 0) {
                uVar8 = 0;
              }
              if (local_f0 == 0x67) {
                bStack_ef = 0x65;
              }
              else {
                bStack_ef = 0x45;
              }
            }
            uVar10 = local_d0 + 1;
            local_dc[local_d0] = *pbVar17;
            if ((0 < (int)uVar8) || ((bVar14 & local_ec) != 0)) {
              local_d0 = local_d0 + 2;
              local_dc[uVar10] = 0x2e;
              uVar10 = local_d0;
              if (0 < (int)uVar8) {
                sVar20 = sVar20 + -1;
                if ((int)uVar8 < (int)sVar20) {
                  sVar20 = (short)uVar8;
                }
                mem_copy_bytes(local_dc + local_d0,pbVar17 + 1,(int)sVar20);
                local_c4 = uVar8 - (int)sVar20;
                uVar10 = local_d0 + (int)sVar20;
              }
            }
            local_d0 = uVar10;
            pbVar3 = local_dc + local_d0;
            *pbVar3 = bStack_ef;
            if (sVar15 < 0) {
              pbVar3[1] = 0x2d;
              iVar18 = -(int)sVar15;
            }
            else {
              pbVar3[1] = 0x2b;
            }
            pbVar17 = pbVar3 + 2;
            iVar13 = 0;
            puVar19 = &local_a8;
            while (0 < (short)iVar18) {
              uVar25 = signed_divmod((int)(short)iVar18,10);
              *(char *)puVar19 = (char)(uVar25 >> 0x20);
              iVar13 = iVar13 + 1;
              puVar19 = (uint *)((int)puVar19 + 1);
              iVar18 = (int)uVar25;
            }
            if ((iVar13 < 2) && ((bStack_ef | 0x20) == 0x65)) {
              *pbVar17 = 0x30;
              pbVar17 = pbVar3 + 3;
            }
            if (iVar13 == 0) {
              *pbVar17 = 0x30;
              pbVar17 = pbVar17 + 1;
            }
            else {
              for (; 0 < iVar13; iVar13 = iVar13 + -1) {
                *pbVar17 = (&cStack_a9)[iVar13] + 0x30;
                pbVar17 = pbVar17 + 1;
              }
            }
            local_cc = (int)pbVar17 - (int)(local_dc + local_d0);
          }
          if (((byte)local_b0 & 0x14) == 0x10) {
            iVar18 = local_d4 + local_d0 + local_c4 + local_cc + local_c0;
            if (local_b4 <= iVar18) {
              iVar18 = func_0x08022030();
              return iVar18;
            }
            iVar18 = local_b4 - iVar18;
            goto LAB_08021ec6;
          }
          goto SUB_08022030;
        }
        if (uVar10 - 0x61 < 0x1a) {
          src = (void *)((int)&DWORD_08021b0c + DWORD_08021b0c);
        }
        else {
          src = (void *)((int)&DWORD_08021b08 + DWORD_08021b08);
        }
      }
      local_d0 = 3;
      mem_copy_bytes(local_dc,src,3);
    }
    else {
      if (uVar10 == 0x58) goto LAB_08021eca;
      if (uVar10 == 99) {
        local_d4 = local_a8;
        uVar9 = *(undefined4 *)*local_18;
        *local_18 = (int)((undefined4 *)*local_18 + 1);
        local_98[0] = (byte)uVar9;
        iVar18 = func_0x08022030();
        return iVar18;
      }
      if (uVar10 == 100) {
LAB_08021f66:
        if (bStack_ae == 0x62) {
          uVar9 = *(undefined4 *)*local_18;
          *local_18 = (int)((undefined4 *)*local_18 + 1);
          uStack_e8 = (uint)(char)uVar9;
LAB_08021fc4:
          uStack_e4 = (int)uStack_e8 >> 0x1f;
        }
        else {
          if (bStack_ae == 0x68) {
            uVar9 = *(undefined4 *)*local_18;
            *local_18 = (int)((undefined4 *)*local_18 + 1);
            uStack_e8 = (uint)(short)uVar9;
            goto LAB_08021fc4;
          }
          if ((bStack_ae != 0x6a) && ((bStack_ae == 0x6c || (bStack_ae != 0x71)))) {
            uStack_e8 = *(uint *)*local_18;
            *local_18 = (int)((uint *)*local_18 + 1);
            goto LAB_08021fc4;
          }
          puVar19 = (uint *)(*local_18 + 7U & 0xfffffff8);
          *local_18 = (int)puVar19;
          uStack_e8 = *puVar19;
          uStack_e4 = puVar19[1];
          *local_18 = (int)(puVar19 + 2);
        }
        if ((int)uStack_e4 < 0) {
          bVar14 = 0x2d;
LAB_08021fe8:
          local_98[local_d4] = bVar14;
          local_d4 = local_d4 + 1;
        }
        else {
          if ((local_b0 & 2) != 0) {
            bVar14 = 0x2b;
            goto LAB_08021fe8;
          }
          if ((int)((uint)local_b0 << 0x1f) < 0) {
            bVar14 = 0x20;
            goto LAB_08021fe8;
          }
        }
LAB_08021ff0:
        local_dc = local_98 + local_d4;
        format_integer((int *)&uStack_e8,(uint)local_f0);
      }
      else {
        if (uVar10 - 0x65 < 3) goto LAB_0802198a;
        if (uVar10 == 0x69) goto LAB_08021f66;
        if (uVar10 == 0x6e) {
          if (cStack_ad == '\0') {
            if (bStack_ae == 0x62) {
              puVar6 = *(undefined1 **)*local_18;
              *local_18 = (int)((undefined4 *)*local_18 + 1);
              if (puVar6 != (undefined1 *)0x0) {
                *puVar6 = (char)local_bc;
                iVar18 = func_0x08022030();
                return iVar18;
              }
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
            else if (bStack_ae == 0x68) {
              puVar5 = *(undefined2 **)*local_18;
              *local_18 = (int)((undefined4 *)*local_18 + 1);
              if (puVar5 != (undefined2 *)0x0) {
                *puVar5 = (short)local_bc;
                goto SUB_08022030;
              }
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
            else if (bStack_ae == 0x6a) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) {
LAB_08021936:
                *piVar7 = local_bc;
                piVar7[1] = local_bc >> 0x1f;
                iVar18 = func_0x08022030(local_bc,local_bc >> 0x1f,piVar7 + 2);
                return iVar18;
              }
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
            else if (bStack_ae == 0x6c) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_08021984;
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
            else if (bStack_ae == 0x71) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_08021936;
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
            else if (bStack_ae == 0x74) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_08021984;
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
            else if (bStack_ae == 0x7a) {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) goto LAB_08021984;
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
            else {
              piVar7 = *(int **)*local_18;
              *local_18 = (int)((int *)*local_18 + 1);
              if (piVar7 != (int *)0x0) {
LAB_08021984:
                *piVar7 = local_bc;
                goto SUB_08022030;
              }
              pcVar2 = (char *)((int)&DWORD_08021980 + DWORD_08021980);
            }
          }
          else {
            pcVar2 = (char *)((int)&DWORD_0802197c + DWORD_0802197c);
          }
LAB_08021614:
          iVar18 = constraint_report_range(pcVar2);
          if (iVar18 != -1) {
            return -1;
          }
          goto SUB_08022030;
        }
        if (uVar10 == 0x6f) {
LAB_08021eca:
          if (bStack_ae == 0x62) {
            uStack_e8 = *(uint *)*local_18;
            *local_18 = (int)((uint *)*local_18 + 1);
            uStack_e8 = uStack_e8 & 0xff;
LAB_08021f28:
            uStack_e4 = 0;
          }
          else {
            if (bStack_ae == 0x68) {
              uStack_e8 = *(uint *)*local_18;
              *local_18 = (int)((uint *)*local_18 + 1);
              uStack_e8 = uStack_e8 & 0xffff;
              goto LAB_08021f28;
            }
            if ((bStack_ae != 0x6a) && ((bStack_ae == 0x6c || (bStack_ae != 0x71)))) {
              uStack_e8 = *(uint *)*local_18;
              *local_18 = (int)((uint *)*local_18 + 1);
              goto LAB_08021f28;
            }
            puVar19 = (uint *)(*local_18 + 7U & 0xfffffff8);
            *local_18 = (int)puVar19;
            uStack_e8 = *puVar19;
            uStack_e4 = puVar19[1];
            *local_18 = (int)(puVar19 + 2);
          }
          if ((((byte)local_b0 & local_ec) != 0) &&
             (((uStack_e4 != 0 || (uStack_e8 != 0)) && ((local_f0 | 0x20) == 0x78)))) {
            local_98[local_d4] = 0x30;
            local_98[local_d4 + 1] = local_f0;
            local_d4 = local_d4 + 2;
          }
          goto LAB_08021ff0;
        }
        if (uVar10 != 0x70) {
          if (uVar10 == 0x73) {
            pbVar3 = *(byte **)*local_18;
            *local_18 = (int)((undefined4 *)*local_18 + 1);
            local_dc = pbVar3;
            if (pbVar3 == (byte *)0x0) {
              if (cStack_ad != '\0') {
                pcVar2 = (char *)((int)&DWORD_08021628 + DWORD_08021628);
                goto LAB_08021614;
              }
              local_dc = (byte *)((int)&DWORD_08021860 + DWORD_08021860);
            }
            else if ((int)local_b8 < 0) {
              local_d0 = string_length((char *)pbVar3);
            }
            else {
              pbVar17 = memchr_bytes(pbVar3,0,local_b8);
              local_d0 = uVar8;
              if (pbVar17 != (byte *)0x0) {
                local_d0 = (int)pbVar17 - (int)pbVar3;
              }
            }
          }
          else {
            if ((uVar10 == 0x75) || (uVar10 == 0x78)) goto LAB_08021eca;
            local_98[0] = 0x25;
            local_d4 = local_a8;
            if (local_f0 != 0) {
              local_98[1] = local_f0;
              local_d4 = 2;
            }
          }
          goto SUB_08022030;
        }
        uStack_e8 = *(uint *)*local_18;
        *local_18 = (int)((uint *)*local_18 + 1);
        uStack_e4 = 0;
        iVar18 = 0x3c;
        uVar8 = uStack_e8;
        if ((uStack_e8 != 0) || (local_b8 != 0)) {
          do {
            iVar18 = iVar18 + -1;
            uVar10 = (uVar8 & 0xf) + 0x30;
            bVar14 = (byte)uVar10;
            if (0x39 < uVar10) {
              bVar14 = (char)(uVar8 & 0xf) + 0x57;
            }
            local_d8[iVar18] = bVar14;
            uVar8 = uVar8 >> 4;
          } while ((uVar8 != 0) && (local_98 < local_d8 + iVar18));
        }
        local_d0 = 0x3c - iVar18;
        local_dc = local_d8 + iVar18;
        if ((int)local_d0 < (int)local_b8) {
          local_c8 = local_b8 - local_d0;
          local_b0 = (ushort)DWORD_08021afc & local_b0;
          goto SUB_08022030;
        }
        if (((-1 < (int)local_b8) || (((byte)local_b0 & 0x14) != 0x10)) ||
           (iVar18 = ((local_b4 - local_d4) - local_c8) - local_d0, iVar18 < 1)) goto SUB_08022030;
LAB_08021ec6:
        local_c8 = iVar18;
      }
    }
SUB_08022030:
    pcVar1 = local_20;
    iVar18 = (((((local_b4 - local_d4) - local_c8) - local_d0) - local_c4) - local_cc) - local_c0;
    local_ec = iVar18;
    if ((-1 < (int)((uint)(byte)local_b0 << 0x1d)) && (local_f0 = 0x20, 0 < iVar18)) {
      do {
        iVar13 = format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar13 != 0) {
          return -1;
        }
        iVar18 = iVar18 + -1;
      } while (iVar18 != 0);
      local_20 = pcVar1;
    }
    pcVar1 = local_20;
    pbVar3 = local_98;
    uVar8 = local_d4;
    if (local_d4 != 0) {
      do {
        iVar18 = format_emit_char(pcVar1,&uStack_e8,(uint)*pbVar3);
        if (iVar18 < 0) break;
        pbVar3 = pbVar3 + 1;
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
      if (iVar18 != 0) {
        return -1;
      }
    }
    local_f0 = 0x30;
    iVar18 = local_c8;
    local_20 = pcVar1;
    if (0 < local_c8) {
      do {
        iVar13 = format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar13 != 0) {
          return -1;
        }
        iVar18 = iVar18 + -1;
      } while (iVar18 != 0);
    }
    pbVar3 = local_dc;
    uVar8 = local_d0;
    local_20 = pcVar1;
    if (local_d0 != 0) {
      do {
        iVar18 = format_emit_char(pcVar1,&uStack_e8,(uint)*pbVar3);
        if (iVar18 < 0) break;
        uVar8 = uVar8 - 1;
        pbVar3 = pbVar3 + 1;
      } while (uVar8 != 0);
      if (iVar18 != 0) {
        return -1;
      }
    }
    local_f0 = 0x30;
    iVar18 = local_c4;
    local_20 = pcVar1;
    if (0 < local_c4) {
      do {
        iVar13 = format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar13 != 0) {
          return -1;
        }
        iVar18 = iVar18 + -1;
      } while (iVar18 != 0);
    }
    pbVar3 = local_dc + local_d0;
    uVar8 = local_cc;
    local_20 = pcVar1;
    if (local_cc != 0) {
      do {
        iVar18 = format_emit_char(pcVar1,&uStack_e8,(uint)*pbVar3);
        if (iVar18 < 0) break;
        pbVar3 = pbVar3 + 1;
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
      if (iVar18 != 0) {
        return -1;
      }
    }
    local_f0 = 0x30;
    uVar8 = local_c0;
    local_20 = pcVar1;
    if (0 < (int)local_c0) {
      do {
        iVar18 = format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar18 != 0) {
          return -1;
        }
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
    }
    if (((int)((uint)(byte)local_b0 << 0x1d) < 0) &&
       (local_f0 = 0x20, uVar8 = local_ec, local_20 = pcVar1, 0 < (int)local_ec)) {
      do {
        iVar18 = format_emit_span(pcVar1,&uStack_e8,(char *)&local_f0,1);
        if (iVar18 != 0) {
          return -1;
        }
        uVar8 = uVar8 + -1;
      } while (uVar8 != 0);
    }
  } while( true );
}


/* @0802208a format_integer OK */

void __stdcall_softfp format_integer(int *state,int spec)

{
  char cVar1;
  int extraout_r2;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  ulonglong dividend;
  int local_20;
  int iStack_1c;
  char local_18;
  
  iVar2 = state[4];
  if (spec == 0x6f) {
    iVar5 = 8;
  }
  else if ((spec | 0x20U) == 0x78) {
    iVar5 = 0x10;
  }
  else {
    iVar5 = 10;
  }
  iVar3 = 0x3c;
  local_20 = *state;
  iStack_1c = state[1];
  local_18 = (char)spec;
  if (((local_18 == 'd') || (local_18 == 'i')) && (iStack_1c < 0)) {
    bVar6 = local_20 != 0;
    local_20 = -local_20;
    iStack_1c = -(uint)bVar6 - iStack_1c;
  }
  if (((iStack_1c == 0) && (local_20 == 0)) && (state[0xc] == 0)) {
    if ((iVar5 != 8) || (-1 < (int)((uint)*(byte *)(state + 0xe) << 0x1c))) goto LAB_08022166;
    iVar3 = 0x3b;
  }
  else {
    dividend = CONCAT44(iStack_1c,local_20);
    do {
      iVar4 = iVar3;
      iVar3 = iVar4 + -1;
      u64_divmod(dividend,(longlong)iVar5);
      cVar1 = (char)(extraout_r2 + 0x30U);
      if (0x39 < (extraout_r2 + 0x30U & 0xff)) {
        cVar1 = cVar1 + local_18 + -0x51;
      }
      *(char *)(iVar2 + iVar3) = cVar1;
      dividend = u64_divmod(dividend,(longlong)iVar5);
    } while ((dividend != 0) && ((uint)state[3] < (uint)(iVar2 + iVar3)));
    if ((iVar5 != 8) ||
       ((-1 < (int)((uint)*(byte *)(state + 0xe) << 0x1c) || (*(char *)(iVar2 + iVar3) == '0'))))
    goto LAB_08022166;
    iVar3 = iVar4 + -2;
  }
  *(undefined1 *)(iVar2 + iVar3) = 0x30;
LAB_08022166:
  iVar5 = 0x3c - iVar3;
  state[6] = iVar5;
  state[3] = iVar2 + iVar3;
  iVar2 = state[0xc];
  if (iVar5 < iVar2) {
    state[8] = iVar2 - iVar5;
    *(ushort *)(state + 0xe) = (ushort)DAT_080221f0 & *(ushort *)(state + 0xe);
  }
  else if (((iVar2 < 0) && ((*(byte *)(state + 0xe) & 0x14) == 0x10)) &&
          (iVar5 = ((state[0xd] - state[5]) - state[8]) - iVar5, 0 < iVar5)) {
    state[8] = iVar5;
  }
  return;
}


/* @080221aa f64_scale_pow10 OK */

double __stdcall_softfp f64_scale_pow10(double value,uint exponent)

{
  double y;
  undefined4 local_18;
  
  y = (double)((ulonglong)DAT_080221f4 << 0x20);
  local_18 = exponent;
  while (local_18 != 0) {
    if ((int)(local_18 << 0x1f) < 0) {
      value = f64_mul(value,y);
    }
    local_18 = (int)local_18 >> 1;
    y = f64_mul(y,y);
  }
  return value;
}


/* @080221f8 format_emit_char OK */

int __stdcall_softfp format_emit_char(void *callback,void *state,int ch)

{
  int iVar1;
  
  iVar1 = (*callback)(*(undefined4 *)((int)state + 8),ch);
  *(int *)((int)state + 8) = iVar1;
  if (iVar1 != 0) {
    *(int *)((int)state + 0x2c) = *(int *)((int)state + 0x2c) + 1;
    return 0;
  }
  return -1;
}


/* @0802221a format_emit_span OK */

int __stdcall_softfp format_emit_span(void *callback,void *state,char *src,uint length)

{
  int iVar1;
  
  while( true ) {
    if (length == 0) {
      return 0;
    }
    iVar1 = (*callback)(*(undefined4 *)((int)state + 8),*src);
    *(int *)((int)state + 8) = iVar1;
    if (iVar1 == 0) break;
    *(int *)((int)state + 0x2c) = *(int *)((int)state + 0x2c) + 1;
    src = src + 1;
    length = length - 1;
  }
  return -1;
}


/* @08022250 div32_zero_hook OK */

void __stdcall_softfp div32_zero_hook(void)

{
  return;
}


/* @08022252 app_EXTI2_3_trap WARN */

void __stdcall_softfp app_EXTI2_3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08022254 mul64_low OK */

ulonglong __stdcall_softfp mul64_low(ulonglong x,ulonglong y)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar2 = (uint)x >> 0x10;
  uVar5 = (uint)y >> 0x10;
  uVar6 = (ushort)x * uVar5;
  uVar3 = (ushort)y * uVar2;
  uVar4 = uVar3 + uVar6;
  uVar7 = uVar4 * 0x10000;
  uVar1 = (uint)(ushort)y * (uint)(ushort)x;
  return CONCAT44((uVar4 >> 0x10) + (uint)CARRY4(uVar3,uVar6) * 0x10000 +
                  (uint)x * (int)(y >> 0x20) + (uint)y * (int)(x >> 0x20) + uVar5 * uVar2 +
                  (uint)CARRY4(uVar1,uVar7),uVar1 + uVar7);
}


/* @08022286 time_breakdown_utc OK */

L434_TM * __stdcall_softfp time_breakdown_utc(longlong *seconds)

{
  L434_TM *pLVar1;
  
  pLVar1 = time_breakdown_core((L434_TM *)0x0,*seconds,0);
  return pLVar1;
}


/* @08022296 app_EXTI4_15_trap WARN */

void __stdcall_softfp app_EXTI4_15_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08022298 time_compose_seconds OK */

longlong __stdcall_softfp time_compose_seconds(L434_TM *tm)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int dividend;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  int local_24;
  
  iVar5 = tm->mon;
  uVar9 = signed_divmod(iVar5,0xc);
  iVar1 = (int)uVar9;
  iVar5 = iVar5 + iVar1 * -0xc;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xc;
    iVar1 = iVar1 + -1;
  }
  iVar2 = DAT_080223a4;
  iVar3 = DAT_080223a8;
  if (iVar1 < 0) {
    if (tm->year < -0x80000000 - iVar1) goto LAB_0802238e;
  }
  else if ((0 < iVar1) && (DAT_080223bc - iVar1 < tm->year)) goto LAB_0802238e;
  iVar1 = tm->year + iVar1;
  iVar5 = calendar_day_offset(iVar1,iVar5);
  uVar6 = DAT_080223ac;
  iVar2 = tm->min;
  iVar3 = tm->hour;
  dividend = tm->sec;
  iVar4 = tm->mday;
  uVar9 = signed_divmod(iVar3,0x18);
  uVar10 = signed_divmod(iVar2,0x5a0);
  uVar11 = signed_divmod(dividend,uVar6);
  uVar9 = mul64_low((longlong)
                    (iVar5 + iVar1 * 0x16d + iVar4 + (int)uVar9 + (int)uVar10 + (int)uVar11 +
                    DAT_080223b0),(ulonglong)uVar6);
  uVar10 = signed_divmod(iVar3,0x18);
  uVar11 = signed_divmod(iVar2,0x5a0);
  uVar12 = signed_divmod(dividend,uVar6);
  uVar6 = (int)(uVar10 >> 0x20) * 0xe10 + (int)(uVar11 >> 0x20) * 0x3c + (int)(uVar12 >> 0x20);
  local_24 = (int)(uVar9 >> 0x20);
  uVar7 = uVar6 + (uint)uVar9;
  iVar1 = ((int)uVar6 >> 0x1f) + local_24 + (uint)CARRY4(uVar6,(uint)uVar9);
  time_breakdown_core(tm,CONCAT44(iVar1,uVar7),tm->isdst);
  if (0 < tm->isdst) {
    bVar8 = CARRY4(DAT_080223b4,uVar7);
    uVar7 = DAT_080223b4 + uVar7;
    iVar1 = DAT_080223b8 + iVar1 + (uint)bVar8;
  }
  uVar6 = time_local_offset_zero();
  iVar2 = uVar7 - uVar6;
  iVar3 = (iVar1 - ((int)uVar6 >> 0x1f)) - (uint)(uVar7 < uVar6);
LAB_0802238e:
  return CONCAT44(iVar3,iVar2);
}


/* @080223c0 format_decimal_checked OK */

int __stdcall_softfp format_decimal_checked(double value,char *dst,uint capacity,uint digits)

{
  bool bVar1;
  double *pdVar2;
  int iVar3;
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  int iVar4;
  int iVar5;
  bool bVar6;
  bool bVar7;
  double dVar8;
  ulonglong uVar9;
  uint local_30;
  char acStack_20 [12];
  
  iVar4 = -1;
  if (digits < 10) {
    local_30 = digits;
  }
  else {
    local_30 = 9;
  }
  bVar1 = false;
  memset_bytes(acStack_20,0,0xc);
  *dst = '\0';
  if ((digits + 6 & 0xff) <= capacity) {
    iVar4 = local_30 * 8;
    pdVar2 = (double *)(DAT_080225d0 + iVar4);
    iVar5 = *(int *)((int)pdVar2 + 4);
    dVar8 = *pdVar2;
    bVar6 = false;
    bVar7 = (int)((ulonglong)value >> 0x20) == 0;
    f64_reverse_compare_flags(-*pdVar2,value);
    if (bVar6 && !bVar7) {
      bVar7 = iVar5 == 0;
      f64_reverse_compare_flags(value,dVar8);
      if (bVar6 && !bVar7) {
        iVar5 = 0;
      }
      else {
        dVar8 = f64_mul(*(double *)(DAT_080225d4 + iVar4 + 0x18),value);
        dVar8 = f64_add(dVar8,(double)((ulonglong)DAT_080225dc << 0x20));
        iVar5 = f64_trunc_i32_sat(dVar8);
        uVar9 = signed_divmod(iVar5,100);
        uVar9 = signed_divmod((int)uVar9 + 5,10);
        iVar5 = (int)uVar9;
      }
    }
    else {
      bVar1 = true;
      dVar8 = f64_mul(*(double *)(DAT_080225d4 + iVar4 + 0x18),
                      (double)CONCAT44(extraout_r3,extraout_r2));
      dVar8 = f64_add(dVar8,(double)((ulonglong)DAT_080225d8 << 0x20));
      iVar5 = f64_trunc_i32_sat(dVar8);
      uVar9 = signed_divmod(iVar5,100);
      uVar9 = signed_divmod((int)uVar9 + -5,10);
      iVar5 = (int)uVar9;
    }
    iVar4 = f64_trunc_i32_sat(*(double *)(DAT_080225d4 + iVar4));
    uVar9 = signed_divmod(iVar5,iVar4);
    iVar3 = (int)uVar9;
    iVar5 = iVar5 - iVar3 * iVar4;
    if (iVar5 < 0) {
      iVar5 = -iVar5;
    }
    if ((iVar3 == 0) && (bVar1)) {
      if (local_30 == 0) {
        iVar4 = format_to_string(dst,(char *)BYTE_ARRAY_080225e0);
      }
      else {
        format_to_string(acStack_20,s____d___0_ud_08022520,local_30);
        iVar4 = format_to_string(dst,acStack_20,0,iVar5);
      }
    }
    else if (local_30 == 0) {
      iVar4 = format_to_string(dst,(char *)BYTE_ARRAY_080225ec,iVar3);
    }
    else {
      format_to_string(acStack_20,s___d___0_ud_0802252c,local_30);
      iVar4 = format_to_string(dst,acStack_20,iVar3,iVar5);
    }
  }
  return iVar4;
}


/* @08022538 kelvin_to_fahrenheit OK */

double __stdcall_softfp kelvin_to_fahrenheit(int mode,double kelvin)

{
  double dVar1;
  
  dVar1 = kelvin_to_celsius(mode,kelvin);
  dVar1 = f64_mul(dVar1,(double)CONCAT44(DAT_080225e8,DAT_080225e4));
  dVar1 = f64_add(dVar1,(double)((ulonglong)DAT_08022610 << 0x20));
  return dVar1;
}


/* @08022550 kelvin_to_celsius OK */

double __stdcall_softfp kelvin_to_celsius(int mode,double kelvin)

{
  double dVar1;
  
  dVar1 = kelvin_offset_for_mode(mode);
  dVar1 = f64_sub(kelvin,dVar1);
  return dVar1;
}


/* @08022568 ntc_resistance_to_kelvin OK */

double __stdcall_softfp ntc_resistance_to_kelvin(double ohms,double *coeff)

{
  int extraout_r0;
  int iVar1;
  undefined4 extraout_r1;
  undefined4 uVar2;
  int extraout_r2;
  undefined4 extraout_r3;
  char in_CY;
  double dVar3;
  double dVar4;
  double dVar5;
  
  f64_compare_flags(ohms,(double)CONCAT44(DAT_0802260c,DAT_08022608));
  iVar1 = extraout_r0;
  uVar2 = extraout_r1;
  if (in_CY == '\0') {
    iVar1 = extraout_r2 + -1;
    uVar2 = extraout_r3;
  }
  dVar3 = f64_ln((double)CONCAT44(uVar2,iVar1));
  dVar4 = f64_mul(coeff[1],dVar3);
  dVar4 = f64_add(dVar4,*coeff);
  dVar5 = f64_mul(coeff[2],dVar3);
  dVar5 = f64_mul(dVar5,dVar3);
  dVar3 = f64_mul(dVar5,dVar3);
  dVar3 = f64_add(dVar3,dVar4);
  dVar3 = f64_div((double)((ulonglong)DAT_08022614 << 0x20),dVar3);
  return dVar3;
}


/* @080225f0 kelvin_offset_for_mode OK */

double __stdcall_softfp kelvin_offset_for_mode(int mode)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_08022618;
  iVar2 = DAT_0802261c;
  if (mode - 1U < 5) {
    uVar1 = DAT_08022618 >> 1;
    iVar2 = DAT_0802261c + 0xcd;
  }
  return (double)CONCAT44(iVar2,uVar1);
}


/* @08022620 time_strftime OK */

uint __stdcall_softfp time_strftime(char *dst,uint capacity,char *format,L434_TM *tm)

{
  int *locale;
  uint uVar1;
  
  locale = time_get_locale();
  uVar1 = time_strftime_locale(dst,capacity,format,tm,locale);
  return uVar1;
}


/* @0802263e app_TSC_trap WARN */

void __stdcall_softfp app_TSC_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08022640 rtc_read_time OK */

longlong __stdcall_softfp rtc_read_time(longlong *seconds_out)

{
  longlong lVar1;
  L434_TM LStack_40;
  
  mem_fill_aligned(&LStack_40,0x2c,0);
  rtc_decode_calendar(&LStack_40);
  irq_guard_enter();
  lVar1 = time_compose_seconds(&LStack_40);
  irq_guard_leave();
  if (seconds_out != (longlong *)0x0) {
    *seconds_out = lVar1;
  }
  return lVar1;
}


/* @08022676 rtc_poll_calendar_change OK */

int __stdcall_softfp rtc_poll_calendar_change(void)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  puVar1 = DAT_080229b4;
  iVar2 = 0;
  uVar3 = DAT_08022968 & DAT_080228f0[1];
  if (((DAT_08022964 & *DAT_080228f0) != *DAT_080229b4) || (uVar3 != DAT_080229b4[1])) {
    *DAT_080229b4 = DAT_08022964 & *DAT_080228f0;
    puVar1[1] = uVar3;
    iVar2 = 1;
  }
  return iVar2;
}


/* @080226a0 rtc_decode_calendar OK */

void __stdcall_softfp rtc_decode_calendar(L434_TM *tm)

{
  uint *puVar1;
  uint uVar2;
  ulonglong uVar3;
  
  puVar1 = DAT_080228f0;
  uVar2 = DAT_08022964 & *DAT_080228f0;
  tm->sec = (uVar2 & 0xf) + (uVar2 >> 4 & 7) * 10;
  tm->min = (uVar2 >> 8 & 0xf) + (uVar2 >> 0xc & 7) * 10;
  tm->hour = (uVar2 >> 0x10 & 0xf) + (uVar2 >> 0x14 & 3) * 10;
  uVar2 = DAT_08022968 & puVar1[1];
  tm->mday = (uVar2 & 0xf) + (uVar2 >> 4 & 3) * 10;
  tm->mon = (uVar2 >> 8 & 0xf) + ((int)(uVar2 << 0x13) >> 0x1f) * -10 + -1;
  tm->year = (uVar2 >> 0x10 & 0xf) + (uVar2 >> 0x14 & 0xf) * 10 + 100;
  uVar3 = unsigned_divmod(uVar2 >> 0xd & 7,7);
  tm->wday = (int)(uVar3 >> 0x20);
  tm->yday = 0;
  tm->isdst = 0;
  return;
}


/* @0802273c rtc_init_and_check_time OK */

void __stdcall_softfp rtc_init_and_check_time(void)

{
  uint *puVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  longlong lVar6;
  
  puVar1 = DAT_080229b8;
  *DAT_080229b8 = *DAT_080229b8 | 0x10000000;
  iVar3 = app_power_enable_backup_access();
  if (iVar3 == 1) {
    puVar1[6] = puVar1[6] | 0x40000;
    puVar2 = DAT_080229bc;
    DAT_080229bc[7] = 0xca;
    puVar2[7] = 0x53;
    if ((puVar2[1] & 0x40) == 0) {
      puVar2[1] = 0xffffffff;
      uVar4 = get_tick_count();
      do {
        if ((puVar2[1] & 0x40) != 0) goto LAB_080227b8;
        uVar5 = get_tick_count();
      } while (uVar5 - uVar4 < DAT_080229c0);
      puVar2[7] = 0xff;
      uVar4 = diagnostic_get_count(0xd5);
      if (uVar4 < 10) {
        diagnostic_record(0xd5,0xb4);
        return;
      }
    }
    else {
LAB_080227b8:
      *puVar2 = 0;
      puVar2[2] = DAT_080229c4;
      puVar2[1] = puVar2[1] & 0xffffff7f;
      puVar2[0x11] = 0;
      puVar2[7] = 0xff;
      uVar5 = *(uint *)(DAT_080229cc + *DAT_080229d0 * 0x180 + 0x104);
      uVar4 = DAT_080229c8;
      if (DAT_080229c8 < uVar5) {
        uVar4 = uVar5;
      }
      rtc_wait_for_register_sync();
      lVar6 = rtc_read_time((longlong *)0x0);
      if ((lVar6 < 0x100000000) && ((lVar6 < 0 || ((uint)lVar6 < uVar4)))) {
        rtc_set_from_epoch(uVar4);
      }
    }
  }
  else {
    uVar4 = diagnostic_get_count(0xd5);
    if (uVar4 < 10) {
      diagnostic_record(0xd5,0x98);
      return;
    }
  }
  return;
}


/* @08022808 rtc_set_from_epoch OK */

void __stdcall_softfp rtc_set_from_epoch(uint seconds)

{
  uint *puVar1;
  L434_TM *pLVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint local_28 [3];
  uint local_1c;
  uint local_18;
  
  local_28[1] = 0;
  local_28[0] = seconds;
  irq_guard_enter();
  pLVar2 = time_breakdown_utc((longlong *)local_28);
  uVar10 = pLVar2->sec;
  local_18 = pLVar2->min;
  local_1c = pLVar2->hour;
  local_28[2] = pLVar2->mday;
  iVar7 = pLVar2->mon;
  iVar8 = pLVar2->year;
  iVar9 = pLVar2->wday;
  irq_guard_leave();
  uVar3 = decimal_to_packed_bcd(iVar8 - 100);
  uVar4 = decimal_to_packed_bcd(iVar7 + 1);
  local_28[2] = decimal_to_packed_bcd(local_28[2]);
  local_28[2] = local_28[2] | uVar4 << 8 | uVar3 << 0x10;
  if (iVar9 == 0) {
    local_28[2] = local_28[2] | 0xe000;
  }
  else {
    local_28[2] = iVar9 << 0xd | local_28[2];
  }
  uVar3 = decimal_to_bcd(local_1c & 0xff);
  uVar4 = decimal_to_bcd(local_18 & 0xff);
  uVar10 = decimal_to_bcd(uVar10 & 0xff);
  puVar1 = DAT_080228f0;
  DAT_080228f0[9] = 0xca;
  puVar1[9] = 0x53;
  if ((puVar1[3] & 0x40) == 0) {
    puVar1[3] = 0xffffffff;
    uVar5 = get_tick_count();
    do {
      if ((puVar1[3] & 0x40) != 0) goto LAB_080228d2;
      uVar6 = get_tick_count();
    } while (uVar6 - uVar5 < DAT_080229c0);
    puVar1[9] = 0xff;
    uVar3 = diagnostic_get_count(0xd5);
    if (uVar3 < 10) {
      diagnostic_record(0xd5,0x110);
    }
  }
  else {
LAB_080228d2:
    puVar1[1] = DAT_08022968 & local_28[2];
    *puVar1 = DAT_08022964 & (uVar10 | uVar4 << 8 | uVar3 << 0x10);
    puVar1[3] = puVar1[3] & 0xffffff7f;
    rtc_wait_for_register_sync();
  }
  return;
}


/* @080228f4 decimal_to_packed_bcd OK */

uint __stdcall_softfp decimal_to_packed_bcd(uint decimal)

{
  int iVar1;
  
  iVar1 = 0;
  for (; 9 < decimal; decimal = decimal - 10) {
    iVar1 = iVar1 + 1;
  }
  return decimal | iVar1 << 4;
}


/* @08022906 rtc_reconfigure_after_event_40 OK */

void __stdcall_softfp rtc_reconfigure_after_event_40(void)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = DAT_080229d4;
  DAT_080229d4[6] = 0xca;
  puVar1[6] = 0x53;
  if ((*puVar1 & 0x40) == 0) {
    *puVar1 = 0xffffffff;
    uVar2 = get_tick_count();
    do {
      if ((*puVar1 & 0x40) != 0) goto LAB_08022952;
      uVar3 = get_tick_count();
    } while (uVar3 - uVar2 < DAT_080229c0);
    puVar1[6] = 0xff;
    uVar2 = diagnostic_get_count(0xd5);
    if (uVar2 < 10) {
      diagnostic_record(0xd5,0x154);
      return;
    }
  }
  else {
LAB_08022952:
    puVar1[1] = DAT_080229d8;
    *puVar1 = *puVar1 & 0xffffff7f;
    puVar1[6] = 0xff;
  }
  return;
}


/* @0802296c rtc_wait_for_register_sync OK */

void __stdcall_softfp rtc_wait_for_register_sync(void)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = DAT_080229d4;
  DAT_080229d4[6] = 0xca;
  puVar1[6] = 0x53;
  *puVar1 = *puVar1 & 0xffffff5f;
  uVar2 = get_tick_count();
  do {
    if ((int)(*puVar1 << 0x1a) < 0) goto LAB_080229ac;
    uVar3 = get_tick_count();
  } while (uVar3 - uVar2 < DAT_080229c0);
  uVar2 = diagnostic_get_count(0xd5);
  if (uVar2 < 10) {
    diagnostic_record(0xd5,0x17d);
  }
LAB_080229ac:
  puVar1[6] = 0xff;
  return;
}


/* @080229dc app_core_set_exception_priority OK */

void __stdcall_softfp app_core_set_exception_priority(int irq,uint priority)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = (irq & 3U) << 3;
  uVar3 = ~(0xff << iVar4);
  uVar2 = ((priority & 3) << 6) << iVar4;
  if (irq < 0) {
    puVar1 = (uint *)(DAT_08022c2c + ((irq & 0xfU) - 8 & 0xfffffffc));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  else {
    puVar1 = (uint *)(DAT_08022d40 + (irq & 0xfffffffcU));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  return;
}


/* @08022a22 event_init_hardware_and_flags OK */

void __stdcall_softfp event_init_hardware_and_flags(void)

{
  undefined1 *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  uint uVar7;
  
  puVar1 = DAT_08022c30;
  *DAT_08022c30 = 0;
  puVar1[1] = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  *(undefined4 *)(puVar1 + 0xc) = 0;
  uVar7 = *DAT_08022d2c;
  uVar6 = *DAT_08022c34;
  if (uVar7 < *DAT_08022c34) {
    uVar6 = uVar7;
  }
  *(uint *)(puVar1 + 0x10) = uVar7 - uVar6;
  *(undefined4 *)(puVar1 + 0x14) = *(undefined4 *)(puVar1 + 0x10);
  *(undefined4 *)(puVar1 + 0x18) = *(undefined4 *)(puVar1 + 0x10);
  *DAT_08022d44 = *DAT_08022d44 & 0xffffff1f | 0x20;
  uVar6 = DAT_08022d4c;
  puVar2 = DAT_08022d48;
  DAT_08022d48[1] = DAT_08022d48[1] & DAT_08022d4c;
  puVar2[3] = uVar6 & puVar2[3];
  puVar2[2] = puVar2[2] | 0x10000;
  puVar2[5] = 0x10000;
  *puVar2 = *puVar2 | 0x10000;
  app_power_enable_voltage_detector();
  app_hal_set_priority(1,3);
  app_hal_enable_irq(1);
  uVar6 = DAT_08022d50;
  puVar2[1] = puVar2[1] & DAT_08022d50;
  puVar2[3] = uVar6 & puVar2[3];
  puVar2[2] = puVar2[2] | 0x20000;
  puVar2[5] = 0x20000;
  *puVar2 = *puVar2 | 0x20000;
  app_rcc_enable_lse_css();
  puVar3 = DAT_08022d54;
  *DAT_08022d54 = *DAT_08022d54 | 0x80;
  uVar6 = DAT_08022d58;
  puVar2[1] = puVar2[1] & DAT_08022d58;
  puVar2[3] = uVar6 & puVar2[3];
  puVar2[2] = puVar2[2] | 0x80000;
  puVar2[5] = 0x80000;
  *puVar2 = *puVar2 | 0x80000;
  uVar6 = DAT_08022d5c;
  puVar2[1] = puVar2[1] & DAT_08022d5c;
  puVar2[3] = uVar6 & puVar2[3];
  puVar2[2] = puVar2[2] | 0x100000;
  puVar2[5] = 0x100000;
  *puVar2 = *puVar2 | 0x100000;
  app_hal_set_priority(2,3);
  app_hal_enable_irq(2);
  puVar4 = DAT_08022d60;
  *DAT_08022d60 = *DAT_08022d60 & 0xfffffff0;
  *puVar4 = *puVar4 | 5;
  *puVar2 = *puVar2 & 0xfffffffe;
  puVar2[1] = puVar2[1] & 0xfffffffe;
  puVar2[3] = puVar2[3] & 0xfffffffe;
  puVar2[2] = puVar2[2] | 1;
  puVar2[5] = 1;
  app_hal_set_priority(5,3);
  app_hal_enable_irq(5);
  puVar3[10] = puVar3[10] | 0x80000000;
  puVar5 = DAT_08022e44;
  DAT_08022e44[3] = 0;
  puVar5[1] = 2;
  puVar5[2] = 0xe00;
  app_hal_set_priority(0xd,3);
  app_hal_enable_irq(0xd);
  *puVar5 = 2;
  puVar4[4] = DAT_08022e48;
  puVar4[5] = DAT_08022e4c;
  uVar6 = DAT_08022ec8;
  *puVar2 = *puVar2 & DAT_08022ec8;
  puVar2[1] = uVar6 & puVar2[1];
  puVar2[3] = puVar2[3] | 0x200000;
  puVar2[2] = puVar2[2] | 0x200000;
  puVar2[5] = 0x200000;
  app_hal_set_priority(0xc,1);
  app_hal_enable_irq(0xc);
  return;
}


/* @08022bb0 app_power_enable_backup_access OK */

int __stdcall_softfp app_power_enable_backup_access(void)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = DAT_08022d44;
  if ((*DAT_08022d44 & 0x100) == 0) {
    *DAT_08022d44 = *DAT_08022d44 | 0x100;
    uVar2 = get_tick_count();
    while ((*puVar1 & 0x100) == 0) {
      uVar3 = get_tick_count();
      if (100 < uVar3 - uVar2) {
        uVar2 = diagnostic_get_count(0xd3);
        if (uVar2 < 10) {
          diagnostic_record(0xd3,0xe0);
        }
        return 0;
      }
    }
  }
  return 1;
}


/* @08022bf4 app_systick_init_1ms OK */

int __stdcall_softfp app_systick_init_1ms(uint priority)

{
  undefined4 *puVar1;
  uint uVar2;
  ulonglong uVar3;
  
  uVar3 = unsigned_divmod(*DAT_08022f04,1000);
  puVar1 = DAT_08022f28;
  uVar2 = (int)uVar3 - 1;
  if (0xffffff < uVar2) {
    return 1;
  }
  DAT_08022f28[1] = uVar2;
  app_core_set_exception_priority(-1,priority);
  puVar1[2] = 0;
  *puVar1 = 7;
  return 0;
}


/* @08022c38 app_clock_setup OK */

void __stdcall_softfp app_clock_setup(void)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  L434_Clock local_88;
  L434_PeriphClock local_74;
  L434_Osc local_4c;
  
  mem_fill_aligned(&local_4c,0x38,0);
  mem_fill_aligned(&local_74,0x28,0);
  mem_fill_aligned(&local_88,0x14,0);
  puVar1 = DAT_08022f2c;
  DAT_08022f2c[8] = DAT_08022f2c[8] | 0x10000000;
  puVar1[7] = puVar1[7] | 1;
  iVar2 = app_power_enable_backup_access();
  if (iVar2 == 1) {
    if ((int)(puVar1[0xe] << 0x11) < 0) {
      puVar1[0xe] = DAT_08022f30 & puVar1[0xe];
      puVar1[0xe] = DAT_08022f34 & puVar1[0xe];
      app_rcc_disable_lse_css_and_irq();
      *puVar1 = 0x80;
      puVar1[0xe] = puVar1[0xe] | 0x80000;
      puVar1[0xe] = DAT_08022d58 & puVar1[0xe];
    }
    local_4c.mask = 0x1c;
    local_4c.msi = 1;
    local_4c.msi_trim = 0;
    local_4c.msi_range = 0x8000;
    local_4c.pll_state = 1;
    puVar1[0xe] = puVar1[0xe] | 0x1800;
    local_4c.lse = (uint)puVar1 >> 0x16;
    local_4c.lsi = 1;
    app_rcc_config_oscillators(&local_4c);
    local_88.mask = 1;
    local_88.sysclk_source = 0;
    local_88.ahb_div = 0;
    local_88.apb1_div = 0;
    local_88.apb2_div = 0;
    app_rcc_config_clocks(&local_88,0);
    *DAT_08022d44 = *DAT_08022d44 | 0x1800;
    local_74.mask = 0x8e0;
    local_74.usb = 0x4000000;
    if ((int)(puVar1[0xe] << 0x16) < 0) {
      local_74.rtc = 0x10000;
      local_74.lcd = 0x10000;
      local_74.lptim1 = 0xc0000;
    }
    else {
      local_74.rtc = 0x20000;
      local_74.lcd = 0x20000;
      local_74.lptim1 = 0x40000;
    }
    app_rcc_config_peripheral_clocks(&local_74);
  }
  else {
    uVar3 = diagnostic_get_count(0xd3);
    if (uVar3 < 10) {
      diagnostic_record(0xd3,0x12f);
    }
  }
  return;
}


/* @08022d30 app_read_connection_flag OK */

int __stdcall_softfp app_read_connection_flag(void)

{
  return (uint)(*DAT_08023078 << 1 < 0);
}


/* @08022d64 usb_start_session_if_connected OK */

void __stdcall_softfp usb_start_session_if_connected(int option)

{
  int iVar1;
  int iVar2;
  L434_CrsConfig local_80;
  L434_Clock local_68;
  L434_Osc local_54;
  int local_18;
  
  local_18 = option;
  mem_fill_aligned(&local_54,0x38,0);
  mem_fill_aligned(&local_68,0x14,0);
  mem_fill_aligned(&local_80,0x18,0);
  iVar1 = DAT_08023048;
  if ((*(int *)(DAT_08023048 + 8) == 0) && (iVar2 = app_read_connection_flag(), iVar2 == 1)) {
    disableIRQinterrupts();
    app_usb_drive_ph1_low();
    *DAT_0802304c = *DAT_0802304c | 0x10000000;
    *DAT_08023050 = (uint)DAT_08023050 >> 0x13 | DAT_0802307c & *DAT_08023050;
    local_54.mask = 0x22;
    local_54.hsi = 1;
    local_54.hsi_trim = 0x10;
    local_54.hsi48 = 1;
    local_54.pll_state = 2;
    local_54.pll_source = 0;
    local_54.pll_mul = 0x40000;
    local_54.pll_div = 0x400000;
    app_rcc_config_oscillators(&local_54);
    local_68.mask = 1;
    local_68.sysclk_source = 3;
    local_68.ahb_div = 0;
    local_68.apb1_div = 0;
    local_68.apb2_div = 0;
    app_rcc_config_clocks(&local_68,1);
    *DAT_0802304c = *DAT_0802304c | 0x8000000;
    local_80.prescaler = 0;
    local_80.source = 0x20000000;
    local_80.polarity = 0;
    local_80.reload = DAT_08023118;
    local_80.error_limit = 0x22;
    local_80.calibration = 0x20;
    app_crs_config_sync(&local_80);
    enableIRQinterrupts();
    iVar2 = app_read_connection_flag();
    if (iVar2 == 1) {
      device_record_refresh_usb_fields();
    }
    if (local_18 == 1) {
      state_restore_from_eeprom();
      stats_replay_log_since_checkpoint();
    }
    disableIRQinterrupts();
    usb_select_media();
    app_usb_start_device_stack();
    *(undefined4 *)(iVar1 + 8) = 1;
    enableIRQinterrupts();
  }
  return;
}


/* @08022e50 usb_shutdown_active_session OK */

void __stdcall_softfp usb_shutdown_active_session(void)

{
  int iVar1;
  uint *puVar2;
  L434_Clock local_60;
  L434_Osc local_4c;
  
  mem_fill_aligned(&local_4c,0x38,0);
  mem_fill_aligned(&local_60,0x14,0);
  iVar1 = DAT_08023048;
  if (*(int *)(DAT_08023048 + 8) == 1) {
    usb_mark_disconnected();
    app_usb_deinit_and_reset();
    local_60.mask = 1;
    local_60.sysclk_source = 0;
    local_60.ahb_div = 0;
    local_60.apb1_div = 0;
    local_60.apb2_div = 0;
    app_rcc_config_clocks(&local_60,0);
    puVar2 = DAT_0802304c;
    *DAT_0802304c = *DAT_0802304c | 0x10000000;
    *DAT_08023050 = *DAT_08023050 | 0x1800;
    app_usb_drive_ph1_high();
    local_4c.mask = 0x22;
    local_4c.hsi = 0;
    local_4c.hsi48 = 0;
    local_4c.pll_state = 1;
    app_rcc_config_oscillators(&local_4c);
    *puVar2 = DAT_080231b4 & *puVar2;
    *(undefined4 *)(iVar1 + 8) = 0;
  }
  return;
}


/* @08022ecc event_handle_usb_connection_change OK */

void __stdcall_softfp event_handle_usb_connection_change(void)

{
  byte *pbVar1;
  int iVar2;
  
  pbVar1 = DAT_08023048;
  if ((*(int *)(DAT_08023048 + 0xc) == 0) && (iVar2 = app_read_connection_flag(), iVar2 == 1)) {
    *pbVar1 = pbVar1[1] & 0x10 | *pbVar1;
    return;
  }
  pbVar1[0xc] = 0;
  pbVar1[0xd] = 0;
  pbVar1[0xe] = 0;
  pbVar1[0xf] = 0;
  *pbVar1 = pbVar1[1] & 0x20 | *pbVar1;
  usb_shutdown_active_session();
  return;
}


/* @08022f08 usb_shutdown_if_disconnected OK */

void __stdcall_softfp usb_shutdown_if_disconnected(void)

{
  int iVar1;
  
  disableIRQinterrupts();
  if (((*DAT_08023048 & 0x20) != 0) || (iVar1 = app_read_connection_flag(), iVar1 == 0)) {
    usb_shutdown_active_session();
  }
  enableIRQinterrupts();
  return;
}


/* @08022f38 event_configure_mask OK */

void __stdcall_softfp event_configure_mask(uint mask)

{
  byte *pbVar1;
  uint *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  
  puVar2 = DAT_080231b8;
  pbVar1 = DAT_08023048;
  disableIRQinterrupts();
  uVar6 = DAT_08023048[1] ^ mask;
  if ((uVar6 & 3) != 0) {
    if ((mask & 3) == 0) {
      *DAT_080231b8 = *DAT_080231b8 & 0xfffffffe;
      puVar2[5] = 1;
      puVar3 = DAT_080231bc;
      *DAT_080231bc = 2;
      puVar3[3] = 0;
    }
    if ((pbVar1[1] & 3) == 0) {
      puVar2[5] = 1;
      puVar2[3] = puVar2[3] & 0xfffffffe;
      puVar2[2] = puVar2[2] | 1;
      *puVar2 = *puVar2 | 1;
    }
  }
  if ((uVar6 & 0x30) != 0) {
    if ((mask & 0x30) == 0) {
      *puVar2 = DAT_08023204 & *puVar2;
      puVar2[5] = 0x200000;
    }
    else {
      puVar2[5] = 0x200000;
      *puVar2 = *puVar2 | 0x200000;
    }
  }
  puVar5 = DAT_080232b4;
  uVar4 = DAT_08023220;
  if (((uVar6 & 8) != 0) && ((mask & 8) != 0)) {
    *DAT_080232b4 = *DAT_080232b4 & DAT_08023220;
    puVar5[1] = uVar4 & puVar5[1];
    puVar2[5] = 0x20000;
  }
  *pbVar1 = *pbVar1 & (byte)mask;
  pbVar1[1] = (byte)mask;
  enableIRQinterrupts();
  return;
}


/* @08022fd6 event_test_and_clear OK */

int __stdcall_softfp event_test_and_clear(uint mask)

{
  bool bVar1;
  
  disableIRQinterrupts();
  bVar1 = (*DAT_080232b8 & mask) != 0;
  if (bVar1) {
    *DAT_080232b8 = *DAT_080232b8 & ~(byte)mask;
  }
  enableIRQinterrupts();
  return (uint)bVar1;
}


/* @08022ff0 irq_guard_enter OK */

void __stdcall_softfp irq_guard_enter(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08023224;
  disableIRQinterrupts();
  if (DAT_08023224[1] == 0) {
    *DAT_08023224 = *DAT_08023228;
    *DAT_080232bc = DAT_0802322c;
  }
  puVar1[1] = puVar1[1] + 1;
  enableIRQinterrupts();
  return;
}


/* @08023010 irq_guard_leave OK */

void __stdcall_softfp irq_guard_leave(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  puVar1 = DAT_08023224;
  disableIRQinterrupts();
  DAT_08023224[1] = DAT_08023224[1] + -1;
  if (puVar1[1] == 0) {
    *DAT_08023228 = *puVar1;
  }
  enableIRQinterrupts();
  if ((int)puVar1[1] < 0) {
    puVar1[1] = 0;
    uVar2 = diagnostic_get_count(0xe);
    if (uVar2 < 10) {
      diagnostic_record(0xe,DAT_080232c0);
    }
  }
  return;
}


/* @08023054 fatal_error_loop OK */

void __stdcall_softfp fatal_error_loop(void)

{
  undefined4 *puVar1;
  
  diagnostic_display_first_error();
  lcd_request_update();
  puVar1 = DAT_080231b8;
  disableIRQinterrupts();
  *DAT_080231b8 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[5] = DAT_080232c4;
  do {
    power_enter_deep_sleep(1,1);
  } while( true );
}


/* @08023080 event_disable_mask_bits OK */

void __stdcall_softfp event_disable_mask_bits(uint mask)

{
  event_configure_mask((uint)*(byte *)(DAT_080232b8 + 1) & ~mask);
  return;
}


/* @08023090 event_handle_button_edge OK */

void __stdcall_softfp event_handle_button_edge(void)

{
  undefined4 *puVar1;
  uint *puVar2;
  
  puVar2 = DAT_080232c8;
  puVar1 = DAT_080231bc;
  if ((*DAT_080232c8 & 1) == 0) {
    *DAT_080232b8 = DAT_080232b8[1] & 1 | *DAT_080232b8;
    puVar1[3] = 0;
    *puVar1 = 2;
    puVar2[1] = puVar2[1] & 0xfffffffe;
    *puVar2 = *puVar2 | 1;
  }
  else {
    DAT_080232c8[1] = DAT_080232c8[1] | 1;
    *puVar2 = *puVar2 & 0xfffffffe;
    puVar1[3] = 0;
    *puVar1 = 2;
    puVar1[3] = 1;
    puVar1[5] = DAT_080232cc;
    puVar1[3] = puVar1[3] | 2;
  }
  return;
}


/* @080230e4 event_handle_button_timeout OK */

void __stdcall_softfp event_handle_button_timeout(void)

{
  uint *puVar1;
  
  puVar1 = DAT_080232d0;
  if ((*DAT_080232d0 & 2) == 0) {
    return;
  }
  *DAT_080232b8 = DAT_080232b8[1] & 2 | *DAT_080232b8;
  puVar1[4] = 0;
  puVar1[1] = 2;
  puVar1 = DAT_080232c8;
  DAT_080232c8[1] = DAT_080232c8[1] & 0xfffffffe;
  *puVar1 = *puVar1 | 1;
  return;
}


/* @0802311c rtc_handle_periodic_wakeup OK */

void __stdcall_softfp rtc_handle_periodic_wakeup(void)

{
  byte *pbVar1;
  uint *puVar2;
  
  puVar2 = DAT_080233a8;
  if ((int)(*DAT_080233a8 << 0x15) < 0) {
    *DAT_080233a8 = DAT_080233ac & *DAT_080233a8;
    pbVar1 = DAT_080232b8;
    *DAT_080232b8 = DAT_080232b8[1] & 4 | *DAT_080232b8;
    *(uint *)(pbVar1 + 0x10) = *(int *)(pbVar1 + 0x10) + (puVar2[2] & 0xffff) + 1;
  }
  return;
}


/* @08023148 rtc_handle_alarms OK */

void __stdcall_softfp rtc_handle_alarms(void)

{
  uint *puVar1;
  byte *pbVar2;
  longlong lVar3;
  
  puVar1 = DAT_080232b4;
  if ((int)(DAT_080232b4[1] << 0x17) < 0) {
    lVar3 = rtc_read_time((longlong *)0x0);
    pbVar2 = DAT_080232b8;
    if ((-1 < lVar3) && ((0xffffffff < lVar3 || (*(uint *)(DAT_080232b8 + 4) <= (uint)lVar3)))) {
      puVar1[7] = 0xca;
      puVar1[7] = 0x53;
      *puVar1 = DAT_08023418 & *puVar1;
      puVar1[7] = 0xff;
      *pbVar2 = pbVar2[1] & 8 | *pbVar2;
    }
    puVar1[1] = DAT_08023220 & puVar1[1];
  }
  if ((int)(puVar1[1] << 0x16) < 0) {
    puVar1[7] = 0xca;
    puVar1[7] = 0x53;
    *puVar1 = DAT_0802342c & *puVar1;
    puVar1[1] = DAT_08023430 & puVar1[1];
    puVar1[7] = 0xff;
  }
  return;
}


/* @080231c0 event_post_fault_40 OK */

void __stdcall_softfp event_post_fault_40(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08023434;
  DAT_08023434[0xe] = DAT_08023438 & DAT_08023434[0xe] | 0x20000;
  puVar1[0xd] = DAT_0802343c & puVar1[0xd] | 0x40000;
  puVar1[0xe] = DAT_08023220 & puVar1[0xe];
  puVar1[0xe] = DAT_080233ac & puVar1[0xe];
  app_rcc_disable_lse_css_and_irq();
  *puVar1 = 0x80;
  *DAT_080234f4 = *DAT_080234f4 | 0x40;
  return;
}


/* @08023208 app_pvd_empty_callback OK */

void __stdcall_softfp app_pvd_empty_callback(void)

{
  return;
}


/* @0802320a event_read_flags OK */

uint __stdcall_softfp event_read_flags(void)

{
  return (uint)*DAT_080234f4;
}


/* @08023210 event_enable_mask_bits OK */

void __stdcall_softfp event_enable_mask_bits(uint mask)

{
  event_configure_mask(*(byte *)(DAT_080234f4 + 1) | mask);
  return;
}


/* @08023230 rtc_configure_wakeup OK */

void __stdcall_softfp rtc_configure_wakeup(uint period)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  puVar1 = DAT_080232b4;
  if (period == 0) {
    period = 1;
  }
  DAT_080232b4[7] = 0xca;
  puVar1[7] = 0x53;
  uVar4 = DAT_080233ac;
  *puVar1 = *puVar1 & DAT_080233ac;
  uVar2 = get_tick_count();
  do {
    if ((puVar1[1] & 4) != 0) {
      puVar1[3] = period - 1;
      *puVar1 = *puVar1 & 0xfffffff8;
      *puVar1 = *puVar1 | 4;
      puVar1[1] = uVar4 & puVar1[1];
      *DAT_08023500 = 0x100000;
      *puVar1 = (uint)puVar1 >> 0x10 | *puVar1;
      *puVar1 = (uint)puVar1 >> 0x14 | *puVar1;
      puVar1[7] = 0xff;
      return;
    }
    uVar3 = get_tick_count();
  } while (uVar3 - uVar2 < DAT_080234f8);
  puVar1[7] = 0xff;
  uVar4 = diagnostic_get_count(0xd3);
  if (9 < uVar4) {
    return;
  }
  diagnostic_record(0xd3,DAT_080234fc);
  return;
}


/* @080232d4 rtc_schedule_alarm_after_seconds OK */

void __stdcall_softfp rtc_schedule_alarm_after_seconds(uint seconds)

{
  uint *puVar1;
  int iVar2;
  L434_TM *pLVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined8 local_20;
  uint local_18;
  
  local_20 = rtc_read_time((longlong *)0x0);
  local_20 = local_20 + (ulonglong)seconds;
  irq_guard_enter();
  pLVar3 = time_breakdown_utc(&local_20);
  iVar2 = DAT_080234f4;
  uVar8 = pLVar3->sec;
  local_18 = pLVar3->min;
  uVar10 = pLVar3->hour;
  uVar9 = pLVar3->mday;
  *(undefined4 *)(DAT_080234f4 + 4) = 0;
  if ((-1 < local_20) && ((0 < local_20._4_4_ || (DAT_08023504 <= (uint)local_20)))) {
    *(uint *)(iVar2 + 4) = (uint)local_20 + DAT_08023508;
  }
  irq_guard_leave();
  uVar9 = decimal_to_packed_bcd(uVar9);
  uVar10 = decimal_to_packed_bcd(uVar10);
  uVar4 = decimal_to_packed_bcd(local_18);
  uVar5 = decimal_to_packed_bcd(uVar8);
  puVar1 = DAT_080233d8;
  DAT_080233d8[7] = 0xca;
  puVar1[7] = 0x53;
  uVar8 = DAT_0802350c;
  *puVar1 = *puVar1 & DAT_0802350c;
  uVar6 = get_tick_count();
  do {
    if ((int)(puVar1[1] << 0x1f) < 0) {
      puVar1[5] = uVar5 | uVar4 << 8 | uVar10 << 0x10 | uVar9 << 0x18;
      puVar1[1] = uVar8 & puVar1[1];
      *puVar1 = (uint)puVar1 >> 0x12 | *puVar1;
      *puVar1 = (uint)puVar1 >> 0x16 | *puVar1;
      puVar1[7] = 0xff;
      return;
    }
    uVar7 = get_tick_count();
  } while (uVar7 - uVar6 < DAT_080234f8);
  puVar1[7] = 0xff;
  uVar8 = diagnostic_get_count(0xd3);
  if (9 < uVar8) {
    return;
  }
  diagnostic_record(0xd3,DAT_08023510);
  return;
}


/* @080233b0 state_checkpoint_remaining_time OK */

void __stdcall_softfp state_checkpoint_remaining_time(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_080234f4;
  uVar2 = *(uint *)(DAT_080234f4 + 0x10);
  if (*(int *)(DAT_080234f4 + 0x14) + 0x708U <= uVar2) {
    if (uVar2 < *DAT_08023514) {
      state_update_word_and_crc(DAT_08023518,*DAT_08023514 - uVar2);
    }
    *(uint *)(iVar1 + 0x14) = uVar2;
  }
  return;
}


/* @080233dc state_checkpoint_timestamp OK */

void __stdcall_softfp state_checkpoint_timestamp(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_080234f4;
  uVar2 = *(uint *)(DAT_080234f4 + 0x10);
  if ((uint)(*(int *)(DAT_080234f4 + 0x18) + DAT_0802351c) <= uVar2) {
    state_update_word_and_crc(DAT_08023520 + 0x41,*DAT_08023520);
    *(uint *)(iVar1 + 0x18) = uVar2;
  }
  return;
}


/* @080233fe event_trigger_exti21 OK */

void __stdcall_softfp event_trigger_exti21(void)

{
  disableIRQinterrupts();
  *(undefined4 *)(DAT_080234f4 + 0xc) = 1;
  *DAT_08023524 = *DAT_08023524 | 0x200000;
  enableIRQinterrupts();
  return;
}


/* @0802341c power_read_pvdo OK */

int __stdcall_softfp power_read_pvdo(void)

{
  return (uint)(*DAT_08023528 << 0x1d < 0);
}


/* @08023440 rtc_reconfigure_clocks OK */

void __stdcall_softfp rtc_reconfigure_clocks(void)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  longlong lVar4;
  L434_PeriphClock local_70;
  L434_Osc local_48;
  
  mem_fill_aligned(&local_48,0x38,0);
  mem_fill_aligned(&local_70,0x28,0);
  puVar1 = DAT_0802352c;
  *DAT_0802352c = *DAT_0802352c | 0x10000000;
  iVar2 = app_power_enable_backup_access();
  if (iVar2 == 1) {
    lVar4 = rtc_read_time((longlong *)0x0);
    puVar1[6] = puVar1[6] | 0x80000;
    puVar1[6] = DAT_08023534 & puVar1[6];
    local_48.mask = 0xc;
    puVar1[6] = puVar1[6] | 0x1800;
    local_48.lse = (uint)puVar1 >> 0x16;
    local_48.lsi = 1;
    app_rcc_config_oscillators(&local_48);
    local_70.mask = 0x8a0;
    if ((int)(puVar1[6] << 0x16) < 0) {
      local_70.rtc = 0x10000;
      local_70.lcd = 0x10000;
      local_70.lptim1 = 0xc0000;
    }
    else {
      local_70.rtc = 0x20000;
      local_70.lcd = 0x20000;
      local_70.lptim1 = 0x40000;
    }
    app_rcc_config_peripheral_clocks(&local_70);
    rtc_init_and_check_time();
    rtc_set_from_epoch((uint)lVar4);
  }
  else {
    uVar3 = diagnostic_get_count(0xd3);
    if (uVar3 < 10) {
      diagnostic_record(0xd3,DAT_08023530);
    }
  }
  return;
}


/* @08023538 f64_trunc_i32_sat OK */

int __stdcall_softfp f64_trunc_i32_sat(double x)

{
  uint uVar1;
  uint high;
  char cVar2;
  
  high = (uint)((ulonglong)x >> 0x20);
  uVar1 = high * 2;
  cVar2 = (int)uVar1 < 0;
  if (!CARRY4(high,high)) {
    uVar1 = f64_magnitude_u32_core(SUB84(x,0),high,uVar1);
    if (cVar2 != '\0') {
      uVar1 = (uint)((int)uVar1 >> 0x1e) >> 1;
    }
    return uVar1;
  }
  uVar1 = f64_magnitude_u32_core(SUB84(x,0),high,uVar1);
  if (0x80000000 < uVar1) {
    uVar1 = 0x80000000;
  }
  return -uVar1;
}


/* @0802355c f64_trunc_u32_sat OK */

uint __stdcall_softfp f64_trunc_u32_sat(double x)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = (uint)((ulonglong)x >> 0x20);
  if (!CARRY4(uVar3,uVar3)) {
    uVar1 = SUB84(x,0) >> 0x15 | uVar3 << 0xb | 0x80000000;
    iVar2 = ((uVar3 & 0x7fffffff) >> 0x14) - 0x3ff;
    if (-1 < iVar2) {
      uVar3 = 0x1f - iVar2;
      if (-1 < (int)uVar3) {
        return uVar1 >> (uVar3 & 0xff);
      }
      return (int)uVar1 >> 0x1f;
    }
  }
  return 0;
}


/* @08023560 f64_magnitude_u32_core OK */

uint __stdcall_softfp f64_magnitude_u32_core(uint low,uint high,uint doubled_high)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = low >> 0x15 | high << 0xb | 0x80000000;
  iVar2 = (doubled_high >> 0x15) - 0x3ff;
  if (iVar2 < 0) {
    return 0;
  }
  uVar3 = 0x1f - iVar2;
  if (-1 < (int)uVar3) {
    return uVar1 >> (uVar3 & 0xff);
  }
  return (int)uVar1 >> 0x1f;
}


/* @0802358a f64_div OK */

double __stdcall_softfp f64_div(double x,double y)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  
  uVar2 = (uint)((ulonglong)y >> 0x20);
  uVar3 = SUB84(y,0);
  uVar7 = (uint)((ulonglong)x >> 0x20);
  uVar1 = SUB84(x,0);
  uVar6 = (uVar7 ^ uVar2) & 0x80000000;
  uVar4 = uVar2 * 2;
  if (uVar7 * 2 < 0xffe00000) {
    if (0xffdfffff < uVar4) {
      if (uVar4 != 0xffe00000) {
        return -NAN;
      }
LAB_08023636:
      return (double)((ulonglong)uVar6 << 0x20);
    }
    uVar4 = (uVar7 & 0x7fffffff) >> 0x14;
    if (uVar4 == 0) {
      if ((uVar2 & 0x7fffffff) >> 0x14 == 0) {
        return -NAN;
      }
      goto LAB_08023636;
    }
    uVar8 = (uVar2 & 0x7fffffff) >> 0x14;
    if (uVar8 != 0) {
      iVar5 = uVar4 - uVar8;
      uVar8 = (uVar7 << 0xb | 0x80000000) >> 0xb;
      uVar4 = (uVar2 << 0xb | 0x80000000) >> 0xb;
      uVar7 = uVar1 - uVar3;
      iVar9 = (uVar8 - uVar4) - (uint)(uVar3 > uVar1);
      if (uVar8 <= uVar4 && (uint)(uVar3 <= uVar1) <= uVar8 - uVar4) {
        iVar5 = iVar5 + -1;
        bVar11 = CARRY4(uVar7,uVar7);
        uVar1 = uVar7 * 2;
        uVar7 = uVar1 + uVar3;
        iVar9 = iVar9 * 2 + (uint)bVar11 + uVar4 + (uint)CARRY4(uVar1,uVar3);
      }
      iVar5 = iVar5 + 0x3ff;
      if (iVar5 < 0x7fe) {
        uVar1 = 0x1000;
        uVar2 = 0;
        do {
          uVar8 = uVar7 * 2;
          uVar10 = iVar9 * 2 + (uint)CARRY4(uVar7,uVar7);
          uVar7 = uVar8 - uVar3;
          bVar11 = uVar10 - uVar4 < (uint)(uVar3 <= uVar8);
          bVar12 = uVar4 < uVar10 || bVar11;
          iVar9 = (uVar10 - uVar4) - (uint)(uVar3 > uVar8);
          if (uVar4 >= uVar10 && !bVar11) {
            bVar11 = CARRY4(uVar7,uVar3);
            uVar7 = uVar7 + uVar3;
            iVar9 = iVar9 + uVar4 + (uint)bVar11;
          }
          bVar13 = CARRY4(uVar1,uVar1) || CARRY4(uVar1 * 2,(uint)bVar12);
          uVar1 = uVar1 * 2 + (uint)bVar12;
          uVar8 = uVar2 * 2;
          bVar11 = CARRY4(uVar2,uVar2);
          uVar2 = uVar2 * 2 + (uint)bVar13;
        } while (!bVar11 && !CARRY4(uVar8,(uint)bVar13));
        if (iVar5 < 1) {
          if ((iVar5 != 0) || (uVar2 = uVar2 + (0xfffffffe < uVar1), (uVar2 & 0x100000) == 0))
          goto LAB_08023636;
          uVar1 = 0;
        }
        else {
          uVar8 = uVar7 * 2;
          uVar7 = iVar9 * 2 + (uint)CARRY4(uVar7,uVar7);
          bVar12 = uVar7 - uVar4 < (uint)(uVar3 <= uVar8);
          bVar11 = uVar4 < uVar7 || bVar12;
          if (uVar4 < uVar7 || bVar12) {
            bVar12 = (uVar7 - uVar4 != (uint)(uVar3 > uVar8) || uVar8 - uVar3 != 0) ||
                     (uVar1 & 1) != 0;
            bVar11 = CARRY4(uVar1,(uint)bVar12);
            uVar1 = uVar1 + bVar12;
          }
          uVar2 = uVar2 + iVar5 * 0x100000 + (uint)bVar11;
        }
        goto LAB_08023612;
      }
    }
  }
  else {
    if (uVar7 * 2 != 0xffe00000) {
      return x;
    }
    if (0xffdfffff < uVar4) {
      return -NAN;
    }
  }
  uVar1 = 0;
  uVar2 = 0x7ff00000;
LAB_08023612:
  return (double)CONCAT44(uVar2 | uVar6,uVar1);
}


/* @0802364c f64_mul OK */

double __stdcall_softfp f64_mul(double x,double y)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  bool bVar16;
  bool bVar17;
  
  uVar4 = (uint)((ulonglong)y >> 0x20);
  uVar3 = SUB84(y,0);
  uVar2 = (uint)((ulonglong)x >> 0x20);
  uVar11 = SUB84(x,0);
  uVar10 = (uVar2 ^ uVar4) & 0x80000000;
  uVar6 = uVar4 * 2;
  if (uVar2 * 2 < 0xffe00000) {
    if (0xffdfffff < uVar6) {
      if (uVar6 != 0xffe00000) {
        return -NAN;
      }
      goto joined_r0x0802367e;
    }
    uVar6 = (uVar2 & 0x7fffffff) >> 0x14;
    if ((uVar6 == 0) || (uVar12 = (uVar4 & 0x7fffffff) >> 0x14, uVar12 == 0)) {
LAB_08023670:
      return (double)((ulonglong)uVar10 << 0x20);
    }
    iVar7 = uVar6 + uVar12;
    uVar4 = uVar4 << 0xb;
    uVar5 = uVar4 | 0x80000000;
    iVar13 = (uVar11 & 0x1f) * 0x800;
    uVar1 = SUB82(y,0);
    uVar8 = iVar13 * (uVar3 >> 0x10) + (iVar13 * (uint)uVar1 >> 0x10);
    uVar9 = iVar13 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar8 >> 0x10);
    uVar12 = iVar13 * (uVar5 >> 0x1b) + (uVar9 >> 0x10);
    uVar6 = (uVar11 & 0x1fffff) >> 5;
    uVar8 = uVar6 * uVar1 + (uVar8 & 0xffff);
    uVar9 = uVar6 * (uVar3 >> 0x10) + (uVar8 >> 0x10) + (uVar9 & 0xffff);
    uVar14 = uVar6 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar9 >> 0x10) + (uVar12 & 0xffff);
    uVar12 = uVar6 * (uVar5 >> 0x1b) + (uVar12 >> 0x10) + (uVar14 >> 0x10);
    uVar6 = uVar2 << 0xb & 0xffff | uVar11 >> 0x15;
    uVar11 = uVar6 * (uVar3 & 0xffff) + (uVar9 & 0xffff);
    uVar9 = uVar6 * (uVar3 >> 0x10) + (uVar11 >> 0x10) + (uVar14 & 0xffff);
    uVar14 = uVar6 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar9 >> 0x10) + (uVar12 & 0xffff);
    uVar12 = uVar6 * (uVar5 >> 0x1b) + (uVar12 >> 0x10) + (uVar14 >> 0x10);
    uVar15 = (uVar2 << 0xb | 0x80000000) >> 0x10;
    uVar2 = uVar15 * uVar1 + (uVar9 & 0xffff);
    uVar6 = uVar2 * 0x10000 | iVar13 * (uint)uVar1 & 0xffff | uVar8 & 0xffff | uVar11 & 0xffff;
    uVar2 = uVar15 * (uVar3 >> 0x10) + (uVar2 >> 0x10) + (uVar14 & 0xffff);
    uVar11 = uVar15 * ((uVar4 & 0x7fff800) >> 0xb) + (uVar12 & 0xffff) + (uVar2 >> 0x10);
    uVar2 = uVar2 & 0xffff | uVar11 * 0x10000;
    uVar11 = (uVar12 >> 0x10) + (uVar11 >> 0x10) + uVar15 * (uVar5 >> 0x1b);
    if ((uVar11 & 0x100000) == 0) {
      bVar16 = CARRY4(uVar6,uVar6);
      uVar6 = uVar6 * 2;
      uVar3 = uVar2 * 2;
      bVar17 = CARRY4(uVar2,uVar2);
      uVar2 = uVar2 * 2 + (uint)bVar16;
      uVar11 = uVar11 * 2 + (uint)(bVar17 || CARRY4(uVar3,(uint)bVar16));
      iVar7 = iVar7 + -1;
    }
    iVar13 = iVar7 + -0x3ff;
    if (iVar7 < 0x3ff) {
      if (iVar13 == -1) {
        iVar7 = uVar2 + 1;
        uVar11 = uVar11 + (0xfffffffe < uVar2);
        if ((uVar11 & 0x200000) != 0) {
          uVar11 = uVar11 >> 1;
          goto LAB_080237b6;
        }
      }
      goto LAB_08023670;
    }
    if (iVar13 < 0x7fe) {
      bVar17 = 0x80000000 < uVar6 || uVar6 + 0x80000000 < (uint)((uVar2 & 1) != 0);
      iVar7 = uVar2 + bVar17;
      uVar11 = uVar11 + iVar13 * 0x100000 + (uint)CARRY4(uVar2,(uint)bVar17);
      goto LAB_080237b6;
    }
  }
  else {
    if (uVar2 * 2 != 0xffe00000) {
      return x;
    }
    uVar2 = uVar4;
    if (0xffe00000 < uVar6) {
      return -NAN;
    }
joined_r0x0802367e:
    if ((uVar2 & 0x7fffffff) >> 0x14 == 0) {
      return -NAN;
    }
  }
  iVar7 = 0;
  uVar11 = 0x7ff00000;
LAB_080237b6:
  return (double)CONCAT44(uVar11 | uVar10,iVar7);
}


/* @080237d0 f32_trunc_i64_sat OK */

longlong __stdcall_softfp f32_trunc_i64_sat(float x)

{
  uint uVar1;
  uint in_r1;
  ulonglong uVar2;
  
  if (!CARRY4((uint)x,(uint)x)) {
    uVar2 = f32_magnitude_u64_core((uint)x,in_r1,(int)x * 2);
    if ((longlong)uVar2 < 0) {
      uVar1 = (uint)((longlong)uVar2 >> 0x3f);
      uVar2 = CONCAT44(uVar1 >> 1,uVar1);
    }
    return uVar2;
  }
  uVar2 = f32_magnitude_u64_core((uint)x,in_r1,(int)x * 2);
  if ((longlong)uVar2 < 0) {
    uVar2 = 0x8000000000000000;
  }
  return CONCAT44(-(uint)((int)uVar2 != 0) - (int)(uVar2 >> 0x20),-(int)uVar2);
}


/* @080237fc profile_init_if_invalid OK */

void __stdcall_softfp profile_init_if_invalid(void)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = profile_check_crc();
  if (iVar2 == 0) {
    erase_profile_region(0);
    pvVar1 = DAT_080239d8;
    profile_write_part(DAT_080239d8,0);
    erase_profile_region(1);
    profile_write_part((void *)((int)pvVar1 + 0x300),1);
  }
  return;
}


/* @0802382a profile_check_crc OK */

int __stdcall_softfp profile_check_crc(void)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  
  pvVar1 = DAT_080239dc;
  iVar3 = 0;
  uVar2 = crc32_words(DAT_080239dc,0x2fc);
  if ((*(uint *)((int)pvVar1 + 0x2fc) == uVar2) &&
     (uVar2 = crc32_words((void *)((int)pvVar1 + 0x300),DAT_080239e0),
     *(uint *)((int)pvVar1 + DAT_080239e4) == uVar2)) {
    iVar3 = 1;
  }
  return iVar3;
}


/* @0802385e profile_validate_and_store_part OK */

int __stdcall_softfp profile_validate_and_store_part(void *data,uint part)

{
  uint *address;
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint local_20;
  int local_18;
  
  address = DAT_080239e8;
  iVar2 = 0;
  local_18 = 0;
  local_20 = 0;
  iVar3 = 0;
  state_update_word_and_crc(DAT_080239e8,1);
  if (part == 0) {
    local_20 = *(uint *)((int)data + 0x2fc);
    uVar1 = crc32_words(data,0x2fc);
    iVar2 = *(int *)((int)data + 0x260);
    iVar3 = *(int *)((int)data + 0x264);
  }
  else if (part == 1) {
    piVar4 = (int *)((int)data + DAT_080239ec);
    local_20 = piVar4[2];
    uVar1 = crc32_words(data,DAT_080239e0);
    iVar2 = *piVar4;
    iVar3 = piVar4[1];
  }
  else {
    uVar1 = 0xffffffff;
  }
  if (((local_20 == uVar1) && (*DAT_080239f0 == iVar2)) && (DAT_080239f0[0xb] == iVar3)) {
    erase_profile_region(part);
    profile_write_part(data,part);
    state_update_word_and_crc(address,0);
    local_18 = 1;
  }
  return local_18;
}


/* @080238e8 profile_write_part WARN */

void __stdcall_softfp profile_write_part(void *data,uint part)

{
  uint uVar1;
  uint *dst;
  uint uVar2;
  uint *puVar3;
  int local_20;
  
  uVar2 = 0;
  dst = (uint *)0x0;
  local_20 = 0;
  if (part == 0) {
    local_20 = 0xc0;
    dst = DAT_080239dc;
  }
  else if (part == 1) {
    local_20 = 0x280;
    dst = DAT_080239f4;
  }
  else {
    diagnostic_record(0xcb,0x220);
  }
  if ((dst != (uint *)0x0) && (local_20 != 0)) {
    for (; puVar3 = DAT_080239dc, uVar2 < local_20 - 1U; uVar2 = uVar2 + 1) {
      uVar1 = read_word_at_index(data,uVar2);
      flash_write_word_with_retry(dst,uVar1);
      dst = dst + 1;
    }
    if (part == 0) {
      uVar2 = crc32_words(DAT_080239dc,0x2fc);
      puVar3 = puVar3 + 0xbf;
      flash_write_word_with_retry(puVar3,uVar2);
      uVar1 = *puVar3;
    }
    else {
      uVar2 = crc32_words(DAT_080239dc + 0xc0,DAT_080239e0);
      puVar3 = (uint *)((int)puVar3 + DAT_080239e4);
      flash_write_word_with_retry(puVar3,uVar2);
      uVar1 = *puVar3;
    }
    if (uVar2 != uVar1) {
      diagnostic_record(4,DAT_080239f8);
                    /* WARNING: Subroutine does not return */
      fatal_error_loop();
    }
  }
  return;
}


/* @08023998 erase_profile_region OK */

void __stdcall_softfp erase_profile_region(uint region)

{
  uint address;
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  address = 0;
  uVar1 = 0;
  if (region == 0) {
    uVar1 = 6;
    address = DAT_080239dc;
  }
  else if (region == 1) {
    uVar1 = 0x14;
    address = DAT_080239f4;
  }
  else {
    diagnostic_record(0xcb,0x264);
  }
  if ((address != 0) && (uVar1 != 0)) {
    for (; uVar2 < uVar1; uVar2 = uVar2 + 1) {
      flash_erase_with_retry(address);
      address = address + 0x80;
    }
  }
  return;
}


/* @080239fc f32_compare_flags OK */

void __stdcall_softfp f32_compare_flags(float x,float y)

{
  return;
}


/* @08023a22 app_DMA1_Channel1_trap WARN */

void __stdcall_softfp app_DMA1_Channel1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08023a24 f64_trunc_i64_sat OK */

longlong __stdcall_softfp f64_trunc_i64_sat(double x)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  char cVar4;
  ulonglong uVar5;
  
  uVar2 = (uint)((ulonglong)x >> 0x20);
  uVar1 = uVar2 * 2;
  cVar4 = uVar1 == 0;
  if (CARRY4(uVar2,uVar2)) {
    uVar5 = f64_magnitude_u64_core(SUB84(x,0),uVar1);
    if ((cVar4 == '\0') &&
       (iVar3 = -(uint)((int)uVar5 != 0) - (int)(uVar5 >> 0x20), uVar5 = CONCAT44(iVar3,-(int)uVar5)
       , -1 < iVar3)) {
      return -0x8000000000000000;
    }
  }
  else {
    uVar5 = f64_magnitude_u64_core(SUB84(x,0),uVar1);
    if ((longlong)uVar5 < 0) {
      uVar1 = (uint)((longlong)uVar5 >> 0x3f);
      uVar5 = CONCAT44(uVar1 >> 1,uVar1);
    }
  }
  return uVar5;
}


/* @08023a50 f64_trunc_u64_sat OK */

/* Alternate entry tested in Unicorn on ten finite inputs incl negative and overflow. Negative =>
   zero, else falls into shared magnitude core at +4. No live caller established. Inspect assembly
   for implicit shifted register. */

ulonglong __stdcall_softfp f64_trunc_u64_sat(double x)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar2 = (uint)((ulonglong)x >> 0x20);
  uVar1 = SUB84(x,0);
  if (!CARRY4(uVar2,uVar2)) {
    uVar4 = (uVar2 & 0x7fffffff) >> 0x14;
    iVar5 = uVar4 - 0x41e;
    if (iVar5 != 0 && 0x1d < (int)(uVar4 - 0x400)) {
      uVar4 = 0x20 - iVar5;
      if (-1 < (int)uVar4) {
        uVar2 = uVar2 << 0xb | 0x80000000 | uVar1 >> 0x15;
        uVar3 = uVar2 >> (uVar4 & 0xff);
        return CONCAT44(uVar3,(uVar1 << 0xb) >> (uVar4 & 0xff) ^ uVar3 ^
                              (uVar2 >> (uVar4 & 0x1f) | uVar2 << 0x20 - (uVar4 & 0x1f)));
      }
      return 0xffffffffffffffff;
    }
    if (-iVar5 < 0x20) {
      return (ulonglong)((uVar1 >> 0x15 | uVar2 << 0xb | 0x80000000) >> (-iVar5 & 0xffU));
    }
  }
  return 0;
}


/* @08023a54 f64_magnitude_u64_core OK */

ulonglong __stdcall_softfp f64_magnitude_u64_core(uint low,uint doubled_high)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = (doubled_high >> 0x15) - 0x41e;
  if (iVar3 != 0 && 0x1d < (int)((doubled_high >> 0x15) - 0x400)) {
    uVar4 = 0x20 - iVar3;
    if (-1 < (int)uVar4) {
      uVar1 = doubled_high << 10 | 0x80000000 | low >> 0x15;
      uVar2 = uVar1 >> (uVar4 & 0xff);
      return CONCAT44(uVar2,(low << 0xb) >> (uVar4 & 0xff) ^ uVar2 ^
                            (uVar1 >> (uVar4 & 0x1f) | uVar1 << 0x20 - (uVar4 & 0x1f)));
    }
    return 0xffffffffffffffff;
  }
  if (-iVar3 < 0x20) {
    return (ulonglong)((low >> 0x15 | doubled_high << 10 | 0x80000000) >> (-iVar3 & 0xffU));
  }
  return 0;
}


/* @08023aa4 f64_reverse_compare_flags OK */

void __stdcall_softfp f64_reverse_compare_flags(double x,double y)

{
  return;
}


/* @08023ad6 app_DMA1_Channel2_3_trap WARN */

void __stdcall_softfp app_DMA1_Channel2_3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08023ad8 f64_log_core OK */

double __stdcall_softfp f64_log_core(double x,int decimal)

{
  int x_00;
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double x_01;
  uint local_28;
  uint local_24;
  
  uVar4 = (uint)((ulonglong)x >> 0x20);
  if ((int)(uVar4 << 1) >> 0x15 == -1) {
    if (((ulonglong)x & 0xfffff00000000) != 0) {
      return x;
    }
    if (-1 < (longlong)x) {
      return x;
    }
code_r0x08023b46:
    return (double)CONCAT44(DAT_08023e18,DAT_08023e14);
  }
  local_28 = SUB84(x,0);
  uVar1 = uVar4 & DAT_08023e18;
  if (uVar1 < 0x100000) {
    x_00 = 0;
    uVar1 = uVar1 ^ uVar4;
    uVar4 = 0;
  }
  else {
    x_00 = DAT_08023d88 + (uVar1 >> 0x14);
    uVar1 = DAT_08023d8c | DAT_08023da0 & uVar4;
    uVar4 = local_28;
  }
  if (((DAT_08023e18 & uVar1) == 0) && ((DAT_08023e14 & uVar4) == 0)) {
    return (double)CONCAT44(DAT_08023d90,uVar4);
  }
  if ((int)uVar1 < 0) goto code_r0x08023b46;
  local_28 = uVar4;
  local_24 = uVar1;
  if ((int)uVar1 < 0) {
    local_28 = -uVar4;
    local_24 = (-0x80000000 - uVar1) - (uint)(uVar4 != 0);
  }
  uVar3 = DAT_08023d94;
  iVar2 = DAT_08023d98;
  if (DAT_08023d98 < 0) {
    uVar3 = -DAT_08023d94;
    iVar2 = (-0x80000000 - DAT_08023d98) - (uint)(DAT_08023d94 != 0);
  }
  if ((iVar2 < (int)local_24) || ((iVar2 <= (int)local_24 && (uVar3 <= local_28))))
  goto LAB_08023bc6;
  uVar3 = (uVar1 & 0x7fffffff) >> 0x14;
  iVar2 = uVar3 + 1;
  if ((uVar3 == 0) || (iVar2 == 0)) {
    uVar1 = uVar1 & 0x80000000;
LAB_08023bbc:
    uVar4 = 0;
  }
  else {
    if (DAT_08023d9c <= iVar2) {
      uVar1 = uVar1 & 0x80000000 | DAT_08023d9c << 0x14;
      goto LAB_08023bbc;
    }
    uVar1 = iVar2 * 0x100000 | DAT_08023da0 & uVar1;
  }
  x_00 = x_00 + -1;
LAB_08023bc6:
  dVar5 = f64_add((double)((ulonglong)DAT_08023da4 << 0x20),(double)CONCAT44(uVar1,uVar4));
  dVar6 = f64_add((double)((ulonglong)DAT_08023da8 << 0x20),(double)CONCAT44(uVar1,uVar4));
  dVar6 = f64_div(dVar5,dVar6);
  dVar7 = f64_mul(dVar6,dVar6);
  dVar8 = f64_mul((double)CONCAT44(DAT_08023db0,DAT_08023dac),dVar7);
  dVar8 = f64_add(dVar8,(double)CONCAT44(DAT_08023db8,DAT_08023db4));
  dVar8 = f64_mul(dVar8,dVar7);
  dVar8 = f64_add(dVar8,(double)CONCAT44(DAT_08023dc0,DAT_08023dbc));
  dVar8 = f64_mul(dVar8,dVar7);
  dVar8 = f64_add(dVar8,(double)CONCAT44(DAT_08023dc8,DAT_08023dc4));
  dVar8 = f64_mul(dVar8,dVar7);
  dVar8 = f64_add(dVar8,(double)CONCAT44(DAT_08023dd0,DAT_08023dcc));
  dVar8 = f64_mul(dVar8,dVar7);
  dVar8 = f64_add(dVar8,(double)CONCAT44(DAT_08023dd8,DAT_08023dd4));
  dVar8 = f64_mul(dVar8,dVar7);
  dVar8 = f64_add(dVar8,(double)CONCAT44(DAT_08023de0,DAT_08023ddc));
  dVar7 = f64_mul(dVar8,dVar7);
  dVar7 = f64_sub(dVar5,dVar7);
  dVar7 = f64_mul(dVar7,dVar6);
  dVar6 = i32_to_f64(x_00);
  if (decimal == 0) {
    dVar8 = f64_mul((double)CONCAT44(DAT_08023de8,DAT_08023de4),dVar6);
    dVar7 = f64_sub(dVar8,dVar7);
    dVar7 = f64_add(dVar7,dVar5);
    dVar5 = f64_mul((double)CONCAT44(DAT_08023df0,DAT_08023dec),dVar6);
    dVar6 = dVar7;
  }
  else if (decimal < 1) {
    dVar8 = f64_mul((double)CONCAT44(DAT_08023e20,DAT_08023e1c),dVar5);
    dVar5 = f64_mul((double)CONCAT44(DAT_08023e28,DAT_08023e24),dVar5);
    dVar7 = f64_mul(dVar7,(double)CONCAT44(DAT_08023e30,DAT_08023e2c));
    dVar5 = f64_sub(dVar5,dVar7);
    dVar5 = f64_add(dVar5,dVar8);
  }
  else {
    dVar8 = f64_mul((double)((ulonglong)DAT_08023df4 << 0x20),dVar5);
    dVar5 = f64_mul((double)CONCAT44(DAT_08023dfc,DAT_08023df8),dVar5);
    x_01 = f64_mul((double)CONCAT44(DAT_08023e04,DAT_08023e00),dVar6);
    dVar7 = f64_mul(dVar7,(double)CONCAT44(DAT_08023e0c,DAT_08023e08));
    dVar7 = f64_sub(x_01,dVar7);
    dVar5 = f64_add(dVar7,dVar5);
    dVar7 = f64_add(dVar5,dVar8);
    dVar5 = f64_mul((double)((ulonglong)DAT_08023e10 << 0x20),dVar6);
    dVar6 = dVar7;
  }
  dVar6 = f64_add(dVar5,dVar6);
  return dVar6;
}


/* @08023e34 f64_ln OK */

double __stdcall_softfp f64_ln(double x)

{
  double dVar1;
  
  dVar1 = f64_log_core(x,0);
  return dVar1;
}


/* @08023e3e f64_add OK */

double __stdcall_softfp f64_add(double x,double y)

{
  double dVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  bool bVar15;
  
  uVar5 = (uint)((ulonglong)y >> 0x20);
  uVar12 = SUB84(y,0);
  uVar3 = (uint)((ulonglong)x >> 0x20);
  uVar2 = SUB84(x,0);
  if ((int)(uVar3 ^ uVar5) < 0) {
    uVar5 = uVar5 ^ 0x80000000;
    uVar7 = uVar2 - uVar12;
    iVar8 = (uVar3 - uVar5) - (uint)(uVar12 > uVar2);
    if (uVar3 <= uVar5 && (uint)(uVar12 <= uVar2) <= uVar3 - uVar5) {
      bVar14 = CARRY4(uVar12,uVar7);
      uVar12 = uVar12 + uVar7;
      uVar5 = uVar5 + iVar8 + (uint)bVar14;
      x = -(double)((longlong)x - CONCAT44(iVar8,uVar7));
    }
    uVar3 = (uint)((ulonglong)x >> 0x20);
    uVar2 = SUB84(x,0);
    if (0xffdfffff < uVar3 * 2) {
      if ((uVar5 & 0x7fffffff) != 0x7ff00000) {
        return x;
      }
      return (double)CONCAT44(0x7fffffff,uVar2);
    }
    uVar11 = (uVar3 & 0x7fffffff) >> 0x14;
    uVar7 = (uVar5 & 0x7fffffff) >> 0x14;
    if (uVar7 == 0) {
      if (uVar11 != 0) {
        return x;
      }
      return 0.0;
    }
    uVar7 = uVar11 - uVar7;
    if (0x36 < (int)uVar7) {
      return x;
    }
    uVar4 = uVar5 << 0xb | 0x80000000;
    uVar6 = uVar4 >> 0xb;
    uVar9 = uVar3 >> 0x14;
    uVar5 = (uVar3 << 0xb | 0x80000000) >> 0xb;
    if ((int)uVar7 < 2) {
      if (uVar7 == 1) {
        uVar7 = uVar12 << 0x1f;
        uVar12 = uVar12 >> 1 | uVar6 << 0x1f;
        uVar6 = uVar4 >> 0xc;
      }
      uVar10 = -uVar7;
      uVar4 = (uVar2 - uVar12) - (uint)(uVar7 != 0);
      uVar5 = (uVar5 - uVar6) - (uint)(uVar2 <= uVar12 && (uint)(uVar7 == 0) <= uVar2 - uVar12);
      if (uVar5 == 0) {
        if ((uVar4 == 0) && (uVar10 == 0)) {
          return (double)CONCAT44(uVar5,uVar4);
        }
      }
      else if ((uVar5 & 0x100000) != 0) goto LAB_08023fe0;
      uVar7 = uVar7 * -2;
      uVar2 = uVar4 * 2 + (uint)CARRY4(uVar10,uVar10);
      for (uVar12 = uVar5 * 2 +
                    (uint)(CARRY4(uVar4,uVar4) || CARRY4(uVar4 * 2,(uint)CARRY4(uVar10,uVar10)));
          uVar7 = uVar7 + 1, (uVar12 & 0x100000) == 0; uVar12 = uVar12 * 2 + (uint)bVar14) {
        bVar14 = CARRY4(uVar2,uVar2);
        uVar2 = uVar2 * 2;
      }
      if (uVar7 < uVar11) {
        return (double)CONCAT44(uVar12 & 0xffefffff | (uVar9 - uVar7) * 0x100000,uVar2);
      }
      return (double)((ulonglong)(uVar3 & 0x80000000) << 0x20);
    }
    if ((int)uVar7 < 0x21) {
      uVar11 = uVar12 >> (uVar7 & 0xff);
      uVar13 = (uVar12 >> (uVar7 & 0x1f) | uVar12 << 0x20 - (uVar7 & 0x1f)) ^ uVar11;
      uVar3 = uVar6 >> (uVar7 & 0x1f) | uVar6 << 0x20 - (uVar7 & 0x1f);
      uVar12 = (uVar3 << (uVar7 & 0xff)) >> (uVar7 & 0xff);
      uVar3 = uVar11 ^ uVar3 ^ uVar12;
      uVar4 = (uVar2 - uVar3) - (uint)(uVar13 != 0);
      uVar5 = (uVar5 - uVar12) - (uint)(uVar2 <= uVar3 && (uint)(uVar13 == 0) <= uVar2 - uVar3);
    }
    else {
      uVar11 = uVar6 >> (uVar7 - 0x20 & 0xff);
      uVar3 = uVar7 - 0x20 & 0x1f;
      uVar13 = ((uVar6 >> uVar3 | uVar6 << 0x20 - uVar3) ^ uVar11) + (uint)(uVar12 != 0);
      uVar4 = (uVar2 - uVar11) - (uint)(uVar13 != 0);
      uVar5 = uVar5 - (uVar2 <= uVar11 && (uint)(uVar13 == 0) <= uVar2 - uVar11);
    }
    uVar10 = -uVar13;
    if ((uVar5 & 0x100000) == 0) {
      uVar9 = uVar9 - 1;
      bVar15 = CARRY4(uVar10,uVar10);
      uVar10 = uVar13 * -2;
      uVar2 = uVar4 * 2;
      bVar14 = CARRY4(uVar4,uVar4);
      uVar4 = uVar4 * 2 + (uint)bVar15;
      uVar5 = uVar5 * 2 + (uint)(bVar14 || CARRY4(uVar2,(uint)bVar15));
    }
LAB_08023fe0:
    bVar14 = 0x80000000 < uVar10 || uVar10 + 0x80000000 < (uint)((uVar4 & 1) != 0);
    return (double)CONCAT44(uVar5 + (uVar9 - 1) * 0x100000 + (uint)CARRY4(uVar4,(uint)bVar14),
                            uVar4 + bVar14);
  }
  bVar14 = uVar3 <= uVar5;
  if (uVar5 == uVar3) {
    bVar14 = uVar2 <= uVar12;
  }
  dVar1 = y;
  if (bVar14 && y != x) {
    dVar1 = x;
    x = y;
  }
  uVar3 = (uint)((ulonglong)x >> 0x20);
  uVar2 = SUB84(x,0);
  uVar5 = (uint)((ulonglong)dVar1 >> 0x20);
  uVar12 = SUB84(dVar1,0);
  uVar7 = (uVar3 & 0x7fffffff) >> 0x14;
  uVar11 = (uVar5 & 0x7fffffff) >> 0x14;
  if (uVar11 == 0) {
    return x;
  }
  if ((uVar7 + 1 & 0x7ff) == 0) {
    return x;
  }
  uVar7 = uVar7 - uVar11;
  if (0x35 < (int)uVar7) {
    return x;
  }
  uVar5 = (uVar5 << 0xb | 0x80000000) >> 0xb;
  uVar11 = uVar3 >> 0x14;
  uVar3 = (int)(uVar3 << 0xb | 0x80000000) >> 0xb;
  if ((int)uVar7 < 0x20) {
    uVar4 = uVar12 >> (uVar7 & 0xff);
    uVar12 = (uVar12 >> (uVar7 & 0x1f) | uVar12 << 0x20 - (uVar7 & 0x1f)) ^ uVar4;
    uVar5 = uVar5 >> (uVar7 & 0x1f) | uVar5 << 0x20 - (uVar7 & 0x1f);
    uVar6 = (uVar5 << (uVar7 & 0xff)) >> (uVar7 & 0xff);
    uVar5 = uVar4 ^ uVar5 ^ uVar6;
    uVar7 = uVar2 + uVar5;
    uVar4 = uVar3 + uVar6 + (uint)CARRY4(uVar2,uVar5);
    if (!CARRY4(uVar3,uVar6) && !CARRY4(uVar3 + uVar6,(uint)CARRY4(uVar2,uVar5))) goto LAB_08023ed2;
  }
  else {
    uVar7 = uVar7 - 0x20;
    if (uVar7 != 0) {
      uVar4 = uVar5 >> (uVar7 & 0x1f);
      uVar6 = uVar5 << 0x20 - (uVar7 & 0x1f);
      uVar5 = uVar5 >> (uVar7 & 0xff);
      uVar12 = ((uVar4 | uVar6) ^ uVar5) + (uint)(uVar12 != 0);
    }
    uVar7 = uVar2 + uVar5;
    uVar4 = uVar3 + CARRY4(uVar2,uVar5);
    if (!CARRY4(uVar3,(uint)CARRY4(uVar2,uVar5))) goto LAB_08023ed2;
  }
  if ((uVar11 + 2 & 0x7ff) == 0) {
    return (double)((ulonglong)((uVar11 + 1) * 0x100000) << 0x20);
  }
  uVar12 = uVar7 * -0x80000000 + (uint)(uVar12 != 0);
  uVar7 = uVar7 >> 1 | uVar4 << 0x1f;
  uVar4 = uVar4 >> 1;
LAB_08023ed2:
  bVar14 = 0x80000000 < uVar12 || uVar12 + 0x80000000 < (uint)((uVar7 & 1) != 0);
  return (double)CONCAT44(uVar4 + (uVar11 + 1) * 0x100000 + (uint)CARRY4(uVar7,(uint)bVar14),
                          uVar7 + bVar14);
}


/* @08023f04 f64_sub OK */

double __stdcall_softfp f64_sub(double x,double y)

{
  double dVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  bool bVar14;
  bool bVar15;
  
  uVar4 = (uint)((ulonglong)y >> 0x20);
  uVar5 = SUB84(y,0);
  uVar6 = (uint)((ulonglong)x >> 0x20);
  uVar3 = SUB84(x,0);
  if (-1 < (int)(uVar6 ^ uVar4)) {
    lVar2 = CONCAT44((uVar6 - uVar4) - (uint)(uVar5 > uVar3),uVar3 - uVar5);
    if (uVar6 <= uVar4 && (uint)(uVar5 <= uVar3) <= uVar6 - uVar4) {
      y = (double)((longlong)y + lVar2);
      x = -(double)((longlong)x - lVar2);
    }
    uVar6 = (uint)((ulonglong)x >> 0x20);
    uVar3 = SUB84(x,0);
    uVar4 = (uint)((ulonglong)y >> 0x20);
    uVar5 = SUB84(y,0);
    if (0xffdfffff < uVar6 * 2) {
      if ((uVar4 & 0x7fffffff) != 0x7ff00000) {
        return x;
      }
      return (double)CONCAT44(0x7fffffff,uVar3);
    }
    uVar9 = (uVar6 & 0x7fffffff) >> 0x14;
    uVar12 = (uVar4 & 0x7fffffff) >> 0x14;
    if (uVar12 == 0) {
      if (uVar9 != 0) {
        return x;
      }
      return 0.0;
    }
    uVar12 = uVar9 - uVar12;
    if (0x36 < (int)uVar12) {
      return x;
    }
    uVar7 = uVar4 << 0xb | 0x80000000;
    uVar8 = uVar7 >> 0xb;
    uVar10 = uVar6 >> 0x14;
    uVar4 = (uVar6 << 0xb | 0x80000000) >> 0xb;
    if ((int)uVar12 < 2) {
      if (uVar12 == 1) {
        uVar12 = uVar5 << 0x1f;
        uVar5 = uVar5 >> 1 | uVar8 << 0x1f;
        uVar8 = uVar7 >> 0xc;
      }
      uVar11 = -uVar12;
      uVar7 = (uVar3 - uVar5) - (uint)(uVar12 != 0);
      uVar4 = (uVar4 - uVar8) - (uint)(uVar3 <= uVar5 && (uint)(uVar12 == 0) <= uVar3 - uVar5);
      if (uVar4 == 0) {
        if ((uVar7 == 0) && (uVar11 == 0)) {
          return (double)CONCAT44(uVar4,uVar7);
        }
      }
      else if ((uVar4 & 0x100000) != 0) goto LAB_08023fe0;
      uVar12 = uVar12 * -2;
      uVar3 = uVar7 * 2 + (uint)CARRY4(uVar11,uVar11);
      for (uVar5 = uVar4 * 2 +
                   (uint)(CARRY4(uVar7,uVar7) || CARRY4(uVar7 * 2,(uint)CARRY4(uVar11,uVar11)));
          uVar12 = uVar12 + 1, (uVar5 & 0x100000) == 0; uVar5 = uVar5 * 2 + (uint)bVar14) {
        bVar14 = CARRY4(uVar3,uVar3);
        uVar3 = uVar3 * 2;
      }
      if (uVar12 < uVar9) {
        return (double)CONCAT44(uVar5 & 0xffefffff | (uVar10 - uVar12) * 0x100000,uVar3);
      }
      return (double)((ulonglong)(uVar6 & 0x80000000) << 0x20);
    }
    if ((int)uVar12 < 0x21) {
      uVar9 = uVar5 >> (uVar12 & 0xff);
      uVar13 = (uVar5 >> (uVar12 & 0x1f) | uVar5 << 0x20 - (uVar12 & 0x1f)) ^ uVar9;
      uVar6 = uVar8 >> (uVar12 & 0x1f) | uVar8 << 0x20 - (uVar12 & 0x1f);
      uVar5 = (uVar6 << (uVar12 & 0xff)) >> (uVar12 & 0xff);
      uVar6 = uVar9 ^ uVar6 ^ uVar5;
      uVar7 = (uVar3 - uVar6) - (uint)(uVar13 != 0);
      uVar4 = (uVar4 - uVar5) - (uint)(uVar3 <= uVar6 && (uint)(uVar13 == 0) <= uVar3 - uVar6);
    }
    else {
      uVar9 = uVar8 >> (uVar12 - 0x20 & 0xff);
      uVar6 = uVar12 - 0x20 & 0x1f;
      uVar13 = ((uVar8 >> uVar6 | uVar8 << 0x20 - uVar6) ^ uVar9) + (uint)(uVar5 != 0);
      uVar7 = (uVar3 - uVar9) - (uint)(uVar13 != 0);
      uVar4 = uVar4 - (uVar3 <= uVar9 && (uint)(uVar13 == 0) <= uVar3 - uVar9);
    }
    uVar11 = -uVar13;
    if ((uVar4 & 0x100000) == 0) {
      uVar10 = uVar10 - 1;
      bVar15 = CARRY4(uVar11,uVar11);
      uVar11 = uVar13 * -2;
      uVar3 = uVar7 * 2;
      bVar14 = CARRY4(uVar7,uVar7);
      uVar7 = uVar7 * 2 + (uint)bVar15;
      uVar4 = uVar4 * 2 + (uint)(bVar14 || CARRY4(uVar3,(uint)bVar15));
    }
LAB_08023fe0:
    bVar14 = 0x80000000 < uVar11 || uVar11 + 0x80000000 < (uint)((uVar7 & 1) != 0);
    return (double)CONCAT44(uVar4 + (uVar10 - 1) * 0x100000 + (uint)CARRY4(uVar7,(uint)bVar14),
                            uVar7 + bVar14);
  }
  bVar14 = uVar6 <= (uVar4 ^ 0x80000000);
  if ((uVar4 ^ 0x80000000) == uVar6) {
    bVar14 = uVar3 <= uVar5;
  }
  dVar1 = x;
  if (bVar14 && x != -y) {
    dVar1 = -y;
    y = x;
  }
  uVar4 = (uint)((ulonglong)y >> 0x20);
  uVar5 = SUB84(y,0);
  uVar6 = (uint)((ulonglong)dVar1 >> 0x20);
  uVar3 = SUB84(dVar1,0);
  uVar12 = (uVar6 & 0x7fffffff) >> 0x14;
  uVar9 = (uVar4 & 0x7fffffff) >> 0x14;
  if (uVar9 == 0) {
    return dVar1;
  }
  if ((uVar12 + 1 & 0x7ff) == 0) {
    return dVar1;
  }
  uVar12 = uVar12 - uVar9;
  if (0x35 < (int)uVar12) {
    return dVar1;
  }
  uVar4 = (uVar4 << 0xb | 0x80000000) >> 0xb;
  uVar9 = uVar6 >> 0x14;
  uVar6 = (int)(uVar6 << 0xb | 0x80000000) >> 0xb;
  if ((int)uVar12 < 0x20) {
    uVar7 = uVar5 >> (uVar12 & 0xff);
    uVar5 = (uVar5 >> (uVar12 & 0x1f) | uVar5 << 0x20 - (uVar12 & 0x1f)) ^ uVar7;
    uVar4 = uVar4 >> (uVar12 & 0x1f) | uVar4 << 0x20 - (uVar12 & 0x1f);
    uVar8 = (uVar4 << (uVar12 & 0xff)) >> (uVar12 & 0xff);
    uVar4 = uVar7 ^ uVar4 ^ uVar8;
    uVar12 = uVar3 + uVar4;
    uVar7 = uVar6 + uVar8 + (uint)CARRY4(uVar3,uVar4);
    if (!CARRY4(uVar6,uVar8) && !CARRY4(uVar6 + uVar8,(uint)CARRY4(uVar3,uVar4))) goto LAB_08023ed2;
  }
  else {
    uVar12 = uVar12 - 0x20;
    if (uVar12 != 0) {
      uVar7 = uVar4 >> (uVar12 & 0x1f);
      uVar8 = uVar4 << 0x20 - (uVar12 & 0x1f);
      uVar4 = uVar4 >> (uVar12 & 0xff);
      uVar5 = ((uVar7 | uVar8) ^ uVar4) + (uint)(uVar5 != 0);
    }
    uVar12 = uVar3 + uVar4;
    uVar7 = uVar6 + CARRY4(uVar3,uVar4);
    if (!CARRY4(uVar6,(uint)CARRY4(uVar3,uVar4))) goto LAB_08023ed2;
  }
  if ((uVar9 + 2 & 0x7ff) == 0) {
    return (double)((ulonglong)((uVar9 + 1) * 0x100000) << 0x20);
  }
  uVar5 = uVar12 * -0x80000000 + (uint)(uVar5 != 0);
  uVar12 = uVar12 >> 1 | uVar7 << 0x1f;
  uVar7 = uVar7 >> 1;
LAB_08023ed2:
  bVar14 = 0x80000000 < uVar5 || uVar5 + 0x80000000 < (uint)((uVar12 & 1) != 0);
  return (double)CONCAT44(uVar7 + (uVar9 + 1) * 0x100000 + (uint)CARRY4(uVar12,(uint)bVar14),
                          uVar12 + bVar14);
}


/* @08023ff2 app_DMA1_Channel4_5_6_7_trap WARN */

void __stdcall_softfp app_DMA1_Channel4_5_6_7_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08023ff4 f64_exp OK */

double __stdcall_softfp f64_exp(double x)

{
  if (((int)((ulonglong)x >> 0x20) << 1) >> 0x15 == -1) {
    if ((((ulonglong)x & 0xfffff00000000) == 0) && ((longlong)x < 0)) {
      return 0.0;
    }
  }
  else {
    x = f64_exp_scaled(x,(double)((ulonglong)DAT_08024018 << 0x20),0);
  }
  return x;
}


/* @0802401c app_lcd_init OK */

void __stdcall_softfp app_lcd_init(void)

{
  bool bVar1;
  uint *puVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  
  *DAT_0802410c = (uint)DAT_0802410c >> 0x15 | *DAT_0802410c;
  puVar2 = DAT_08024110;
  *DAT_08024110 = *DAT_08024110 & 0xfffffffe;
  bVar1 = false;
  for (bVar3 = 0; bVar3 < 0x10; bVar3 = bVar3 + 1) {
    *(undefined4 *)(DAT_08024114 + (uint)bVar3 * 4) = 0;
  }
  puVar2[2] = puVar2[2] | 4;
  puVar2[1] = DAT_08024118;
  *puVar2 = 0x4c;
  *puVar2 = *puVar2 | 1;
  uVar4 = get_tick_count();
  while (((puVar2[2] & 0x31) != 0x31 && (!bVar1))) {
    uVar5 = get_tick_count();
    if (DAT_0802411c <= uVar5 - uVar4) {
      bVar1 = true;
      uVar5 = diagnostic_get_count(0xd4);
      if (uVar5 < 10) {
        diagnostic_record(0xd4,0x83);
      }
    }
  }
  return;
}


/* @0802409c lcd_clear_all OK */

void __stdcall_softfp lcd_clear_all(void)

{
  undefined4 *puVar1;
  
  lcd_wait_update_idle();
  puVar1 = DAT_08024114;
  *DAT_08024114 = 0;
  puVar1[2] = 0;
  puVar1[4] = 0;
  puVar1[6] = 0;
  *DAT_08024120 = 1;
  return;
}


/* @080240b6 lcd_clear_keep_status_battery OK */

void __stdcall_softfp lcd_clear_keep_status_battery(void)

{
  uint *puVar1;
  
  lcd_wait_update_idle();
  puVar1 = DAT_08024114;
  *DAT_08024114 = DAT_08024124 & *DAT_08024114;
  puVar1[2] = puVar1[2] & 1;
  puVar1[4] = puVar1[4] & 1;
  puVar1[6] = puVar1[6] & 1;
  *DAT_08024120 = 1;
  return;
}


/* @080240e0 lcd_clear_digits OK */

void __stdcall_softfp lcd_clear_digits(void)

{
  uint *puVar1;
  uint uVar2;
  
  lcd_wait_update_idle();
  uVar2 = DAT_08024124;
  puVar1 = DAT_08024114;
  *DAT_08024114 = *DAT_08024114 & DAT_08024124;
  puVar1[2] = puVar1[2] & uVar2;
  puVar1[4] = uVar2 & puVar1[4];
  puVar1[6] = DAT_08024128 & puVar1[6];
  *DAT_08024120 = 1;
  return;
}


/* @0802412c lcd_draw_character OK */

void __stdcall_softfp lcd_draw_character(uchar ascii,uint position)

{
  uint *puVar1;
  undefined3 in_register_00000021;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0;
  lcd_wait_update_idle();
  puVar1 = DAT_08024530;
  if (position == 0) {
    uVar2 = 0x2000;
    uVar3 = 0x4000;
  }
  else if (position == 2) {
    uVar2 = 0x40;
    uVar3 = 0x400;
  }
  else if (position < 2) {
    uVar2 = 0x800;
    uVar3 = 0x1000;
  }
  else if (position == 3) {
    uVar2 = 2;
    uVar3 = 0x20;
  }
  switch(CONCAT31(in_register_00000021,ascii)) {
  case 0x2d:
    DAT_08024530[2] = uVar3 | DAT_08024530[2];
    break;
  case 0x30:
    *DAT_08024530 = *DAT_08024530 | uVar3 | uVar2;
    puVar1[2] = puVar1[2] | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x31:
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x32:
    *DAT_08024530 = uVar3 | uVar2 | *DAT_08024530;
    puVar1[2] = uVar3 | puVar1[2];
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x33:
    *DAT_08024530 = uVar3 | uVar2 | *DAT_08024530;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x34:
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[2] = uVar2 | uVar3 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x35:
    *DAT_08024530 = *DAT_08024530 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x36:
    *DAT_08024530 = *DAT_08024530 | uVar2;
    puVar1[2] = puVar1[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x37:
    *DAT_08024530 = uVar2 | uVar3 | *DAT_08024530;
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x38:
    uVar3 = uVar3 | uVar2;
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x39:
    *DAT_08024530 = *DAT_08024530 | uVar3 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x41:
  case 0x61:
    uVar3 = uVar3 | uVar2;
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x42:
  case 0x62:
    DAT_08024530[2] = DAT_08024530[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x43:
  case 99:
    *DAT_08024530 = *DAT_08024530 | uVar2;
    puVar1[2] = puVar1[2] | uVar2;
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x44:
  case 100:
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[2] = puVar1[2] | uVar3;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x45:
  case 0x65:
    *DAT_08024530 = *DAT_08024530 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x46:
  case 0x66:
    *DAT_08024530 = *DAT_08024530 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x47:
  case 0x67:
    *DAT_08024530 = *DAT_08024530 | uVar2;
    puVar1[2] = puVar1[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x48:
  case 0x68:
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[2] = puVar1[2] | uVar3 | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    break;
  case 0x49:
  case 0x69:
    DAT_08024530[2] = DAT_08024530[2] | uVar2;
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x4a:
  case 0x6a:
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x4c:
  case 0x6c:
    DAT_08024530[2] = DAT_08024530[2] | uVar2;
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x4e:
  case 0x6e:
    DAT_08024530[2] = DAT_08024530[2] | uVar3;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    break;
  case 0x4f:
  case 0x6f:
    DAT_08024530[2] = DAT_08024530[2] | uVar3;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x50:
  case 0x70:
    *DAT_08024530 = *DAT_08024530 | uVar3 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x51:
  case 0x71:
    *DAT_08024530 = *DAT_08024530 | uVar2 | uVar3;
    puVar1[2] = uVar2 | uVar3 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    break;
  case 0x52:
  case 0x72:
    DAT_08024530[2] = uVar3 | DAT_08024530[2];
    puVar1[4] = uVar2 | puVar1[4];
    break;
  case 0x53:
  case 0x73:
    *DAT_08024530 = *DAT_08024530 | uVar2;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x54:
  case 0x74:
    DAT_08024530[2] = uVar3 | uVar2 | DAT_08024530[2];
    puVar1[4] = puVar1[4] | uVar2;
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x55:
  case 0x75:
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[2] = puVar1[2] | uVar2;
    puVar1[4] = uVar3 | uVar2 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x59:
  case 0x79:
    *DAT_08024530 = *DAT_08024530 | uVar3;
    puVar1[2] = uVar3 | uVar2 | puVar1[2];
    puVar1[4] = uVar3 | puVar1[4];
    puVar1[6] = uVar2 | puVar1[6];
    break;
  case 0x5f:
    DAT_08024530[6] = uVar2 | DAT_08024530[6];
  }
  *DAT_080247b4 = 1;
  return;
}


/* @08024534 lcd_show_text4 OK */

void __stdcall_softfp lcd_show_text4(char *text)

{
  uint uVar1;
  
  uVar1 = 0;
  lcd_clear_digits();
  do {
    lcd_draw_character(text[uVar1],3 - uVar1 & 0xff);
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      return;
    }
  } while (text[uVar1] != '\0');
  return;
}


/* @0802455c lcd_show_error_code OK */

void __stdcall_softfp lcd_show_error_code(uint code)

{
  lcd_draw_number(code,0);
  if (code < 10) {
    lcd_draw_character('0',1);
  }
  if (code < 100) {
    lcd_draw_character('0',2);
  }
  lcd_draw_character('E',3);
  return;
}


/* @08024588 lcd_draw_number OK */

void __stdcall_softfp lcd_draw_number(int value,uint decimals)

{
  bool bVar1;
  uint uVar2;
  ulonglong uVar3;
  
  uVar2 = 0;
  bVar1 = false;
  lcd_clear_digits();
  if (value < 0) {
    bVar1 = true;
    value = -value;
  }
  do {
    uVar3 = unsigned_divmod(value & 0xffff,10);
    lcd_draw_character((char)(uVar3 >> 0x20) + '0',uVar2 & 0xff);
    uVar3 = signed_divmod((int)(short)value,10);
    value = (int)uVar3;
    uVar2 = (uVar2 & 0xff) + 1;
    if (((short)uVar3 < 1) && (decimals < (uVar2 & 0xff))) break;
  } while ((uVar2 & 0xff) < 4);
  if (decimals == 1) {
    DAT_080248c4[4] = (uint)DAT_080248c4 >> 0x12 | DAT_080248c4[4];
  }
  else if (decimals == 2) {
    DAT_080248c4[4] = (uint)DAT_080248c4 >> 0x14 | DAT_080248c4[4];
  }
  if (bVar1) {
    uVar2 = uVar2 & 0xff;
    if (uVar2 == 1) {
      *DAT_080248c4 = (uint)DAT_080248c4 >> 0x12 | *DAT_080248c4;
      return;
    }
    if (uVar2 != 0) {
      if (uVar2 != 3) {
        if (uVar2 < 3) {
          *DAT_080248c4 = (uint)DAT_080248c4 >> 0x14 | *DAT_080248c4;
          return;
        }
        return;
      }
      *DAT_080248c4 = *DAT_080248c4 | 0x20;
    }
  }
  return;
}


/* @08024640 lcd_set_symbol OK */

void __stdcall_softfp lcd_set_symbol(uint symbol)

{
  uint *puVar1;
  
  lcd_wait_update_idle();
  puVar1 = DAT_080248c8;
  switch(symbol) {
  case 0:
    DAT_080248c8[4] = (uint)DAT_080248c8 >> 0xf | DAT_080248c8[4];
    break;
  case 1:
    DAT_080248c8[6] = (uint)DAT_080248c8 >> 0xf | DAT_080248c8[6];
    break;
  case 2:
    DAT_080248c8[6] = (uint)DAT_080248c8 >> 0x10 | DAT_080248c8[6];
    break;
  case 3:
    *DAT_080248c8 = *DAT_080248c8 | 1;
    break;
  case 4:
    *DAT_080248c8 = (uint)DAT_080248c8 >> 0xf | *DAT_080248c8;
    break;
  case 5:
    DAT_080248c8[2] = (uint)DAT_080248c8 >> 0xf | DAT_080248c8[2];
    break;
  case 6:
    DAT_080248c8[2] = DAT_080248c8[2] & 0xfffffffe;
    puVar1[4] = puVar1[4] | 1;
    puVar1[6] = puVar1[6] | 1;
    break;
  case 7:
    DAT_080248c8[2] = DAT_080248c8[2] | 1;
    puVar1[4] = puVar1[4] & 0xfffffffe;
    puVar1[6] = puVar1[6] | 1;
    break;
  case 8:
    DAT_080248c8[6] = (uint)DAT_080248c8 >> 0x14 | DAT_080248c8[6];
    break;
  case 9:
    DAT_080248c8[6] = (uint)DAT_080248c8 >> 0x12 | DAT_080248c8[6];
  }
  *DAT_080247b4 = 1;
  return;
}


/* @080246f8 lcd_clear_symbol OK */

void __stdcall_softfp lcd_clear_symbol(uint symbol)

{
  uint *puVar1;
  
  lcd_wait_update_idle();
  puVar1 = DAT_080248c8;
  switch(symbol) {
  case 0:
    DAT_080248c8[4] = DAT_080248cc & DAT_080248c8[4];
    break;
  case 1:
    DAT_080248c8[6] = DAT_080248cc & DAT_080248c8[6];
    break;
  case 2:
    DAT_080248c8[6] = DAT_080248d0 & DAT_080248c8[6];
    break;
  case 3:
    *DAT_080248c8 = *DAT_080248c8 & 0xfffffffe;
    break;
  case 4:
    *DAT_080248c8 = DAT_080248cc & *DAT_080248c8;
    break;
  case 5:
    DAT_080248c8[2] = DAT_080248cc & DAT_080248c8[2];
    break;
  case 6:
  case 7:
    DAT_080248c8[2] = DAT_080248c8[2] & 0xfffffffe;
    puVar1[4] = puVar1[4] & 0xfffffffe;
    puVar1[6] = puVar1[6] & 0xfffffffe;
    break;
  case 8:
    DAT_080248c8[6] = DAT_080248d4 & DAT_080248c8[6];
    break;
  case 9:
    DAT_080248c8[6] = DAT_080248d8 & DAT_080248c8[6];
  }
  *DAT_080247b4 = 1;
  return;
}


/* @08024794 lcd_request_update OK */

void __stdcall_softfp lcd_request_update(void)

{
  int *piVar1;
  
  piVar1 = DAT_080247b4;
  if ((*DAT_080248dc << 0x1f < 0) && (*DAT_080247b4 == 1)) {
    DAT_080248dc[2] = DAT_080248dc[2] | 4;
    *piVar1 = 0;
  }
  return;
}


/* @080247b8 lcd_show_fault_pc_bits OK */

void __stdcall_softfp lcd_show_fault_pc_bits(uint stacked_pc)

{
  uint *puVar1;
  uint uVar2;
  uint dividend;
  uint uVar3;
  ulonglong uVar4;
  uint local_18;
  
  puVar1 = DAT_080248e0;
  dividend = 0;
  for (uVar2 = 0; ((int)(*DAT_080248e0 << 0x1d) < 0 && (uVar2 < DAT_080248e4)); uVar2 = uVar2 + 1) {
  }
  DAT_080248e0[3] = DAT_080248e8 & DAT_080248e0[3];
  puVar1[5] = puVar1[5] & 1;
  puVar1[7] = puVar1[7] & 1;
  puVar1[9] = puVar1[9] & 1;
  puVar1[9] = (uint)puVar1 >> 0x10 | puVar1[9];
  local_18 = stacked_pc;
  for (; dividend < 0x1c; dividend = dividend + 1) {
    if (dividend < 0x15) {
      if (dividend < 0xe) {
        if (dividend < 7) {
          uVar3 = (uint)puVar1 >> 0x11;
          uVar2 = (uint)puVar1 >> 0x10;
        }
        else {
          uVar3 = (uint)puVar1 >> 0x13;
          uVar2 = (uint)puVar1 >> 0x12;
        }
      }
      else {
        uVar3 = 0x40;
        uVar2 = (uint)puVar1 >> 0x14;
      }
    }
    else {
      uVar3 = 2;
      uVar2 = 0x20;
    }
    if ((int)(local_18 << 0x1f) < 0) {
      uVar4 = unsigned_divmod(dividend,7);
      switch((int)(uVar4 >> 0x20)) {
      case 0:
        puVar1[5] = uVar2 | puVar1[5];
        break;
      case 1:
        puVar1[7] = uVar2 | puVar1[7];
        break;
      case 2:
        puVar1[9] = uVar3 | puVar1[9];
        break;
      case 3:
        puVar1[7] = uVar3 | puVar1[7];
        break;
      case 4:
        puVar1[5] = uVar3 | puVar1[5];
        break;
      case 5:
        puVar1[3] = uVar3 | puVar1[3];
        break;
      case 6:
        puVar1[3] = uVar2 | puVar1[3];
      }
    }
    local_18 = local_18 >> 1;
  }
  *puVar1 = *puVar1 | 4;
  return;
}


/* @08024892 lcd_wait_update_idle OK */

void __stdcall_softfp lcd_wait_update_idle(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = get_tick_count();
  do {
    if (-1 < *DAT_080248e0 << 0x1d) {
      return;
    }
    uVar2 = get_tick_count();
  } while (uVar2 - uVar1 < DAT_080248ec);
  uVar1 = diagnostic_get_count(0xd4);
  if (uVar1 < 10) {
    diagnostic_record(0xd4,0x370);
  }
  return;
}


/* @080248f0 flash_erase_pages OK */

int __stdcall_softfp flash_erase_pages(uint *request,uint *error_page)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint address;
  
  iVar1 = DAT_080249cc;
  if (*(int *)(DAT_080249cc + 0x10) == 1) {
    return 2;
  }
  *(undefined4 *)(DAT_080249cc + 0x10) = 1;
  iVar3 = flash_wait_operation(DAT_080249d0);
  if (iVar3 == 0) {
    *error_page = 0xffffffff;
    for (address = request[1]; address < request[2] * 0x80 + request[1]; address = address + 0x80) {
      flash_begin_page_erase(address);
      iVar3 = flash_wait_operation(DAT_080249d0);
      puVar2 = DAT_080249d4;
      *DAT_080249d4 = *DAT_080249d4 & 0xfffffff7;
      *puVar2 = DAT_080249d8 & *puVar2;
      if (iVar3 != 0) {
        *error_page = address;
        break;
      }
    }
  }
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return iVar3;
}


/* @08024956 eeprom_unlock OK */

int __stdcall_softfp eeprom_unlock(void)

{
  int *piVar1;
  
  piVar1 = DAT_080249d4;
  if (*DAT_080249d4 << 0x1f < 0) {
    DAT_080249d4[2] = DAT_080249dc;
    piVar1[2] = DAT_08024a0c;
    return 0;
  }
  return 1;
}


/* @0802496e eeprom_lock OK */

int __stdcall_softfp eeprom_lock(void)

{
  *DAT_080249d4 = *DAT_080249d4 | 1;
  return 0;
}


/* @0802497c eeprom_program OK */

int __stdcall_softfp eeprom_program(uint operation,uint *address,uint value)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_080249cc;
  if (*(int *)(DAT_080249cc + 0x10) == 1) {
    return 2;
  }
  *(undefined4 *)(DAT_080249cc + 0x10) = 1;
  iVar2 = flash_wait_operation(DAT_08024a10);
  if (iVar2 == 0) {
    *(undefined4 *)(iVar1 + 0x14) = 0;
    if (operation == 2) {
      *address = value;
    }
    else if (operation == 1) {
      *(short *)address = (short)value;
    }
    else if (operation == 0) {
      *(char *)address = (char)value;
    }
    else {
      iVar2 = 1;
    }
    if (iVar2 == 0) {
      iVar2 = flash_wait_operation(DAT_08024a10);
    }
  }
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return iVar2;
}


/* @080249e0 flash_begin_page_erase OK */

void __stdcall_softfp flash_begin_page_erase(uint address)

{
  uint *puVar1;
  
  *(undefined4 *)(DAT_08024a08 + 0x14) = 0;
  puVar1 = DAT_08024a14;
  *DAT_08024a14 = (uint)DAT_08024a14 >> 0x15 | *DAT_08024a14;
  *puVar1 = *puVar1 | 8;
  *(undefined4 *)(address & 0xffffff80) = 0;
  return;
}


/* @08024a18 delay_ticks OK */

void __stdcall_softfp delay_ticks(uint ticks)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = get_tick_count();
  do {
    uVar2 = get_tick_count();
  } while (uVar2 - uVar1 < ticks);
  return;
}


/* @08024a30 flash_program_operation OK */

int __stdcall_softfp flash_program_operation(uint operation,uint *address,uint value)

{
  int iVar1;
  uint timeout;
  int iVar2;
  
  iVar1 = DAT_08024b04;
  if (*(int *)(DAT_08024b04 + 0x10) == 1) {
    return 2;
  }
  *(undefined4 *)(DAT_08024b04 + 0x10) = 1;
  timeout = DAT_08024bb0;
  iVar2 = flash_wait_operation(DAT_08024bb0);
  if (iVar2 == 0) {
    *(undefined4 *)(iVar1 + 0x14) = 0;
    *address = value;
    iVar2 = flash_wait_operation(timeout);
  }
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return iVar2;
}


/* @08024a62 flash_program_unlock OK */

int __stdcall_softfp flash_program_unlock(void)

{
  int *piVar1;
  
  piVar1 = DAT_08024bb4;
  if (*DAT_08024bb4 << 0x1e < 0) {
    if (*DAT_08024bb4 << 0x1f < 0) {
      DAT_08024bb4[2] = DAT_08024bb8;
      piVar1[2] = DAT_08024bbc;
    }
    piVar1[3] = DAT_08024bc0;
    piVar1[3] = DAT_08024bc4;
    return 0;
  }
  return 1;
}


/* @08024a88 flash_program_lock OK */

int __stdcall_softfp flash_program_lock(void)

{
  *DAT_08024bb4 = *DAT_08024bb4 | 2;
  return 0;
}


/* @08024a96 flash_wait_operation OK */

int __stdcall_softfp flash_wait_operation(uint timeout)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = get_tick_count();
  while (puVar1 = DAT_08024bcc, (int)(*DAT_08024bcc << 0x1f) < 0) {
    if ((timeout != 0xffffffff) &&
       ((timeout == 0 || (uVar3 = get_tick_count(), timeout < uVar3 - uVar2)))) {
      return 3;
    }
  }
  if ((*DAT_08024bcc & 2) != 0) {
    *DAT_08024bcc = 2;
  }
  if (((((-1 < (int)(*puVar1 << 0x17)) && (-1 < (int)(*puVar1 << 0x16))) &&
       (-1 < (int)(*puVar1 << 0x15))) &&
      ((-1 < (int)(*puVar1 << 0x14) && (-1 < (int)(*puVar1 << 0x12))))) &&
     ((-1 < (int)(*puVar1 << 0xe) && (-1 < (int)(*puVar1 << 0xf))))) {
    return 0;
  }
  app_flash_collect_errors();
  return 1;
}


/* @08024b08 app_flash_collect_errors OK */

void __stdcall_softfp app_flash_collect_errors(void)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = DAT_08024bcc;
  iVar1 = DAT_08024bc8;
  uVar3 = 0;
  if ((*DAT_08024bcc & 0x100) != 0) {
    *(uint *)(DAT_08024bc8 + 0x14) = *(uint *)(DAT_08024bc8 + 0x14) | 2;
    uVar3 = 0x100;
  }
  if ((*puVar2 & (uint)puVar2 >> 0x15) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 1;
    uVar3 = (uint)puVar2 >> 0x15 | uVar3;
  }
  if ((*puVar2 & (uint)puVar2 >> 0x14) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 8;
    uVar3 = (uint)puVar2 >> 0x14 | uVar3;
  }
  uVar4 = (uint)puVar2 >> 0x13;
  if ((*puVar2 & uVar4) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 4;
    uVar3 = uVar4 | uVar3;
  }
  if ((*puVar2 & uVar4 << 2) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x10;
    uVar3 = uVar4 << 2 | uVar3;
  }
  if ((int)(*puVar2 << 0xe) < 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x20;
    uVar3 = uVar3 | 0x20;
  }
  if ((*puVar2 & 0x10000) != 0) {
    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x40;
    uVar3 = uVar3 | 0x10000;
  }
  *puVar2 = uVar3;
  return;
}


/* @08024bd0 config_parser_init OK */

void __stdcall_softfp config_parser_init(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_08024bf0;
  *(undefined4 *)(DAT_08024bf0 + 0x1c) = 0xffffffff;
  *(undefined4 *)(puVar1 + 0x20) = 9;
  *(undefined4 *)(puVar1 + 0x24) = 0;
  *puVar1 = 0;
  *(undefined4 *)(puVar1 + 0x28) = 0;
  *(undefined4 *)(puVar1 + 0x2c) = 0;
  *(undefined4 *)(puVar1 + 0x30) = 0;
  *(undefined4 *)(puVar1 + 0x34) = 0;
  *(undefined4 *)(puVar1 + 0x38) = 0;
  return;
}


/* @08024bf4 config_parse OK */

void __stdcall_softfp config_parse(byte *data,uint length)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  L434_LogPage *pLVar5;
  uint uVar6;
  uint uVar7;
  uint *address;
  longlong lVar8;
  ulonglong uVar9;
  uint local_48;
  int local_44;
  byte *local_40;
  byte *local_3c;
  uint local_38;
  byte abStack_34 [32];
  
  local_44 = 0;
  local_48 = 0xffffffff;
  uVar7 = 0;
  mem_fill_aligned(abStack_34,0x1b,0);
  iVar1 = DAT_08024eec;
  local_40 = data;
  local_38 = length;
  while ((uVar7 < local_38 && (local_44 == 0))) {
    switch(*(undefined4 *)(iVar1 + 0x24)) {
    case 0:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(iVar1 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      if ((iVar2 == 0x1a) || (local_40[uVar7] == 10)) {
        format_to_string((char *)abStack_34,DAT_08024f7c);
        uVar3 = string_length((char *)abStack_34);
        uVar6 = DAT_08024f80;
        local_3c = abStack_34;
        iVar2 = usb_frame_payload_matches(DAT_08024f80,local_3c,uVar3);
        if (iVar2 == 1) {
          *(undefined4 *)(iVar1 + 0x38) = 1;
          *(undefined4 *)(iVar1 + 0x24) = 1;
        }
        else {
          format_to_string((char *)abStack_34,DAT_08024f84);
          uVar3 = string_length((char *)abStack_34);
          iVar2 = usb_frame_payload_matches(uVar6,local_3c,uVar3);
          if (iVar2 == 1) {
            *(undefined4 *)(iVar1 + 0x38) = 0;
            *(undefined4 *)(iVar1 + 0x24) = 1;
          }
          else {
            local_44 = 1;
          }
        }
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
      if (0x19 < *(uint *)(iVar1 + 0x28)) {
        *(undefined4 *)(iVar1 + 0x28) = 0x1a;
      }
      break;
    case 1:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(iVar1 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      uVar6 = DAT_08024fe4;
      if ((iVar2 == 0x1b) || (local_40[uVar7] == 10)) {
        iVar2 = usb_frame_payload_matches(DAT_08024fe4,DAT_08024fe8,0x14);
        iVar4 = usb_frame_payload_matches(uVar6,DAT_08024fec,0x14);
        if (((*(int *)(iVar1 + 0x38) == 1) && (iVar2 == 1)) ||
           ((*(int *)(iVar1 + 0x38) == 0 && (iVar4 == 1)))) {
          *(undefined4 *)(iVar1 + 0x24) = 2;
        }
        else {
          local_44 = 1;
        }
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
      if (0x19 < *(uint *)(iVar1 + 0x28)) {
        *(undefined4 *)(iVar1 + 0x28) = 0x1a;
      }
      break;
    case 2:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(iVar1 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      if ((iVar2 == 7) || (local_40[uVar7] == 10)) {
        iVar2 = usb_frame_matches(DAT_08025040,0);
        if (iVar2 == 1) {
          *(undefined4 *)(iVar1 + 0x24) = 3;
        }
        else {
          local_44 = 1;
        }
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
      break;
    case 3:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(iVar1 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      if (iVar2 == 7) {
        usb_classify_frame(&local_48,&local_44);
        if (local_48 == DAT_08025048) {
          uVar6 = *(uint *)(iVar1 + 0x1c);
          if (((uVar6 == DAT_08025044) || (uVar6 == DAT_0802504c)) || (uVar6 == DAT_08025050)) {
            uVar7 = uVar7 - 7;
            *(undefined4 *)(iVar1 + 0x24) = 5;
          }
          else {
            local_44 = 1;
          }
        }
        else if (((local_48 == DAT_08025044) || (local_48 == DAT_0802504c)) ||
                (local_48 == DAT_08025050)) {
          *(uint *)(iVar1 + 0x1c) = local_48;
          *(undefined4 *)(iVar1 + 0x24) = 3;
        }
        else if (local_48 == DAT_080250d4) {
          if (*(int *)(iVar1 + 0x20) == 6) {
            uVar6 = *(uint *)(iVar1 + 0x1c);
            if (uVar6 == DAT_08025044) {
              iVar2 = device_record_check_and_merge(DAT_080250e0);
              if (iVar2 == 0) {
                local_44 = 1;
              }
              else if (*(uint *)(DAT_080250f0 + 0xc4) < DAT_080250f4) {
                device_record_update_word_crc
                          ((uint *)(DAT_080250f0 + 0xc4),*(uint *)(DAT_080250f0 + 0x80));
              }
            }
            else if ((uVar6 == DAT_0802504c) || (uVar6 == DAT_08025050)) {
              iVar4 = profile_validate_and_store_part(DAT_080250e0,(uint)(uVar6 == DAT_08025050));
              iVar2 = DAT_080250f8;
              if (iVar4 == 0) {
                local_44 = 1;
              }
              else {
                address = (uint *)(DAT_080250f8 + 0x108);
                if ((*address != 2) && (*DAT_080250e4 == 0)) {
                  state_reset_with_rtc();
                  usb_set_report_pending();
                  state_update_word_and_crc(address,2);
                  state_update_word_and_crc((uint *)(iVar2 + 0x10c),3);
                }
                lVar8 = rtc_read_time((longlong *)0x0);
                iVar2 = DAT_080250f0;
                device_record_update_word_crc((uint *)(DAT_080250f0 + 0x8c),(uint)lVar8);
                device_record_update_word_crc((uint *)(iVar2 + 0x90),*(int *)(iVar2 + 0x90) + 1);
              }
            }
          }
          else {
            local_44 = 1;
          }
        }
        else if (local_48 == DAT_080250fc) {
          diagnostic_init();
        }
        else if (local_48 == DWORD_0802513c) {
          log_init_pages();
        }
        else if (local_48 == DWORD_08025140) {
          *(dword *)(iVar1 + 0x2c) = DWORD_08025144;
          *(undefined4 *)(iVar1 + 0x30) = 0x100;
        }
        else if (local_48 == DAT_08025148) {
          *(int *)(iVar1 + 0x2c) = DAT_080250f0;
          *(undefined4 *)(iVar1 + 0x30) = 0x180;
        }
        else if (local_48 == DAT_08025188) {
          *(undefined4 *)(iVar1 + 0x2c) = DAT_0802518c;
          *(undefined4 *)(iVar1 + 0x30) = 0x100;
        }
        else if (local_48 == DAT_08025190) {
          *(int *)(iVar1 + 0x2c) = DAT_080250f8;
          *(undefined4 *)(iVar1 + 0x30) = 0x180;
        }
        else if (local_48 == DAT_080251d4) {
          *(undefined4 *)(iVar1 + 0x2c) = DAT_080251d8;
          *(undefined4 *)(iVar1 + 0x30) = 0x300;
        }
        else if (local_48 == DAT_080251dc) {
          *(undefined4 *)(iVar1 + 0x2c) = DAT_080251e0;
          *(undefined4 *)(iVar1 + 0x30) = 0xa00;
        }
        else if (local_48 == DAT_080251e4) {
          pLVar5 = log_page_address(0);
          *(L434_LogPage **)(iVar1 + 0x2c) = pLVar5;
          *(undefined4 *)(iVar1 + 0x30) = 0x1000;
        }
        else if (local_48 == DAT_080251e8) {
          pLVar5 = log_page_address(0x10);
          *(L434_LogPage **)(iVar1 + 0x2c) = pLVar5;
          *(undefined4 *)(iVar1 + 0x30) = 0x1000;
        }
        else if (local_48 == DAT_080251ec) {
          pLVar5 = log_page_address(0x20);
          *(L434_LogPage **)(iVar1 + 0x2c) = pLVar5;
          *(undefined4 *)(iVar1 + 0x30) = 0x1000;
        }
        else if (local_48 == DAT_080251f0) {
          pLVar5 = log_page_address(0x30);
          *(L434_LogPage **)(iVar1 + 0x2c) = pLVar5;
          *(undefined4 *)(iVar1 + 0x30) = 0x1000;
        }
        else if (local_48 == DAT_080251f4) {
          pLVar5 = log_page_address(0x40);
          *(L434_LogPage **)(iVar1 + 0x2c) = pLVar5;
          *(undefined4 *)(iVar1 + 0x30) = 0x1000;
        }
        else if ((local_48 & DAT_080251f8) == DAT_080251f8) {
          uVar9 = signed_divmod((local_48 >> 0x18) - 1 & 0xff,DAT_080251fc >> 0xc & 0xff);
          pLVar5 = log_page_address((uint)(byte)(uVar9 >> 0x20) << 4);
          *(L434_LogPage **)(iVar1 + 0x2c) = pLVar5;
          *(undefined4 *)(iVar1 + 0x30) = 0x1000;
        }
        else if (local_48 == DAT_08025200) {
          event_trigger_exti21();
        }
        else if (local_48 == DAT_08025204) {
          lVar8 = rtc_read_time((longlong *)0x0);
          state_update_word_and_crc(DAT_08025208,(uint)lVar8);
          rtc_reconfigure_clocks();
          app_mark_boot_request();
          disableIRQinterrupts();
          app_request_reset();
        }
        else if (local_48 == DAT_0802520c) {
          uVar7 = uVar7 - 7;
          *(undefined4 *)(iVar1 + 0x24) = 8;
        }
        else if (local_48 == DAT_08025210) {
          local_44 = 1;
        }
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
      break;
    case 4:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(DAT_08025214 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      if (*(int *)(iVar1 + 0x34) + 10 == iVar2) {
        usb_check_block_framing(&local_44);
        *(undefined4 *)(iVar1 + 0x24) = 6;
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
      if (DAT_0802533c <= *(uint *)(iVar1 + 0x28)) {
        *(uint *)(iVar1 + 0x28) = DAT_0802533c;
      }
      break;
    case 5:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(iVar1 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      if (iVar2 == 10) {
        usb_parse_block_length(&local_44);
        uVar7 = uVar7 - 10;
        *(undefined4 *)(iVar1 + 0x24) = 4;
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
      break;
    case 6:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(iVar1 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      if (iVar2 == 0xb) {
        usb_check_block_crc(&local_44);
        *(undefined4 *)(iVar1 + 0x20) = 6;
        *(undefined4 *)(iVar1 + 0x24) = 3;
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
      break;
    default:
      local_44 = 1;
      diagnostic_record(0xce,0x33c);
      break;
    case 8:
      iVar2 = *(int *)(iVar1 + 0x28);
      *(byte *)(iVar1 + iVar2) = local_40[uVar7];
      iVar2 = iVar2 + 1;
      *(int *)(iVar1 + 0x28) = iVar2;
      if (iVar2 == 0xb) {
        usb_apply_rtc_frame();
        *(undefined4 *)(iVar1 + 0x24) = 3;
        *(undefined4 *)(iVar1 + 0x28) = 0;
      }
    }
    if (local_44 == 1) {
      *(undefined4 *)(iVar1 + 0x38) = 0;
      *(undefined4 *)(iVar1 + 0x24) = 0;
      *(undefined4 *)(iVar1 + 0x28) = 0;
    }
    uVar7 = uVar7 + 1;
  }
  return;
}


/* @080250d8 usb_response_data OK */

byte * __stdcall_softfp usb_response_data(void)

{
  return *(byte **)(DWORD_080253bc + 0x2c);
}


/* @080250e8 usb_response_size OK */

uint __stdcall_softfp usb_response_size(void)

{
  return *(uint *)(DWORD_080253bc + 0x30);
}


/* @08025100 usb_frame_matches OK */

int __stdcall_softfp usb_frame_matches(uint tag,uint length)

{
  dword dVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  dVar1 = DWORD_080253bc;
  iVar4 = 0;
  if ((((length + 7 == *(int *)(DWORD_080253bc + 0x28)) &&
       (uVar2 = read_word_at_index((void *)DWORD_080253bc,0), tag == uVar2)) &&
      (*(char *)(dVar1 + 4) == ' ')) &&
     ((iVar3 = dVar1 + *(int *)(dVar1 + 0x28), *(char *)(iVar3 + -2) == '\r' &&
      (*(char *)(iVar3 + -1) == '\n')))) {
    iVar4 = 1;
  }
  return iVar4;
}


/* @0802514c usb_frame_payload_matches OK */

int __stdcall_softfp usb_frame_payload_matches(uint tag,byte *expected,uint length)

{
  byte bVar1;
  int iVar2;
  uint index;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = usb_frame_matches(tag,length);
  if (iVar2 == 1) {
    iVar3 = 1;
    for (index = 0; index < length; index = index + 1) {
      bVar1 = read_byte_at_index(expected,index);
      if (bVar1 != *(byte *)(DWORD_080253bc + index + 5)) {
        return 0;
      }
    }
  }
  return iVar3;
}


/* @08025194 usb_check_block_crc OK */

void __stdcall_softfp usb_check_block_crc(int *error)

{
  dword dVar1;
  uint uVar2;
  int iVar3;
  
  dVar1 = DWORD_080253bc;
  uVar2 = crc32_words(DAT_08025384,*(uint *)(DWORD_080253bc + 0x34));
  *error = 1;
  iVar3 = usb_frame_matches(DWORD_080253c0,4);
  if ((iVar3 == 1) &&
     (uVar2 == ((uint)*(byte *)(dVar1 + 5) |
               (uint)*(byte *)(dVar1 + 6) << 8 |
               (uint)*(byte *)(dVar1 + 7) << 0x10 | (uint)*(byte *)(dVar1 + 8) << 0x18))) {
    *error = 0;
  }
  return;
}


/* @08025218 usb_classify_frame OK */

void __stdcall_softfp usb_classify_frame(uint *tag,int *error)

{
  dword dVar1;
  uint uVar2;
  
  dVar1 = DWORD_080253bc;
  uVar2 = read_word_at_index((void *)DWORD_080253bc,0);
  *tag = 0xffffffff;
  *error = 1;
  if (((*(int *)(dVar1 + 0x28) == 7) && (*(char *)(dVar1 + 4) == ' ')) &&
     (((((uVar2 == DWORD_080253c4 ||
         (((((uVar2 == DWORD_080253c8 || (uVar2 == DWORD_080253cc)) || (uVar2 == DWORD_080253d0)) ||
           ((uVar2 == DWORD_080253c0 || (uVar2 == DWORD_080253d4)))) || (uVar2 == DWORD_080253d8))))
        || (((uVar2 == DWORD_080253dc || (uVar2 == DWORD_080253e0)) || (uVar2 == DWORD_080253e4))))
       || (((((uVar2 == DWORD_080253e8 || (uVar2 == DWORD_080253ec)) || (uVar2 == DWORD_080253f0))
            || ((uVar2 == DWORD_080253f4 || (uVar2 == DWORD_080253f8)))) ||
           ((uVar2 == DWORD_080253fc ||
            ((uVar2 == DWORD_08025400 || ((DWORD_08025404 & uVar2) == DWORD_08025404)))))))) ||
      ((*(int *)(dVar1 + 0x38) == 1 &&
       ((((uVar2 == DAT_08025408 || (uVar2 == DAT_0802540c)) || (uVar2 == DAT_08025410)) ||
        (((uVar2 == DAT_08025414 || (uVar2 == DAT_08025418)) ||
         (((uVar2 == DAT_0802541c || ((uVar2 == DAT_08025420 || (uVar2 == DAT_08025424)))) ||
          (uVar2 == DAT_08025428)))))))))))) {
    *tag = uVar2;
    *error = 0;
  }
  return;
}


/* @080252f2 usb_check_block_framing OK */

void __stdcall_softfp usb_check_block_framing(int *error)

{
  dword dVar1;
  void *pvVar2;
  uint uVar3;
  
  *error = 1;
  pvVar2 = DAT_0802542c;
  dVar1 = DWORD_080253bc;
  if (*(int *)(DWORD_080253bc + 0x34) + 10 == *(int *)(DWORD_080253bc + 0x28)) {
    uVar3 = read_word_at_index(DAT_0802542c,0);
    if ((((uVar3 == DWORD_080253d0) && (*(char *)((int)pvVar2 + 4) == ' ')) &&
        (*(char *)((int)pvVar2 + 7) == ':')) &&
       ((*(char *)((int)pvVar2 + *(int *)(dVar1 + 0x28) + -2) == '\r' &&
        (*(char *)((int)pvVar2 + *(int *)(dVar1 + 0x28) + -1) == '\n')))) {
      *error = 0;
    }
  }
  return;
}


/* @08025340 usb_parse_block_length OK */

void __stdcall_softfp usb_parse_block_length(int *error)

{
  dword base;
  uint uVar1;
  
  *error = 1;
  base = DWORD_080253bc;
  *(undefined4 *)(DWORD_080253bc + 0x34) = 0;
  uVar1 = read_word_at_index((void *)base,0);
  if ((((uVar1 == DWORD_080253d0) && (*(char *)(base + 4) == ' ')) && (*(char *)(base + 7) == ':'))
     && ((int)(uint)*(ushort *)(base + 5) < DAT_08025430)) {
    *error = 0;
    *(uint *)(base + 0x34) = (uint)*(ushort *)(base + 5);
  }
  return;
}


/* @08025388 usb_apply_rtc_frame OK */

void __stdcall_softfp usb_apply_rtc_frame(void)

{
  int iVar1;
  uint seconds;
  
  seconds = (uint)*(byte *)(DWORD_080253bc + 5) |
            (uint)*(byte *)(DWORD_080253bc + 6) << 8 |
            (uint)*(byte *)(DWORD_080253bc + 7) << 0x10 |
            (uint)*(byte *)(DWORD_080253bc + 8) << 0x18;
  iVar1 = usb_frame_matches(DAT_08025420,4);
  if ((iVar1 == 1) && (DAT_08025434 <= seconds)) {
    rtc_set_from_epoch(seconds);
  }
  return;
}


/* @08025438 string_find_substring OK */

char * __stdcall_softfp string_find_substring(char *haystack,char *needle)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  
  bVar1 = *needle;
  if (bVar1 != 0) {
    while (pcVar3 = string_find_char(haystack,(uint)bVar1), haystack = (char *)0x0, pcVar4 = pcVar3,
          pcVar5 = needle, pcVar3 != (char *)0x0) {
      do {
        cVar2 = pcVar5[1];
        if (cVar2 == '\0') {
          return pcVar3;
        }
        pcVar4 = pcVar4 + 1;
        pcVar5 = pcVar5 + 1;
      } while (*pcVar4 == cVar2);
      haystack = pcVar3 + 1;
    }
  }
  return haystack;
}


/* @08025466 app_USART4_5_trap WARN */

void __stdcall_softfp app_USART4_5_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08025468 app_platform_init OK */

void __stdcall_softfp app_platform_init(void)

{
  *DAT_0802548c = *DAT_0802548c | 0x40;
  app_systick_init_1ms(0);
  app_enable_syscfg_and_set_tick_priority();
  return;
}


/* @08025482 chip_revision_id OK */

uint __stdcall_softfp chip_revision_id(void)

{
  return *DAT_08025490 >> 0x10;
}


/* @08025494 app_gpio_setup OK */

void __stdcall_softfp app_gpio_setup(void)

{
  uint *puVar1;
  L434_GpioConfig local_30;
  uint local_1c;
  
  mem_fill_aligned(&local_30,0x14,0);
  puVar1 = DAT_080256bc;
  *DAT_080256bc = *DAT_080256bc | 1;
  *puVar1 = *puVar1 | 2;
  *puVar1 = *puVar1 | 4;
  *puVar1 = *puVar1 | 0x80;
  local_1c = *puVar1 & 0x80;
  local_30.pins = DAT_080256c0;
  local_30.mode = 3;
  local_30.pull = 0;
  app_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  local_30.pins = 0xac;
  local_30.mode = 3;
  local_30.pull = 0;
  app_gpio_init(DAT_080256c4,&local_30);
  local_30.pins = 0xe000;
  local_30.mode = 3;
  local_30.pull = 0;
  app_gpio_init(DAT_080256c8,&local_30);
  local_30.pins = 1;
  local_30.mode = 0;
  local_30.pull = 0;
  app_gpio_init(DAT_080256cc,&local_30);
  local_30.pins = 0x20;
  local_30.mode = 3;
  local_30.pull = 0;
  app_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  local_30.pins = 0x10;
  local_30.mode = 3;
  local_30.pull = 0;
  app_gpio_init(DAT_080256c4,&local_30);
  gpio_write_mask((L434_GpioPort *)0x50000000,8,1);
  local_30.pins = 8;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  app_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  gpio_write_mask(DAT_080256cc,2,1);
  local_30.pins = 2;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  app_gpio_init(DAT_080256cc,&local_30);
  gpio_write_mask((L434_GpioPort *)0x50000000,0x10,0);
  local_30.pins = 0x10;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  app_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  gpio_write_mask((L434_GpioPort *)0x50000000,0x40,0);
  local_30.pins = 0x40;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  app_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  gpio_write_mask((L434_GpioPort *)0x50000000,0x80,0);
  local_30.pins = 0x80;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  app_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  gpio_write_mask(DAT_080256c4,0x40,0);
  local_30.pins = 0x40;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  app_gpio_init(DAT_080256c4,&local_30);
  gpio_write_mask(DAT_080256c4,(uint)puVar1 >> 0x16,0);
  local_30.pins = (uint)puVar1 >> 0x16;
  local_30.mode = 1;
  local_30.pull = 0;
  local_30.speed = 0;
  app_gpio_init(DAT_080256c4,&local_30);
  local_30.pins = DAT_080256d0;
  local_30.mode = 2;
  local_30.pull = 0;
  local_30.speed = 0;
  local_30.alternate = 1;
  app_gpio_init((L434_GpioPort *)0x50000000,&local_30);
  local_30.pins = DAT_080256d4;
  local_30.mode = 2;
  local_30.pull = 0;
  local_30.speed = 0;
  local_30.alternate = 1;
  app_gpio_init(DAT_080256c4,&local_30);
  *puVar1 = *puVar1 & 0xfffffffe;
  *puVar1 = *puVar1 & 0xfffffffd;
  *puVar1 = *puVar1 & 0xfffffffb;
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @0802566c app_usb_drive_ph1_low OK */

void __stdcall_softfp app_usb_drive_ph1_low(void)

{
  uint *puVar1;
  
  puVar1 = DAT_080256bc;
  *DAT_080256bc = *DAT_080256bc | 0x80;
  gpio_write_mask(DAT_080256cc,2,0);
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @08025694 app_usb_drive_ph1_high OK */

void __stdcall_softfp app_usb_drive_ph1_high(void)

{
  uint *puVar1;
  
  puVar1 = DAT_080256bc;
  *DAT_080256bc = *DAT_080256bc | 0x80;
  gpio_write_mask(DAT_080256cc,2,1);
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @080256d8 device_info_lse_constant_one OK */

int __stdcall_softfp device_info_lse_constant_one(void)

{
  return 1;
}


/* @080256dc device_info_lse_noop OK */

void __stdcall_softfp device_info_lse_noop(void)

{
  return;
}


/* @080256de app_TIM2_trap WARN */

void __stdcall_softfp app_TIM2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080256e0 string_find_char OK */

char * __stdcall_softfp string_find_char(char *s,int ch)

{
  byte bVar1;
  
  do {
    bVar1 = *s;
    if ((uint)bVar1 == (ch & 0xffU)) {
      return (char *)(byte *)s;
    }
    s = s + 1;
  } while (bVar1 != 0);
  return (char *)0x0;
}


/* @080256f2 app_TIM3_trap WARN */

void __stdcall_softfp app_TIM3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080256f4 constraint_report_range OK */

int __stdcall_softfp constraint_report_range(char *message)

{
  if (message == (char *)0x0) {
    message = s_constraint_handler__bad_message_0802571c;
  }
  if (*(code **)DWORD_08025718 == (code *)0x0) {
    constraint_abort();
  }
  else {
    (**(code **)DWORD_08025718)(message,0,0x22);
  }
  return 0x22;
}


/* @0802573c memchr_bytes OK */

byte * __stdcall_softfp memchr_bytes(byte *src,byte target,uint n)

{
  byte *pbVar1;
  bool bVar2;
  
  do {
    pbVar1 = src;
    bVar2 = n == 0;
    n = n - 1;
    if (bVar2) {
      return (byte *)0x0;
    }
    src = pbVar1 + 1;
  } while (*pbVar1 != target);
  return pbVar1;
}


/* @08025752 i64_divmod WARN */

/* WARNING: Removing unreachable block (ram,0x080257ec) */
/* Quotient in r1:r0. Also returns remainder in r3:r2; not expressible by this ordinary C prototype.
    */

longlong __stdcall_softfp i64_divmod(longlong dividend,longlong divisor)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined4 extraout_r0;
  uint uVar4;
  undefined4 extraout_r1;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  bool bVar12;
  ulonglong uVar13;
  
  iVar7 = (int)((ulonglong)divisor >> 0x20);
  iVar5 = (int)divisor;
  uVar11 = (uint)((ulonglong)dividend >> 0x20);
  uVar3 = (uint)dividend;
  uVar9 = -(iVar7 >> 0x1f);
  if (uVar9 != 0) {
    iVar7 = -iVar7;
    iVar2 = -iVar5;
    divisor = CONCAT44(iVar7,iVar2);
    if (iVar5 != 0) {
      divisor = CONCAT44(iVar7 + -1,iVar2);
    }
  }
  uVar8 = (uint)((ulonglong)divisor >> 0x20);
  uVar6 = (uint)divisor;
  uVar9 = uVar9 ^ (int)uVar11 >> 0x20;
  if (uVar9 != 0) {
    if (((int)uVar11 >> 0x1f & 1U) != 0) {
      dividend = CONCAT44(-(uint)(uVar3 != 0) - uVar11,-uVar3);
    }
    uVar13 = u64_divmod(dividend,divisor);
    if ((int)(uVar9 << 0x1f) < 0) {
      uVar13 = CONCAT44(-(uint)((int)uVar13 != 0) - (int)(uVar13 >> 0x20),-(int)uVar13);
    }
    return uVar13;
  }
  if (divisor == 0) {
    div64_zero_hook();
    return CONCAT44(extraout_r1,extraout_r0);
  }
  if ((ulonglong)dividend < (ulonglong)divisor) {
    return 0;
  }
  if (uVar8 == 0) {
    uVar9 = 0;
    uVar4 = 1;
    do {
      bVar12 = CARRY4(uVar11,uVar11);
      uVar11 = uVar11 * 2;
      uVar9 = uVar9 * 2 + (uint)bVar12;
      bVar12 = uVar6 <= uVar9;
      if (bVar12) {
        uVar9 = uVar9 - uVar6;
      }
      uVar10 = uVar4 * 2;
      bVar1 = CARRY4(uVar4,uVar4);
      uVar4 = uVar4 * 2 + (uint)bVar12;
    } while (!bVar1 && !CARRY4(uVar10,(uint)bVar12));
  }
  else {
    uVar4 = 0;
    uVar9 = uVar11;
  }
  uVar13 = (ulonglong)uVar9;
  uVar11 = 1;
  do {
    while( true ) {
      uVar9 = (uint)uVar13;
      bVar12 = CARRY4(uVar3,uVar3);
      uVar3 = uVar3 * 2;
      uVar10 = uVar9 * 2 + (uint)bVar12;
      uVar9 = (int)(uVar13 >> 0x20) * 2 +
              (uint)(CARRY4(uVar9,uVar9) || CARRY4(uVar9 * 2,(uint)bVar12));
      uVar13 = CONCAT44((uVar9 - uVar8) - (uint)(uVar6 > uVar10),uVar10 - uVar6);
      if (uVar8 < uVar9 || uVar9 - uVar8 < (uint)(uVar6 <= uVar10)) break;
      uVar13 = divisor + uVar13;
      bVar12 = CARRY4(uVar11,uVar11);
      uVar11 = uVar11 * 2;
      if (bVar12) goto LAB_080257d6;
    }
    iVar7 = uVar11 * 2;
    bVar12 = CARRY4(uVar11,uVar11);
    uVar11 = uVar11 * 2 + 1;
  } while (!bVar12 && iVar7 != -1);
LAB_080257d6:
  return CONCAT44(uVar4,uVar11);
}


/* @08025790 u64_divmod WARN */

/* WARNING: Removing unreachable block (ram,0x080257ec) */
/* Quotient in r1:r0. Also returns remainder in r3:r2; not expressible by this ordinary C prototype.
    */

ulonglong __stdcall_softfp u64_divmod(ulonglong dividend,ulonglong divisor)

{
  bool bVar1;
  int iVar2;
  ulonglong uVar3;
  uint uVar4;
  undefined4 extraout_r0;
  uint uVar5;
  undefined4 extraout_r1;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  
  uVar7 = (uint)(divisor >> 0x20);
  uVar6 = (uint)divisor;
  uVar10 = (uint)(dividend >> 0x20);
  uVar4 = (uint)dividend;
  if (divisor == 0) {
    div64_zero_hook();
    return CONCAT44(extraout_r1,extraout_r0);
  }
  if (dividend < divisor) {
    return 0;
  }
  if (uVar7 == 0) {
    uVar9 = 0;
    uVar5 = 1;
    do {
      bVar11 = CARRY4(uVar10,uVar10);
      uVar10 = uVar10 * 2;
      uVar9 = uVar9 * 2 + (uint)bVar11;
      bVar11 = uVar6 <= uVar9;
      if (bVar11) {
        uVar9 = uVar9 - uVar6;
      }
      uVar8 = uVar5 * 2;
      bVar1 = CARRY4(uVar5,uVar5);
      uVar5 = uVar5 * 2 + (uint)bVar11;
    } while (!bVar1 && !CARRY4(uVar8,(uint)bVar11));
  }
  else {
    uVar5 = 0;
    uVar9 = uVar10;
  }
  uVar3 = (ulonglong)uVar9;
  uVar10 = 1;
  do {
    while( true ) {
      uVar9 = (uint)uVar3;
      bVar11 = CARRY4(uVar4,uVar4);
      uVar4 = uVar4 * 2;
      uVar8 = uVar9 * 2 + (uint)bVar11;
      uVar9 = (int)(uVar3 >> 0x20) * 2 +
              (uint)(CARRY4(uVar9,uVar9) || CARRY4(uVar9 * 2,(uint)bVar11));
      uVar3 = CONCAT44((uVar9 - uVar7) - (uint)(uVar6 > uVar8),uVar8 - uVar6);
      if (uVar7 < uVar9 || uVar9 - uVar7 < (uint)(uVar6 <= uVar8)) break;
      uVar3 = divisor + uVar3;
      bVar11 = CARRY4(uVar10,uVar10);
      uVar10 = uVar10 * 2;
      if (bVar11) goto LAB_080257d6;
    }
    iVar2 = uVar10 * 2;
    bVar11 = CARRY4(uVar10,uVar10);
    uVar10 = uVar10 * 2 + 1;
  } while (!bVar11 && iVar2 != -1);
LAB_080257d6:
  return CONCAT44(uVar5,uVar10);
}


/* @080257fa app_TIM6_DAC_trap WARN */

void __stdcall_softfp app_TIM6_DAC_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080257fc time_breakdown_core OK */

L434_TM * __stdcall_softfp time_breakdown_core(L434_TM *dest,longlong seconds,int dst_status)

{
  ulonglong uVar1;
  int iVar2;
  word *pwVar3;
  uint extraout_r2;
  undefined4 extraout_r2_00;
  int extraout_r2_01;
  int extraout_r3;
  word *pwVar4;
  undefined4 extraout_r3_00;
  uint year;
  int dividend;
  int iVar5;
  longlong lVar6;
  ulonglong uVar7;
  longlong lVar8;
  uint local_28;
  int iStack_24;
  
  uVar1 = (ulonglong)DAT_0802597c;
  if (dest == (L434_TM *)0x0) {
    dest = DAT_08025980;
  }
  dest->isdst = dst_status;
  lVar8 = seconds + uVar1;
  while( true ) {
    lVar6 = i64_divmod(lVar8,(ulonglong)DAT_08025984);
    iVar5 = (int)lVar6;
    i64_divmod(lVar8,(ulonglong)DAT_08025984);
    local_28 = extraout_r2;
    iStack_24 = extraout_r3;
    if (extraout_r3 < 0) {
      iVar5 = iVar5 + -1;
      local_28 = DAT_08025984 + extraout_r2;
      iStack_24 = extraout_r3 + (uint)CARRY4(DAT_08025984,extraout_r2);
    }
    uVar7 = signed_divmod(iVar5 + 1,7);
    iVar2 = (int)(uVar7 >> 0x20);
    if ((longlong)uVar7 < 0) {
      iVar2 = iVar2 + 7;
    }
    dest->wday = iVar2;
    uVar7 = signed_divmod(iVar5,0x16d);
    year = (uint)uVar7;
    while( true ) {
      while( true ) {
        iVar2 = calendar_day_offset(year,0);
        iVar2 = iVar2 + year * 0x16d;
        if (iVar2 <= iVar5) break;
        year = year - 1;
      }
      if ((iVar5 <= iVar2 + 0x16d) ||
         (((iVar5 == iVar2 + 0x16e &&
           (dividend = year + DAT_08025988,
           dividend == ((int)(((uint)(dividend >> 1) >> 0x1e) + dividend) >> 2) * 4)) &&
          ((uVar7 = signed_divmod(dividend,100), (int)(uVar7 >> 0x20) != 0 ||
           (uVar7 = signed_divmod(dividend,400), (int)(uVar7 >> 0x20) == 0)))))) break;
      year = year + 1;
    }
    iVar5 = iVar5 - iVar2;
    dest->year = year;
    dest->yday = iVar5;
    if (((year & 3) == 0) && (year != 0)) {
      pwVar3 = app_leap_months_0_10;
    }
    else {
      pwVar3 = app_regular_months_0_9;
    }
    iVar2 = 0xc;
    pwVar4 = pwVar3 + 0xc;
    do {
      iVar2 = iVar2 + -1;
      pwVar4 = pwVar4 + -1;
    } while (iVar5 < (short)*pwVar4);
    dest->mon = iVar2;
    dest->mday = (iVar5 - (short)pwVar3[iVar2]) + 1;
    lVar8 = i64_divmod(CONCAT44(iStack_24,local_28),0xe10);
    dest->hour = (int)lVar8;
    i64_divmod(CONCAT44(iStack_24,local_28),0xe10);
    lVar8 = i64_divmod(CONCAT44(extraout_r3_00,extraout_r2_00),0x3c);
    dest->min = (int)lVar8;
    i64_divmod(CONCAT44(extraout_r3_00,extraout_r2_00),0x3c);
    dest->sec = extraout_r2_01;
    if (-1 < dest->isdst) break;
    iVar5 = time_dst_unknown(dest);
    dest->isdst = iVar5;
    lVar8 = seconds + uVar1 + 0xe10;
    if (iVar5 < 1) {
      return dest;
    }
  }
  return dest;
}


/* @080259bc calendar_day_offset OK */

int __stdcall_softfp calendar_day_offset(int year,int month)

{
  int dividend;
  word *pwVar1;
  int dividend_00;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if (year < 0) {
    dividend_00 = year + -100;
    dividend = year;
  }
  else {
    dividend_00 = year + 299;
    dividend = year + -1;
  }
  uVar2 = signed_divmod(dividend,100);
  uVar3 = signed_divmod(dividend_00,400);
  if (((year & 3U) == 0) && (year != 0)) {
    pwVar1 = app_month_offsets_pair;
  }
  else {
    pwVar1 = (word *)0x8025a20;
  }
  return (((int)(((uint)(dividend >> 1) >> 0x1e) + dividend) >> 2) - (int)uVar2) + (int)uVar3 +
         (int)(short)pwVar1[month];
}


/* @08025a38 time_local_offset_zero OK */

int __stdcall_softfp time_local_offset_zero(void)

{
  return 0;
}


/* @08025a3c memset_bytes OK */

void * __stdcall_softfp memset_bytes(void *dst,int value,uint count)

{
  mem_fill_bytes(dst,count,value);
  return dst;
}


/* @08025a50 f64_compare_flags OK */

void __stdcall_softfp f64_compare_flags(double x,double y)

{
  return;
}


/* @08025a82 app_TIM7_trap WARN */

void __stdcall_softfp app_TIM7_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08025a84 time_get_locale OK */

int * __stdcall_softfp time_get_locale(void)

{
  return DAT_08025a88;
}


/* @08025a8c time_strftime_locale OK */

uint __stdcall_softfp
time_strftime_locale(char *dst,uint capacity,char *format,L434_TM *tm,int *locale)

{
  uint uVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  char modifier;
  int expansion_length;
  char *start;
  L434_TM *local_4c;
  uint saved_lengths [3];
  char *saved_formats [3];
  char scratch [20];
  uint local_18;
  
  uVar4 = 0;
  uVar1 = string_length(format);
  start = dst;
  local_4c = tm;
  local_18 = capacity;
  while( true ) {
    while( true ) {
      while( true ) {
        if (uVar4 == 0 && uVar1 == 0) {
          uVar1 = 0;
          if (local_18 != 0) {
            *dst = 0;
            uVar1 = (int)dst - (int)start;
          }
          return uVar1;
        }
        pbVar2 = (byte *)format;
        uVar3 = uVar1;
        if (uVar1 == 0) {
          uVar4 = uVar4 - 1;
          pbVar2 = (byte *)saved_formats[uVar4];
          uVar3 = saved_lengths[uVar4];
        }
        format = (char *)(pbVar2 + 1);
        uVar1 = uVar3 - 1;
        if ((*pbVar2 == 0x25) && (uVar1 != 0)) break;
        if (local_18 == 0) {
          return 0;
        }
        *dst = *pbVar2;
        dst = dst + 1;
        local_18 = local_18 - 1;
      }
      modifier = *format;
      if ((modifier == 0x45) || (modifier == 0x4f)) {
        format = (char *)(pbVar2 + 2);
      }
      else {
        modifier = '\0';
      }
      pbVar2 = (byte *)time_expand_conversion
                                 (local_4c,locale,(uint)(byte)modifier,(uint)(byte)*format,
                                  &expansion_length,scratch);
      if (modifier != '\0') {
        uVar1 = uVar3 - 2;
      }
      format = format + 1;
      uVar1 = uVar1 - 1;
      if (0 < expansion_length) break;
      if ((uVar1 != 0) && (uVar4 < 3)) {
        saved_formats[uVar4] = format;
        saved_lengths[uVar4] = uVar1;
        uVar4 = uVar4 + 1;
      }
      uVar1 = -expansion_length;
      format = (char *)pbVar2;
    }
    if (local_18 < (uint)expansion_length) break;
    mem_copy_bytes(dst,pbVar2,expansion_length);
    dst = dst + expansion_length;
    local_18 = local_18 - expansion_length;
  }
  return 0;
}


/* @08025b76 app_TIM21_trap WARN */

void __stdcall_softfp app_TIM21_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08025b78 get_tick_count OK */

uint __stdcall_softfp get_tick_count(void)

{
  return *DAT_08025b80;
}


/* @08025b84 decimal_to_bcd OK */

uint __stdcall_softfp decimal_to_bcd(uint decimal)

{
  int iVar1;
  
  iVar1 = 0;
  for (; 9 < (decimal & 0xff); decimal = decimal - 10) {
    iVar1 = iVar1 + 1;
  }
  return (decimal | iVar1 << 4) & 0xff;
}


/* @08025b9c app_power_enable_voltage_detector OK */

void __stdcall_softfp app_power_enable_voltage_detector(void)

{
  *DAT_08025bdc = *DAT_08025bdc | 0x10;
  return;
}


/* @08025ba8 power_enter_deep_sleep OK */

void __stdcall_softfp power_enter_deep_sleep(uint mode,uint use_wfi)

{
  uint *puVar1;
  
  *DAT_08025bdc = mode | *DAT_08025bdc & 0xfffffffc;
  puVar1 = DAT_08025be0;
  *DAT_08025be0 = *DAT_08025be0 | 4;
  if (use_wfi == 1) {
    WaitForInterrupt();
  }
  else {
    WaitForEvent();
    WaitForEvent();
  }
  *puVar1 = *puVar1 & 0xfffffffb;
  return;
}


/* @08025be4 app_nvic_enable OK */

void __stdcall_softfp app_nvic_enable(int irq)

{
  *DAT_08025c78 = 1 << (irq & 0x1fU);
  return;
}


/* @08025bf2 app_nvic_disable OK */

void __stdcall_softfp app_nvic_disable(int irq)

{
  *DAT_08025c7c = 1 << (irq & 0x1fU);
  return;
}


/* @08025c00 app_nvic_set_priority OK */

void __stdcall_softfp app_nvic_set_priority(int irq,uint priority)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = (irq & 3U) << 3;
  uVar3 = ~(0xff << iVar4);
  uVar2 = ((priority & 3) << 6) << iVar4;
  if (irq < 0) {
    puVar1 = (uint *)(DAT_08025c80 + ((irq & 0xfU) - 8 & 0xfffffffc));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  else {
    puVar1 = (uint *)(DAT_08025c84 + (irq & 0xfffffffcU));
    *puVar1 = uVar2 | uVar3 & *puVar1;
  }
  return;
}


/* @08025c46 app_system_reset WARN */

void __stdcall_softfp app_system_reset(void)

{
  DataSynchronizationBarrier(0xf);
  *DAT_08025c8c = DAT_08025c88;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08025c58 app_hal_set_priority OK */

void __stdcall_softfp app_hal_set_priority(int irq,uint priority)

{
  app_nvic_set_priority(irq,priority);
  return;
}


/* @08025c60 app_hal_enable_irq OK */

void __stdcall_softfp app_hal_enable_irq(int irq)

{
  app_nvic_enable(irq);
  return;
}


/* @08025c68 app_hal_disable_irq OK */

void __stdcall_softfp app_hal_disable_irq(int irq)

{
  app_nvic_disable(irq);
  return;
}


/* @08025c70 app_request_reset WARN */

void __stdcall_softfp app_request_reset(void)

{
                    /* WARNING: Subroutine does not return */
  app_system_reset();
}


/* @08025c90 app_rcc_config_peripheral_clocks OK */

int __stdcall_softfp app_rcc_config_peripheral_clocks(L434_PeriphClock *cfg)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  
  puVar1 = DAT_08025e38;
  if ((cfg->mask & 0x820) != 0) {
    bVar6 = (DAT_08025e38[0xe] & 0x10000000) == 0;
    if (bVar6) {
      DAT_08025e38[0xe] = DAT_08025e38[0xe] | 0x10000000;
    }
    puVar2 = DAT_08025e3c;
    uVar5 = (uint)puVar1 >> 0x16;
    if ((*DAT_08025e3c & uVar5) == 0) {
      *DAT_08025e3c = *DAT_08025e3c | uVar5;
      uVar3 = get_tick_count();
      while ((*puVar2 & uVar5) == 0) {
        uVar4 = get_tick_count();
        if (100 < uVar4 - uVar3) {
          return 3;
        }
      }
    }
    uVar3 = cfg->rtc;
    if (((((*puVar1 & 0x300000) != (uVar3 & 0x300000)) ||
         ((*puVar1 & 0x300000) != (cfg->lcd & 0x300000))) && ((uVar3 & 0x30000) == 0x30000)) &&
       ((int)(*puVar1 << 0xe) < 0)) {
      return 1;
    }
    uVar4 = puVar1[0x14] & 0x30000;
    if ((uVar4 != 0) &&
       (((uVar4 != (uVar3 & 0x30000) && ((int)((uint)(byte)cfg->mask << 0x1a) < 0)) ||
        ((uVar4 != (cfg->lcd & 0x30000) && ((int)(cfg->mask << 0x14) < 0)))))) {
      uVar3 = DAT_08025e40 & puVar1[0x14];
      puVar1[0x14] = uVar5 << 0xb | puVar1[0x14];
      puVar1[0x14] = DAT_08025e44 & puVar1[0x14];
      puVar1[0x14] = uVar3;
      if ((uVar5 & uVar3) != 0) {
        uVar5 = get_tick_count();
        while (-1 < (int)(puVar1[0x14] << 0x16)) {
          uVar3 = get_tick_count();
          if (DAT_08025e48 <= uVar3 - uVar5) {
            return 3;
          }
        }
      }
    }
    if ((cfg->rtc & 0x30000) == 0x30000) {
      *puVar1 = cfg->rtc & 0x300000 | DAT_08025e4c & *puVar1;
    }
    puVar1[0x14] = cfg->rtc & 0x30000 | puVar1[0x14];
    if (bVar6) {
      puVar1[0xe] = DAT_08025e50 & puVar1[0xe];
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1f) < 0) {
    puVar1[0x13] = cfg->usart1 | puVar1[0x13] & 0xfffffffc;
  }
  if ((int)((uint)(byte)cfg->mask << 0x1e) < 0) {
    puVar1[0x13] = cfg->usart2 | puVar1[0x13] & 0xfffffff3;
  }
  if ((int)((uint)(byte)cfg->mask << 0x1d) < 0) {
    puVar1[0x13] = cfg->lpuart1 | DAT_08025e54 & puVar1[0x13];
  }
  if ((int)((uint)(byte)cfg->mask << 0x1c) < 0) {
    puVar1[0x13] = cfg->i2c1 | DAT_08025e58 & puVar1[0x13];
  }
  if ((int)(cfg->mask << 0x17) < 0) {
    puVar1[0x13] = cfg->i2c3 | DAT_08025e40 & puVar1[0x13];
  }
  if ((int)((uint)(byte)cfg->mask << 0x19) < 0) {
    puVar1[0x13] = cfg->usb | DAT_08025e5c & puVar1[0x13];
  }
  if ((int)((uint)(byte)cfg->mask << 0x18) < 0) {
    puVar1[0x13] = cfg->lptim1 | DAT_08025e84 & puVar1[0x13];
  }
  return 0;
}


/* @08025e60 app_rcc_enable_lse_css OK */

void __stdcall_softfp app_rcc_enable_lse_css(void)

{
  *DAT_08025ecc = *DAT_08025ecc | 0x2000;
  return;
}


/* @08025e6e app_rcc_disable_lse_css_and_irq OK */

void __stdcall_softfp app_rcc_disable_lse_css_and_irq(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08025ed0;
  DAT_08025ed0[0x10] = DAT_08025ed4 & DAT_08025ed0[0x10];
  *puVar1 = *puVar1 & 0xffffff7f;
  return;
}


/* @08025e88 app_crs_config_sync OK */

void __stdcall_softfp app_crs_config_sync(L434_CrsConfig *cfg)

{
  uint *puVar1;
  
  puVar1 = DAT_08025ed8;
  *DAT_08025ed8 = *DAT_08025ed8 | 0x8000000;
  *puVar1 = DAT_08025edc & *puVar1;
  puVar1 = DAT_08025ee0;
  DAT_08025ee0[1] =
       cfg->error_limit << 0x10 | cfg->reload | cfg->polarity | cfg->source | cfg->prescaler;
  *puVar1 = cfg->calibration << 8 | DAT_08025ee4 & *puVar1;
  *puVar1 = *puVar1 | 0x60;
  return;
}


/* @08025ee8 app_rcc_config_oscillators OK */

int __stdcall_softfp app_rcc_config_oscillators(L434_Osc *cfg)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  
  puVar1 = DAT_08026180;
  if ((int)((uint)(byte)cfg->mask << 0x1f) < 0) {
    if (((DAT_08026180[3] & 0xc) == 8) ||
       (((DAT_08026180[3] & 0xc) == 0xc && ((DAT_08026180[3] & 0x10000) != 0)))) {
      if (((int)(*DAT_08026180 << 0xe) < 0) && (cfg->hse == 0)) {
        return 1;
      }
    }
    else {
      if (cfg->hse == 0x10000) {
        *DAT_08026180 = *DAT_08026180 | 0x10000;
      }
      else if (cfg->hse == 0x50000) {
        *DAT_08026180 = *DAT_08026180 | 0x40000;
        *puVar1 = *puVar1 | 0x10000;
      }
      else {
        *DAT_08026180 = DAT_08026214 & *DAT_08026180;
        *puVar1 = DAT_08026218 & *puVar1;
      }
      if (cfg->hse == 0) {
        uVar4 = get_tick_count();
        while ((*puVar1 & 0x20000) != 0) {
          uVar5 = get_tick_count();
          if (100 < uVar5 - uVar4) {
            return 3;
          }
        }
      }
      else {
        uVar4 = get_tick_count();
        while ((*puVar1 & 0x20000) == 0) {
          uVar5 = get_tick_count();
          if (100 < uVar5 - uVar4) {
            return 3;
          }
        }
      }
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1e) < 0) {
    if (((puVar1[3] & 0xc) == 4) || (((puVar1[3] & 0xc) == 0xc && (-1 < (int)(puVar1[3] << 0xf)))))
    {
      if (((int)(*puVar1 << 0x1d) < 0) && (cfg->hsi != 1)) {
        return 1;
      }
      puVar1[1] = cfg->hsi_trim << 8 | DAT_080262d0 & puVar1[1];
    }
    else if (cfg->hsi == 0) {
      *puVar1 = *puVar1 & 0xfffffffe;
      uVar4 = get_tick_count();
      while ((*puVar1 & 4) != 0) {
        uVar5 = get_tick_count();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
    }
    else {
      *puVar1 = cfg->hsi | *puVar1 & 0xfffffff6;
      uVar4 = get_tick_count();
      while ((*puVar1 & 4) == 0) {
        uVar5 = get_tick_count();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
      puVar1[1] = cfg->hsi_trim << 8 | DAT_080262d0 & puVar1[1];
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1b) < 0) {
    uVar4 = (uint)puVar1 >> 0x15;
    if ((puVar1[3] & 0xc) == 0) {
      if (((uVar4 & *puVar1) != 0) && (cfg->msi == 0)) {
        return 1;
      }
      uVar4 = cfg->msi_range;
      if ((puVar1[1] & 0xe000) < uVar4) {
        iVar3 = app_set_msi_flash_latency(uVar4);
        if (iVar3 != 0) {
          return 1;
        }
        puVar1[1] = cfg->msi_range | DAT_080262d4 & puVar1[1];
        puVar1[1] = cfg->msi_trim << 0x18 | puVar1[1] & 0xffffff;
      }
      else {
        puVar1[1] = uVar4 | DAT_080262d4 & puVar1[1];
        puVar1[1] = cfg->msi_trim << 0x18 | puVar1[1] & 0xffffff;
        iVar3 = app_set_msi_flash_latency(cfg->msi_range);
        if (iVar3 != 0) {
          return 1;
        }
      }
      *DAT_08026398 =
           (uint)((1 << ((cfg->msi_range >> 0xd) + 1 & 0xff)) << 0xf) >>
           *(sbyte *)(DAT_08026394 + (puVar1[3] >> 4 & 0xf));
      app_systick_init_1ms(0);
    }
    else if (cfg->msi == 0) {
      *puVar1 = DAT_0802639c & *puVar1;
      uVar5 = get_tick_count();
      while ((*puVar1 & uVar4) != 0) {
        uVar6 = get_tick_count();
        if (2 < uVar6 - uVar5) {
          return 3;
        }
      }
    }
    else {
      *puVar1 = (uint)puVar1 >> 0x16 | *puVar1;
      uVar5 = get_tick_count();
      while ((*puVar1 & uVar4) == 0) {
        uVar6 = get_tick_count();
        if (2 < uVar6 - uVar5) {
          return 3;
        }
      }
      puVar1[1] = cfg->msi_range | DAT_080262d4 & puVar1[1];
      puVar1[1] = cfg->msi_trim << 0x18 | puVar1[1] & 0xffffff;
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1c) < 0) {
    if (cfg->lsi == 0) {
      puVar1[0x14] = puVar1[0x14] & 0xfffffffe;
      uVar4 = get_tick_count();
      while ((puVar1[0x14] & 2) != 0) {
        uVar5 = get_tick_count();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
    }
    else {
      puVar1[0x14] = puVar1[0x14] | 1;
      uVar4 = get_tick_count();
      while ((puVar1[0x14] & 2) == 0) {
        uVar5 = get_tick_count();
        if (2 < uVar5 - uVar4) {
          return 3;
        }
      }
    }
  }
  if ((int)((uint)(byte)cfg->mask << 0x1d) < 0) {
    bVar7 = (puVar1[0xe] & 0x10000000) == 0;
    if (bVar7) {
      puVar1[0xe] = puVar1[0xe] | 0x10000000;
    }
    puVar2 = DAT_080263a0;
    uVar4 = (uint)puVar1 >> 0x16;
    if ((*DAT_080263a0 & uVar4) == 0) {
      *DAT_080263a0 = *DAT_080263a0 | uVar4;
      uVar5 = get_tick_count();
      while ((*puVar2 & uVar4) == 0) {
        uVar6 = get_tick_count();
        if (100 < uVar6 - uVar5) {
          return 3;
        }
      }
    }
    uVar5 = cfg->lse;
    if (uVar5 == uVar4) {
      puVar1[0x14] = uVar4 | puVar1[0x14];
    }
    else if (uVar5 == 0) {
      puVar1[0x14] = DAT_0802639c & puVar1[0x14];
      puVar1[0x14] = DAT_080263a4 & puVar1[0x14];
    }
    else if (uVar5 == 0x500) {
      puVar1[0x14] = (uint)puVar1 >> 0x14 | puVar1[0x14];
      puVar1[0x14] = uVar4 | puVar1[0x14];
    }
    else {
      puVar1[0x14] = DAT_0802639c & puVar1[0x14];
      puVar1[0x14] = DAT_080263a4 & puVar1[0x14];
    }
    if (cfg->lse == 0) {
      uVar4 = get_tick_count();
      while ((puVar1[0x14] & (uint)puVar1 >> 0x15) != 0) {
        uVar5 = get_tick_count();
        if (DAT_08026510 <= uVar5 - uVar4) {
          return 3;
        }
      }
    }
    else {
      uVar4 = get_tick_count();
      while ((puVar1[0x14] & (uint)puVar1 >> 0x15) == 0) {
        uVar5 = get_tick_count();
        if (DAT_08026510 <= uVar5 - uVar4) {
          return 3;
        }
      }
    }
    if (bVar7) {
      puVar1[0xe] = DAT_08026514 & puVar1[0xe];
    }
  }
  puVar2 = DAT_08026518;
  if ((int)((uint)(byte)cfg->mask << 0x1a) < 0) {
    if (cfg->hsi48 == 0) {
      puVar1[2] = puVar1[2] & 0xfffffffe;
      *puVar2 = DAT_0802651c & *puVar2;
      uVar4 = get_tick_count();
      do {
        if ((puVar1[2] & 2) == 0) goto LAB_08026300;
        uVar5 = get_tick_count();
      } while (uVar5 - uVar4 < 3);
    }
    else {
      puVar1[2] = puVar1[2] | 1;
      puVar1[0xd] = puVar1[0xd] | 1;
      *puVar2 = (uint)puVar2 >> 0x11 | *puVar2;
      uVar4 = get_tick_count();
      do {
        if ((puVar1[2] & 2) != 0) goto LAB_08026300;
        uVar5 = get_tick_count();
      } while (uVar5 - uVar4 < 3);
    }
  }
  else {
LAB_08026300:
    if (cfg->pll_state == 0) {
      return 0;
    }
    if ((puVar1[3] & 0xc) == 0xc) {
      return 1;
    }
    if (cfg->pll_state == 2) {
      *puVar1 = DAT_08026520 & *puVar1;
      uVar4 = get_tick_count();
      do {
        if ((*puVar1 & 0x2000000) == 0) {
          puVar1[3] = cfg->pll_div | cfg->pll_mul | cfg->pll_source | DAT_0802659c & puVar1[3];
          *puVar1 = *puVar1 | 0x1000000;
          uVar4 = get_tick_count();
          do {
            if ((*puVar1 & 0x2000000) != 0) {
              return 0;
            }
            uVar5 = get_tick_count();
          } while (uVar5 - uVar4 < 3);
          return 3;
        }
        uVar5 = get_tick_count();
      } while (uVar5 - uVar4 < 3);
    }
    else {
      *puVar1 = DAT_08026520 & *puVar1;
      uVar4 = get_tick_count();
      do {
        if ((*puVar1 & 0x2000000) == 0) {
          return 0;
        }
        uVar5 = get_tick_count();
      } while (uVar5 - uVar4 < 3);
    }
  }
  return 3;
}


/* @080263a8 app_rcc_config_clocks OK */

int __stdcall_softfp app_rcc_config_clocks(L434_Clock *cfg,uint latency)

{
  uint *puVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  puVar1 = DAT_080265a0;
  if ((latency <= (*DAT_080265a0 & 1)) ||
     (*DAT_080265a0 = latency | *DAT_080265a0 & 0xfffffffe, (*puVar1 & 1) == latency)) {
    piVar2 = DAT_080265a4;
    if ((int)((uint)(byte)cfg->mask << 0x1e) < 0) {
      DAT_080265a4[3] = cfg->ahb_div | DAT_080265a4[3] & 0xffffff0fU;
    }
    if ((cfg->mask & 1) == 0) {
LAB_0802649c:
      if (((*puVar1 & 1) <= latency) ||
         (*puVar1 = latency | *puVar1 & 0xfffffffe, (*puVar1 & 1) == latency)) {
        if ((int)((uint)(byte)cfg->mask << 0x1d) < 0) {
          piVar2[3] = cfg->apb1_div | DAT_080265a8 & piVar2[3];
        }
        if ((int)((uint)(byte)cfg->mask << 0x1c) < 0) {
          piVar2[3] = cfg->apb2_div << 3 | DAT_080265ac & piVar2[3];
        }
        uVar3 = app_rcc_sysclk_hz();
        *DAT_08026618 = uVar3 >> *(sbyte *)(DAT_080265b0 + ((uint)piVar2[3] >> 4 & 0xf));
        app_systick_init_1ms(0);
        return 0;
      }
    }
    else {
      uVar3 = cfg->sysclk_source;
      if (uVar3 == 2) {
        iVar5 = *piVar2 << 0xe;
      }
      else if (uVar3 == 3) {
        iVar5 = *piVar2 << 6;
      }
      else if (uVar3 == 1) {
        iVar5 = *piVar2 << 0x1d;
      }
      else {
        iVar5 = *piVar2 << 0x16;
      }
      if (iVar5 < 0) {
        piVar2[3] = uVar3 | piVar2[3] & 0xfffffffcU;
        uVar3 = get_tick_count();
        uVar4 = cfg->sysclk_source;
        if (uVar4 == 2) {
          do {
            if ((piVar2[3] & 0xcU) == 8) goto LAB_0802649c;
            uVar4 = get_tick_count();
          } while (uVar4 - uVar3 < DAT_08026510);
        }
        else if (uVar4 == 3) {
          do {
            if ((piVar2[3] & 0xcU) == 0xc) goto LAB_0802649c;
            uVar4 = get_tick_count();
          } while (uVar4 - uVar3 < DAT_08026510);
        }
        else if (uVar4 == 1) {
          do {
            if ((piVar2[3] & 0xcU) == 4) goto LAB_0802649c;
            uVar4 = get_tick_count();
          } while (uVar4 - uVar3 < DAT_08026510);
        }
        else {
          do {
            if ((piVar2[3] & 0xcU) == 0) goto LAB_0802649c;
            uVar4 = get_tick_count();
          } while (uVar4 - uVar3 < DAT_08026510);
        }
        return 3;
      }
    }
  }
  return 1;
}


/* @08026524 app_rcc_sysclk_hz OK */

uint __stdcall_softfp app_rcc_sysclk_hz(void)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  
  uVar2 = DAT_080265a4[3];
  uVar1 = uVar2 & 0xc;
  if (uVar1 == 4) {
    if (*DAT_080265a4 << 0x1b < 0) {
      return DAT_08026620;
    }
    return DAT_08026624;
  }
  if (uVar1 == 8) {
    return DAT_08026628;
  }
  if (uVar1 != 0xc) {
    return (1 << ((uint)DAT_080265a4[1] >> 0xd & 7) + 1) << 0xf;
  }
  uVar1 = (uint)*(byte *)(DAT_0802662c + (uVar2 >> 0x12 & 0xf));
  uVar2 = (uVar2 >> 0x16 & 3) + 1;
  if (DAT_080265a4[3] << 0xf < 0) {
    uVar3 = unsigned_divmod(DAT_08026628 * uVar1,uVar2);
    return (uint)uVar3;
  }
  if (*DAT_080265a4 << 0x1b < 0) {
    uVar3 = unsigned_divmod(DAT_08026620 * uVar1,uVar2);
    return (uint)uVar3;
  }
  uVar3 = unsigned_divmod(DAT_08026624 * uVar1,uVar2);
  return (uint)uVar3;
}


/* @080265b4 app_set_msi_flash_latency OK */

int __stdcall_softfp app_set_msi_flash_latency(uint range)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = DAT_08026634;
  puVar1 = DAT_0802661c;
  uVar3 = 0;
  if ((*DAT_0802661c & 0xf0) == 0) {
    if ((DAT_0802661c[0xb] & 0x10000000) == 0) {
      DAT_0802661c[0xb] = DAT_0802661c[0xb] | 0x10000000;
      uVar4 = *puVar2;
      puVar1[0xb] = DAT_08026638 & puVar1[0xb];
    }
    else {
      uVar4 = *DAT_08026634;
    }
    if (((uVar4 & 0x1800) == 0x1800) && (range == 0xc000)) {
      uVar3 = 1;
    }
  }
  puVar1 = DAT_08026630;
  *DAT_08026630 = *DAT_08026630 & 0xfffffffe | uVar3;
  return (uint)((*puVar1 & 1) != uVar3);
}


/* @0802663c device_record_init OK */

void __stdcall_softfp device_record_init(void)

{
  int iVar1;
  
  eeprom_write_word_with_retry(DAT_080268b4,DAT_080268b0);
  iVar1 = device_record_check();
  if (iVar1 == 0) {
    device_record_seed_from_template();
  }
  device_record_check_complemented_index();
  return;
}


/* @08026658 device_record_check OK */

int __stdcall_softfp device_record_check(void)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  
  pvVar1 = DAT_080268b8;
  iVar3 = 1;
  uVar2 = crc32_words(DAT_080268b8,0x17c);
  if ((*(uint *)((int)pvVar1 + 0x17c) != uVar2) && (*(int *)((int)pvVar1 + 0x178) != DAT_080268bc))
  {
    iVar3 = 0;
  }
  return iVar3;
}


/* @08026682 device_record_update_word_crc WARN */

void __stdcall_softfp device_record_update_word_crc(uint *field,uint value)

{
  void *data;
  uint uVar1;
  uint *address;
  
  data = DAT_080268b8;
  if (value != *field) {
    uVar1 = crc32_words(DAT_080268b8,0x17c);
    address = (uint *)((int)data + 0x17c);
    if (uVar1 != *address) {
      diagnostic_record(5,0xf1);
                    /* WARNING: Subroutine does not return */
      fatal_error_loop();
    }
    eeprom_write_word_with_retry(field,value);
    uVar1 = crc32_words(data,0x17c);
    eeprom_write_word_with_retry(address,uVar1);
    if (uVar1 != *address) {
      diagnostic_record(5,0x101);
                    /* WARNING: Subroutine does not return */
      fatal_error_loop();
    }
  }
  return;
}


/* @080266e4 device_record_check_and_merge OK */

int __stdcall_softfp device_record_check_and_merge(void *record)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar2 = *(uint *)((int)record + 0x17c);
  uVar1 = crc32_words(record,0x17c);
  bVar3 = uVar2 != uVar1;
  if (bVar3) {
    diagnostic_record(0xcd,0x124);
  }
  else {
    device_record_merge_fields(record);
  }
  return (uint)!bVar3;
}


/* @08026714 device_record_refresh_usb_fields OK */

void __stdcall_softfp device_record_refresh_usb_fields(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  iVar1 = DAT_080268b8;
  uVar5 = 0;
  for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 4) {
    uVar3 = read_word_at_index((void *)(DAT_080269ac + uVar4),0);
    device_record_update_word_crc((uint *)(iVar1 + uVar4),uVar3);
  }
  for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 4) {
    uVar3 = read_word_at_index((void *)(DAT_080269ac + uVar4 + 0x10),0);
    device_record_update_word_crc((uint *)(iVar1 + uVar4 + 0x10),uVar3);
  }
  for (uVar4 = 0; iVar2 = DAT_08026a30, uVar4 < 0x10; uVar4 = uVar4 + 4) {
    uVar3 = read_word_at_index((void *)(DAT_080269ac + uVar4 + 0x20),0);
    device_record_update_word_crc((uint *)(iVar1 + uVar4 + 0x20),uVar3);
  }
  for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 4) {
    device_record_update_word_crc((uint *)(iVar1 + uVar4 + 0x30),*(uint *)(iVar2 + uVar4 + 0x30));
  }
  for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 4) {
    device_record_update_word_crc((uint *)(iVar1 + uVar4 + 0x40),*(uint *)(iVar2 + uVar4 + 0x40));
  }
  device_record_update_word_crc((uint *)(iVar1 + 0x50),*(uint *)(iVar2 + 0x50));
  device_record_update_word_crc((uint *)(iVar1 + 0x54),*(uint *)(iVar2 + 0x58));
  if (*(uint *)(iVar1 + 0x88) != 3) {
    device_record_update_word_crc((uint *)(iVar1 + 0x8c),0);
    device_record_update_word_crc((uint *)(iVar1 + 0x90),0);
  }
  device_record_update_word_crc((uint *)(iVar1 + 0x88),3);
  device_record_update_word_crc((uint *)(iVar1 + 0x9c),DAT_08026a34);
  for (; uVar5 < 0x14; uVar5 = uVar5 + 4) {
    uVar4 = read_word_at_index((void *)(DAT_080269ac + uVar5 + 0xa0),0);
    device_record_update_word_crc((uint *)(iVar1 + uVar5 + 0xa0),uVar4);
  }
  device_record_update_word_crc((uint *)(iVar1 + 0xcc),4);
  device_record_update_word_crc((uint *)(iVar1 + 0xd0),1);
  device_record_update_word_crc((uint *)(iVar1 + 0xd8),DAT_08026a38);
  return;
}


/* @08026826 state_check_slot_index OK */

void __stdcall_softfp state_check_slot_index(void)

{
  uint uVar1;
  
  uVar1 = *DAT_08026a3c & 0xffff;
  if ((*DAT_08026a40 & 0xffff) == uVar1) {
    return;
  }
  if (4 < uVar1) {
    uVar1 = 4;
  }
  *DAT_08026a40 = uVar1;
  diagnostic_record(0x10,3);
  return;
}


/* @0802684c device_record_check_complemented_index OK */

void __stdcall_softfp device_record_check_complemented_index(void)

{
  uint *address;
  uint uVar1;
  uint uVar2;
  
  address = DAT_08026a3c;
  uVar1 = *DAT_08026a3c & 0xffff;
  uVar2 = *DAT_08026a3c >> 0x10;
  if ((uVar1 == 0) && (uVar2 == 0)) {
    eeprom_write_word_with_retry(DAT_08026a3c,DAT_08026a44);
  }
  if ((*DAT_08026a40 & 0xffff) != uVar1) {
    if (uVar1 == (~uVar2 & 0xffff)) {
      if (4 < uVar1) {
        *DAT_08026a40 = 4;
        eeprom_write_word_with_retry(address,DAT_08026a48);
        diagnostic_record(0x10,1);
        return;
      }
      *DAT_08026a40 = uVar1;
      return;
    }
    *DAT_08026a40 = 4;
    eeprom_write_word_with_retry(address,DAT_08026a48);
    diagnostic_record(0x10,2);
  }
  return;
}


/* @080268c0 device_record_seed_from_template WARN */

void __stdcall_softfp device_record_seed_from_template(void)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint *data;
  uint local_34 [8];
  
  mem_fill_aligned(local_34,0x1c,0);
  puVar1 = DAT_08026a4c;
  uVar5 = 0;
  puVar3 = DAT_08026a4c;
  data = DAT_08026a4c;
  for (uVar4 = 0; uVar4 < 0x5f; uVar4 = uVar4 + 1) {
    eeprom_write_word_with_retry(puVar3,*(uint *)(DAT_080269ac + uVar4 * 4));
    puVar3 = puVar3 + 1;
  }
  uVar4 = crc32_words(data,0x17c);
  eeprom_write_word_with_retry(puVar1 + 0x5f,uVar4);
  iVar2 = DAT_08026a30;
  if (uVar4 == puVar1[0x5f]) {
    for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 4) {
      device_record_update_word_crc
                ((uint *)((int)puVar1 + uVar4 + 0x30),*(uint *)(iVar2 + uVar4 + 0x30));
    }
    for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 4) {
      device_record_update_word_crc
                ((uint *)((int)puVar1 + uVar4 + 0x40),*(uint *)(iVar2 + uVar4 + 0x40));
    }
    device_record_update_word_crc(puVar1 + 0x14,*(uint *)(iVar2 + 0x50));
    device_record_update_word_crc(puVar1 + 0x15,*(uint *)(iVar2 + 0x58));
    puVar3 = DAT_08026a50;
    device_record_update_word_crc(puVar1 + 0x16,DAT_08026a50[5]);
    device_record_update_word_crc(puVar1 + 0x17,puVar3[1]);
    device_record_update_word_crc(puVar1 + 0x18,*puVar3);
    iVar2 = format_to_string((char *)local_34,s__08X_08X_08X_08026a58,puVar3[5],puVar3[1],*puVar3);
    if (0 < iVar2) {
      for (; uVar5 < 0x1c; uVar5 = uVar5 + 4) {
        device_record_update_word_crc
                  ((uint *)((int)puVar1 + uVar5 + 100),*(uint *)((int)local_34 + uVar5));
      }
    }
    return;
  }
  diagnostic_record(5,0x1c8);
                    /* WARNING: Subroutine does not return */
  fatal_error_loop();
}


/* @080269b0 device_record_merge_fields OK */

void __stdcall_softfp device_record_merge_fields(void *record)

{
  int iVar1;
  uint value;
  uint uVar2;
  
  iVar1 = DAT_08026a4c;
  device_record_update_word_crc((uint *)(DAT_08026a4c + 0x80),*(uint *)((int)record + 0x80));
  device_record_update_word_crc((uint *)(iVar1 + 0x84),*(uint *)((int)record + 0x84));
  device_record_update_word_crc((uint *)(iVar1 + 0x94),*(uint *)((int)record + 0x94));
  device_record_update_word_crc((uint *)(iVar1 + 0x98),*(uint *)((int)record + 0x98));
  device_record_update_word_crc((uint *)(iVar1 + 0xb4),*(uint *)((int)record + 0xb4));
  for (uVar2 = 0; uVar2 < 0xc; uVar2 = uVar2 + 4) {
    value = read_word_at_index((void *)((int)record + uVar2 + 0xb8),0);
    device_record_update_word_crc((uint *)(iVar1 + uVar2 + 0xb8),value);
  }
  if (*(uint *)(iVar1 + 200) == 0) {
    device_record_update_word_crc((uint *)(iVar1 + 200),*(uint *)((int)record + 200));
    device_record_update_word_crc((uint *)(iVar1 + 0xd4),*(uint *)((int)record + 0xd4));
    state_update_word_and_crc((uint *)DWORD_08026a54,*(uint *)(iVar1 + 0xd4));
  }
  return;
}


/* @08026a68 app_usb_start_device_stack OK */

void __stdcall_softfp app_usb_start_device_stack(void)

{
  L434_USB_DevicePrefix *dev;
  
  dev = DAT_08026ab8;
  app_usb_device_init(DAT_08026ab8,DAT_08026abc,0);
  app_usb_register_class(dev,DAT_08026ac0);
  app_usb_register_storage(dev,DAT_08026ac4);
  app_usb_device_start(dev);
  return;
}


/* @08026a8e app_usb_deinit_and_reset OK */

void __stdcall_softfp app_usb_deinit_and_reset(void)

{
  uint *puVar1;
  
  if (DAT_08026ab8->class_ops == (byte *)0x0) {
    return;
  }
  app_usb_device_deinit(DAT_08026ab8);
  puVar1 = DAT_08026ac8;
  *DAT_08026ac8 = *DAT_08026ac8 | 0x800000;
  *puVar1 = DAT_08026acc & *puVar1;
  return;
}


/* @08026ad0 f32_trunc_u64_sat OK */

/* Alternate entry tested in Unicorn on ten finite inputs incl negative and overflow. Negative =>
   zero, else falls into shared magnitude core at +4. No live caller established. Inspect assembly
   for implicit shifted register. */

ulonglong __stdcall_softfp f32_trunc_u64_sat(float x)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (!CARRY4((uint)x,(uint)x)) {
    uVar2 = (uint)ABS(x) >> 0x17;
    if (-1 < (int)(uVar2 - 0x7f)) {
      uVar1 = (int)x << 8 | 0x80000000;
      iVar3 = uVar2 - 0x9e;
      if (iVar3 != 0 && 0x1e < (int)(uVar2 - 0x7f)) {
        if (uVar2 - 0xbe == 0 || iVar3 < 0x20) {
          return CONCAT44(uVar1 >> (-(uVar2 - 0xbe) & 0xff),uVar1 << (uVar2 - 0x9e & 0xff));
        }
        return 0xffffffffffffffff;
      }
      uVar1 = uVar1 >> (-iVar3 & 0xffU);
      goto LAB_08026aec;
    }
  }
  uVar1 = 0;
LAB_08026aec:
  return (ulonglong)uVar1;
}


/* @08026ad4 f32_magnitude_u64_core OK */

ulonglong __stdcall_softfp f32_magnitude_u64_core(uint raw,uint unused,uint doubled)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = doubled >> 0x18;
  if ((int)(uVar2 - 0x7f) < 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = raw << 8 | 0x80000000;
    iVar3 = uVar2 - 0x9e;
    if (iVar3 != 0 && 0x1e < (int)(uVar2 - 0x7f)) {
      if (uVar2 - 0xbe == 0 || iVar3 < 0x20) {
        return CONCAT44(uVar1 >> (-(uVar2 - 0xbe) & 0xff),uVar1 << (uVar2 - 0x9e & 0xff));
      }
      return 0xffffffffffffffff;
    }
    uVar1 = uVar1 >> (-iVar3 & 0xffU);
  }
  return (ulonglong)uVar1;
}


/* @08026b0c f64_exp_scaled OK */

double __stdcall_softfp f64_exp_scaled(double x,double scale,int exponent)

{
  int iVar1;
  undefined4 extraout_r0;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  char cVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  int local_30;
  int local_2c;
  undefined8 local_20;
  
  uVar3 = (uint)((ulonglong)x >> 0x20);
  uVar5 = SUB84(x,0);
  local_20._0_4_ = SUB84(scale,0);
  local_20._4_4_ = (uint)((ulonglong)scale >> 0x20);
  if (((int)(uVar3 << 1) >> 0x15 == -1) ||
     (((((DAT_08026d40 & uVar3) == 0 && ((DAT_08026d3c & uVar5) == 0)) ||
       ((int)(local_20._4_4_ << 1) >> 0x15 == -1)) ||
      (((DAT_08026d40 & local_20._4_4_) == 0 && ((DAT_08026d3c & (uint)local_20) == 0)))))) {
    iVar1 = (int)(uVar3 << 1) >> 0x15;
    if ((iVar1 == -1) && (((ulonglong)x & 0xfffff00000000) != 0)) {
      return x;
    }
    iVar2 = (int)(local_20._4_4_ << 1) >> 0x15;
    if ((iVar2 == -1) && (((ulonglong)scale & 0xfffff00000000) != 0)) {
      return scale;
    }
    if ((((DAT_08026d40 & local_20._4_4_) != 0) || ((DAT_08026d3c & (uint)local_20) != 0)) &&
       ((iVar2 != -1 || (((ulonglong)scale & 0xfffff00000000) != 0)))) {
      if (((DAT_08026d40 & uVar3) == 0) && ((DAT_08026d3c & uVar5) == 0)) {
        uVar5 = (local_20._4_4_ & 0x7fffffff) >> 0x14;
        iVar1 = uVar5 + exponent;
        if ((uVar5 == 0) || (iVar1 < 1)) {
          local_20._4_4_ = local_20._4_4_ & 0x80000000;
          local_20._0_4_ = 0;
        }
        else if (iVar1 < DAT_08026ea4) {
          local_20._4_4_ = iVar1 * 0x100000 | DAT_08026ea8 & local_20._4_4_;
        }
        else {
          local_20._4_4_ = local_20._4_4_ & 0x80000000 | DAT_08026ea4 << 0x14;
          local_20._0_4_ = 0;
        }
        return local_20;
      }
      if ((iVar1 == -1) && (((ulonglong)x & 0xfffff00000000) == 0)) {
        dVar7 = f64_mul(scale,x);
        return dVar7;
      }
      return (double)((ulonglong)(local_20._4_4_ & 0x80000000) << 0x20);
    }
    if (iVar1 != -1) {
      return scale;
    }
    if (((ulonglong)x & 0xfffff00000000) != 0) {
      return scale;
    }
    return (double)CONCAT44(DAT_08026d40,DAT_08026d3c);
  }
  dVar7 = x;
  if ((longlong)x < 0) {
    dVar7 = (double)CONCAT44((-0x80000000 - uVar3) - (uint)(uVar5 != 0),-uVar5);
  }
  local_2c = (int)((ulonglong)dVar7 >> 0x20);
  local_30 = SUB84(dVar7,0);
  iVar1 = DAT_08026e54;
  if (DAT_08026e54 < 0) {
    iVar1 = -0x80000000 - DAT_08026e54;
  }
  if (local_2c < iVar1) {
    local_20._4_4_ = local_20._4_4_ & 0x80000000;
LAB_08026cba:
    return (double)((ulonglong)local_20._4_4_ << 0x20);
  }
  iVar1 = DAT_08026e58;
  if (DAT_08026e58 < 0) {
    iVar1 = -0x80000000 - DAT_08026e58;
  }
  if ((iVar1 <= local_2c) && ((iVar1 < local_2c || (local_30 != 0)))) {
    local_20._4_4_ = local_20._4_4_ & 0x80000000 | DAT_08026e5c;
    goto LAB_08026cba;
  }
  dVar7 = f64_mul((double)CONCAT44(DAT_08026e64,DAT_08026e60),x);
  dVar7 = f64_add(dVar7,(double)((ulonglong)
                                 ((uint)((ulonglong)dVar7 >> 0x20) & 0x80000000 | DAT_08026e9c) <<
                                0x20));
  iVar1 = f64_trunc_i32_sat(dVar7);
  dVar7 = i32_to_f64(iVar1);
  dVar8 = f64_mul((double)CONCAT44(DAT_08026e6c,DAT_08026e68),dVar7);
  dVar8 = f64_sub(x,dVar8);
  dVar7 = f64_mul((double)CONCAT44(DAT_08026e74,DAT_08026e70),dVar7);
  dVar7 = f64_sub(dVar8,dVar7);
  cVar6 = '\0';
  f64_compare_flags(ABS(dVar7),(double)((ulonglong)DAT_08026e78 << 0x20));
  if (cVar6 != '\0') {
    dVar8 = f64_mul((double)CONCAT44((int)((ulonglong)dVar7 >> 0x20),extraout_r0),dVar7);
    dVar9 = f64_mul((double)CONCAT44(DAT_08026e80,DAT_08026e7c),dVar8);
    dVar9 = f64_add(dVar9,(double)CONCAT44(DAT_08026e88,DAT_08026e84));
    dVar9 = f64_mul(dVar9,dVar8);
    dVar10 = f64_mul((double)CONCAT44(DAT_08026e90,DAT_08026e8c),dVar8);
    dVar10 = f64_add(dVar10,(double)CONCAT44(DAT_08026e98,DAT_08026e94));
    dVar8 = f64_mul(dVar10,dVar8);
    dVar8 = f64_add(dVar8,(double)((ulonglong)DAT_08026e9c << 0x20));
    dVar7 = f64_mul(dVar8,dVar7);
    dVar8 = f64_add(dVar9,dVar7);
    dVar8 = f64_add(dVar8,(double)((ulonglong)DAT_08026ea0 << 0x20));
    dVar7 = f64_sub(dVar9,dVar7);
    dVar7 = f64_add(dVar7,(double)((ulonglong)DAT_08026ea0 << 0x20));
    dVar7 = f64_div(dVar8,dVar7);
    scale = f64_mul(dVar7,scale);
  }
  uVar3 = (uint)((ulonglong)scale >> 0x20);
  uVar5 = SUB84(scale,0);
  uVar4 = (uVar3 & 0x7fffffff) >> 0x14;
  iVar1 = uVar4 + iVar1 + exponent;
  if ((uVar4 == 0) || (iVar1 < 1)) {
    uVar3 = uVar3 & 0x80000000;
  }
  else {
    if (iVar1 < DAT_08026ea4) {
      uVar3 = iVar1 * 0x100000 | DAT_08026ea8 & uVar3;
      goto LAB_08026e24;
    }
    uVar3 = uVar3 & 0x80000000 | DAT_08026ea4 << 0x14;
  }
  uVar5 = 0;
LAB_08026e24:
  if (((DAT_08026e50 & uVar3) == 0) && ((DAT_08026e4c & uVar5) == 0)) {
    return (double)CONCAT44(uVar3,uVar5);
  }
  if ((int)(uVar3 << 1) >> 0x15 != -1) {
    return (double)CONCAT44(uVar3,uVar5);
  }
  return (double)CONCAT44(uVar3,uVar5);
}


/* @08026eac app_verify_own_crc WARN */

void __stdcall_softfp app_verify_own_crc(void)

{
  void *pvVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  uint uVar5;
  
  iVar4 = DAT_08026f04;
  pvVar3 = DAT_08026f00;
  iVar2 = DAT_08026efc;
  pvVar1 = DAT_08026ef8;
  uVar5 = crc32_words(DAT_08026ef8,(DAT_08026efc - (int)DAT_08026ef8) + 1);
  if (((pvVar1 == pvVar3) && (iVar2 == iVar4)) && (*DAT_08026f08 == uVar5)) {
    return;
  }
  diagnostic_record(9,0x124);
                    /* WARNING: Subroutine does not return */
  fatal_error_loop();
}


/* @08026eea app_mark_boot_request OK */

void __stdcall_softfp app_mark_boot_request(void)

{
  eeprom_write_word_with_retry(DAT_08026f10,DAT_08026f0c);
  return;
}


/* @08026f14 app_enable_syscfg_and_set_tick_priority OK */

void __stdcall_softfp app_enable_syscfg_and_set_tick_priority(void)

{
  *DAT_08026f30 = *DAT_08026f30 | 1;
  app_hal_set_priority(-1,0);
  return;
}


/* @08026f34 app_gpio_init OK */

void __stdcall_softfp app_gpio_init(L434_GpioPort *port,L434_GpioConfig *cfg)

{
  sbyte sVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  int iVar8;
  
  for (uVar2 = 0; cfg->pins >> (uVar2 & 0xff) != 0; uVar2 = uVar2 + 1) {
    iVar3 = 1;
    uVar5 = 1 << (uVar2 & 0xff);
    uVar6 = uVar5 & cfg->pins;
    if (uVar6 != 0) {
      if ((cfg->mode == 2) || (cfg->mode == 0x12)) {
        iVar8 = (uVar2 & 7) << 2;
        (&port->AFRL)[uVar2 >> 3] =
             cfg->alternate << iVar8 | (&port->AFRL)[uVar2 >> 3] & ~(0xf << iVar8);
      }
      uVar4 = cfg->mode;
      if ((((uVar4 == 1) || (uVar4 == 2)) || (uVar4 == 0x11)) || (uVar4 == 0x12)) {
        port->OSPEEDR =
             cfg->speed << (uVar2 << 1 & 0xff) | port->OSPEEDR & ~(3 << (uVar2 << 1 & 0xff));
        port->OTYPER = (cfg->mode >> 4 & 1) << (uVar2 & 0xff) | port->OTYPER & ~uVar5;
      }
      sVar1 = (sbyte)(uVar2 << 1);
      port->MODER = (cfg->mode & 3) << sVar1 | port->MODER & ~(3 << sVar1);
      port->PUPDR = cfg->pull << sVar1 | ~(3 << sVar1) & port->PUPDR;
      if ((int)(cfg->mode << 3) < 0) {
        *DAT_080270cc = *DAT_080270cc | 1;
        puVar7 = (uint *)(DAT_080270d0 + (uVar2 & 0xfffffffc));
        iVar8 = (uVar2 & 3) << 2;
        if (port == (L434_GpioPort *)0x50000000) {
          iVar3 = 0;
        }
        else if (port != DAT_080270d4) {
          if (port == DAT_080270d8) {
            iVar3 = 2;
          }
          else {
            iVar3 = 3;
            if (port != DAT_080270dc) {
              if (port == DAT_080270e0) {
                iVar3 = 4;
              }
              else if (port == DAT_080270b8) {
                iVar3 = 5;
              }
              else {
                iVar3 = 6;
              }
            }
          }
        }
        *puVar7 = iVar3 << iVar8 | *puVar7 & ~(0xf << iVar8);
        puVar7 = DAT_080270c8;
        uVar5 = ~uVar6;
        uVar4 = *DAT_080270c8 & uVar5;
        if ((int)(cfg->mode << 0xf) < 0) {
          uVar4 = uVar6 | uVar4;
        }
        *DAT_080270c8 = uVar4;
        uVar4 = puVar7[1] & uVar5;
        if ((int)(cfg->mode << 0xe) < 0) {
          uVar4 = uVar6 | uVar4;
        }
        puVar7[1] = uVar4;
        uVar4 = puVar7[2] & uVar5;
        if ((int)(cfg->mode << 0xb) < 0) {
          uVar4 = uVar6 | uVar4;
        }
        puVar7[2] = uVar4;
        uVar5 = uVar5 & puVar7[3];
        if ((int)(cfg->mode << 10) < 0) {
          uVar5 = uVar6 | uVar5;
        }
        puVar7[3] = uVar5;
      }
    }
  }
  return;
}


/* @080270bc gpio_write_mask OK */

void __stdcall_softfp gpio_write_mask(L434_GpioPort *port,uint pins,int high)

{
  if (high != 0) {
    port->BSRR = pins;
    return;
  }
  port->BRR = pins;
  return;
}


/* @080270e4 constraint_abort OK */

void __stdcall_softfp constraint_abort(void)

{
  app_semihost_exit();
  return;
}


/* @080270ee app_I2C3_trap WARN */

void __stdcall_softfp app_I2C3_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080270f0 div64_zero_hook OK */

void __stdcall_softfp div64_zero_hook(void)

{
  return;
}


/* @080270f2 time_dst_unknown OK */

int __stdcall_softfp time_dst_unknown(L434_TM *tm)

{
  return -1;
}


/* @080270f8 time_format_number OK */

char * __stdcall_softfp
time_format_number(char *dst,int value,int width,int *length,int modifier,int *locale)

{
  char *pcVar1;
  char *pcVar2;
  ulonglong uVar3;
  
  if ((modifier != 0x4f) ||
     (pcVar1 = locale_get_field((char *)locale[0x12],value,length), *length < 1)) {
    *length = width;
    pcVar2 = dst;
    if (value < 0) {
      *length = width + 1;
      *dst = '-';
      pcVar2 = dst + 1;
      value = -value;
    }
    pcVar2 = pcVar2 + width;
    *pcVar2 = '\0';
    while (width = width + -1, pcVar1 = dst, -1 < width) {
      pcVar2 = pcVar2 + -1;
      uVar3 = signed_divmod(value,10);
      *pcVar2 = (char)(uVar3 >> 0x20) + '0';
      uVar3 = signed_divmod(value,10);
      value = (int)uVar3;
    }
  }
  return pcVar1;
}


/* @0802715a time_leap_year_test OK */

int __stdcall_softfp time_leap_year_test(int year_since_1900)

{
  ulonglong uVar1;
  
  if (year_since_1900 != ((int)(((uint)(year_since_1900 >> 1) >> 0x1e) + year_since_1900) >> 2) * 4)
  {
    return 0;
  }
  uVar1 = signed_divmod(year_since_1900,100);
  if ((int)(uVar1 >> 0x20) != 0) {
    return 1;
  }
  if (year_since_1900 < 1) {
    if ((year_since_1900 < 0) &&
       (uVar1 = signed_divmod(year_since_1900,DAT_080272f4), (int)uVar1 == 300)) {
      return 1;
    }
  }
  else {
    uVar1 = signed_divmod(year_since_1900,400);
    if ((int)uVar1 == 100) {
      return 1;
    }
  }
  return 0;
}


/* @080271a4 time_iso_week_index OK */

int __stdcall_softfp time_iso_week_index(int year,int weekday,int yday)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  
  uVar5 = signed_divmod(weekday + 6,7);
  uVar5 = signed_divmod((yday + 7) - (int)(uVar5 >> 0x20),7);
  iVar3 = (int)uVar5;
  if (year != ((int)(((uint)(year >> 1) >> 0x1e) + year) >> 2) * 4) goto LAB_080271ec;
  uVar5 = signed_divmod(year,100);
  if ((int)(uVar5 >> 0x20) == 0) {
    if (year < 1) {
      if ((year < 0) && (uVar5 = signed_divmod(year,DAT_080272f4), (int)uVar5 == 300))
      goto LAB_08027232;
    }
    else {
      uVar5 = signed_divmod(year,400);
      if ((int)uVar5 == 100) goto LAB_08027232;
    }
LAB_080271ec:
    iVar4 = 0;
  }
  else {
LAB_08027232:
    iVar4 = 1;
  }
  iVar1 = yday - iVar4;
  uVar5 = signed_divmod((0x173 - yday) + weekday,7);
  iVar2 = (int)(uVar5 >> 0x20);
  uVar5 = signed_divmod(iVar2 + iVar4 + 0x16d,7);
  iVar4 = (int)(uVar5 >> 0x20);
  if (iVar1 < 0x16c) {
    if (0x16a < iVar1) goto LAB_0802723e;
    if (0x169 < iVar1) goto LAB_08027246;
LAB_08027250:
    if (((iVar2 == 2) || (iVar2 == 3)) || (iVar2 == 4)) {
      iVar3 = iVar3 + 1;
    }
  }
  else {
    if (iVar4 != 2) {
LAB_0802723e:
      if (iVar4 != 3) {
LAB_08027246:
        if (iVar4 != 4) goto LAB_08027250;
      }
    }
    iVar3 = -1;
  }
  return iVar3;
}


/* @08027262 time_iso_week_year OK */

int __stdcall_softfp time_iso_week_year(int year,int weekday,int yday)

{
  int iVar1;
  
  iVar1 = time_iso_week_index(year,weekday,yday);
  if (iVar1 == 0) {
    return year + -1;
  }
  if (0 < iVar1) {
    return year;
  }
  return year + 1;
}


/* @0802727c time_compare_era_date OK */

int __stdcall_softfp time_compare_era_date(L434_TM *tm,char *text)

{
  int iVar1;
  int iVar2;
  char *in_r3;
  char *text_00;
  char *local_10;
  
  local_10 = in_r3;
  iVar1 = parse_strtol(text,&local_10,10);
  if ((text == local_10) || (*local_10 != '/')) {
    return 2;
  }
  iVar2 = tm->year + DAT_080272f8;
  if (iVar1 == iVar2) {
    text_00 = local_10 + 1;
    iVar1 = parse_strtol(text_00,&local_10,10);
    if (text_00 == local_10) {
      return 2;
    }
    if (*local_10 != '/') {
      return 2;
    }
    iVar2 = tm->mon + 1;
    if (iVar1 == iVar2) {
      iVar1 = parse_strtol(local_10 + 1,&local_10,10);
      if (text_00 == local_10) {
        return 2;
      }
      iVar2 = tm->mday;
      if (iVar1 == iVar2) {
        return 0;
      }
    }
  }
  if (iVar1 <= iVar2) {
    return 1;
  }
  return -1;
}


/* @080272fc time_find_era OK */

char * __stdcall_softfp time_find_era(L434_TM *tm,int *locale)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  int index;
  int *piStack_20;
  int *local_1c;
  
  index = 0;
  piStack_20 = locale;
  local_1c = locale;
  do {
    pcVar1 = locale_get_field((char *)local_1c[0x11],index,(int *)&piStack_20);
    if (*pcVar1 == '\0') {
      return (char *)(BYTE_ARRAY_08027392 + 2);
    }
    pcVar2 = locale_get_field(pcVar1 + 1,1,(int *)&piStack_20);
    iVar3 = time_compare_era_date(tm,pcVar2);
    if (*pcVar1 == '-') {
      if ((iVar3 == -1) || (iVar3 == 0)) goto LAB_0802734c;
    }
    else if ((*pcVar1 == '+') && ((iVar3 == 0 || (iVar3 == 1)))) {
LAB_0802734c:
      pcVar2 = locale_get_field(pcVar1 + 1,2,(int *)&piStack_20);
      if ((*pcVar2 == *pcVar1) && (pcVar2[1] == '*')) {
        return pcVar1;
      }
      iVar3 = time_compare_era_date(tm,pcVar2);
      if (*pcVar1 == '-') {
        if (iVar3 == 0) {
          return pcVar1;
        }
        if (iVar3 == 1) {
          return pcVar1;
        }
      }
      else if (*pcVar1 == '+') {
        if (iVar3 == -1) {
          return pcVar1;
        }
        if (iVar3 == 0) {
          return pcVar1;
        }
      }
    }
    index = index + 1;
  } while( true );
}


/* @08027398 time_expand_conversion OK */

char * __stdcall_softfp
time_expand_conversion(L434_TM *tm,int *locale,int modifier,int spec,int *length,char *scratch)

{
  char *text;
  int iVar1;
  byte *s;
  char *pcVar2;
  int iVar3;
  uint index;
  int iVar4;
  ulonglong uVar5;
  char *in_stack_ffffffd8;
  int local_20;
  int local_1c;
  char local_18;
  
  local_18 = (char)modifier;
  switch(spec) {
  case 0x25:
    scratch = (char *)(BYTE_ARRAY_08027941 + 7);
    iVar3 = 1;
    goto LAB_0802791e;
  default:
    *scratch = '%';
    scratch[1] = (char)spec;
    scratch[2] = '\0';
    iVar3 = 2;
    goto LAB_0802791e;
  case 0x41:
    index = tm->wday * 2 + 1;
    pcVar2 = (char *)locale[3];
    goto LAB_080278f4;
  case 0x42:
    index = tm->mon * 2 + 1;
    pcVar2 = (char *)locale[6];
    goto LAB_080278f4;
  case 0x43:
    if (modifier == 0x45) {
      pcVar2 = time_find_era(tm,locale);
      pcVar2 = locale_get_field(pcVar2 + 1,3,length);
      if (*pcVar2 != '\0') {
        return pcVar2;
      }
    }
    pcVar2 = (char *)(modifier & 0xff);
    uVar5 = signed_divmod(tm->year,100);
    s = (byte *)time_format_number(scratch,(int)uVar5 + 0x13,2,length,(int)pcVar2,locale);
    break;
  case 0x44:
    scratch = (char *)((int)&DAT_08027610 + DAT_08027610);
    iVar3 = -8;
    goto LAB_0802791e;
  case 0x46:
    scratch = (char *)((int)&DAT_08027614 + DAT_08027614);
    iVar3 = -8;
    goto LAB_0802791e;
  case 0x47:
    iVar3 = time_iso_week_year(tm->year,tm->wday,tm->yday);
    s = (byte *)time_format_number(scratch,iVar3 + DAT_08027804,4,length,modifier & 0xff,locale);
    break;
  case 0x48:
    s = (byte *)time_format_number(scratch,tm->hour,2,length,modifier & 0xff,locale);
    break;
  case 0x49:
    pcVar2 = (char *)(modifier & 0xff);
    uVar5 = signed_divmod(tm->hour + 0xb,0xc);
    s = (byte *)time_format_number(scratch,(int)(uVar5 >> 0x20) + 1,2,length,(int)pcVar2,locale);
    break;
  case 0x4d:
    s = (byte *)time_format_number(scratch,tm->min,2,length,modifier & 0xff,locale);
    break;
  case 0x52:
    scratch = s__H__M_0802792c;
    iVar3 = -5;
    goto LAB_0802791e;
  case 0x53:
    s = (byte *)time_format_number(scratch,tm->sec,2,length,modifier & 0xff,locale);
    break;
  case 0x54:
    scratch = s__H__M__S_08027938;
    iVar3 = -8;
    goto LAB_0802791e;
  case 0x55:
    pcVar2 = (char *)(modifier & 0xff);
    iVar3 = tm->yday;
    uVar5 = signed_divmod(tm->wday + 7,7);
    uVar5 = signed_divmod((iVar3 + 7) - (int)(uVar5 >> 0x20),7);
    s = (byte *)time_format_number(scratch,(int)uVar5,2,length,(int)pcVar2,locale);
    break;
  case 0x56:
    pcVar2 = (char *)tm->yday;
    iVar1 = tm->wday;
    iVar4 = tm->year;
    iVar3 = time_iso_week_index(iVar4,iVar1,(int)pcVar2);
    if (iVar3 == 0) {
      iVar4 = iVar4 + -1;
      iVar3 = time_leap_year_test(iVar4);
      if (iVar3 == 0) {
        iVar3 = 0x16d;
      }
      else {
        iVar3 = 0x16e;
      }
      iVar3 = time_iso_week_index(iVar4,(iVar1 + 7) - (int)pcVar2,iVar3);
    }
    else if (iVar3 < 1) {
      iVar3 = 1;
    }
    s = (byte *)time_format_number(scratch,iVar3,2,length,modifier & 0xff,locale);
    break;
  case 0x57:
    pcVar2 = (char *)(modifier & 0xff);
    iVar3 = tm->yday;
    uVar5 = signed_divmod(tm->wday + 6,7);
    uVar5 = signed_divmod((iVar3 + 7) - (int)(uVar5 >> 0x20),7);
    s = (byte *)time_format_number(scratch,(int)uVar5,2,length,(int)pcVar2,locale);
    break;
  case 0x58:
    if (modifier == 0x45) {
      pcVar2 = (char *)locale[0xf];
    }
    else {
      pcVar2 = (char *)locale[10];
    }
    s = (byte *)locale_get_field(pcVar2,2,length);
    goto LAB_0802787a;
  case 0x59:
    if (modifier == 0x45) {
      pcVar2 = time_find_era(tm,locale);
      s = (byte *)locale_get_field(pcVar2 + 1,4,length);
      if ((*s != 0x3b) && (*length != 0)) {
        pcVar2 = string_find_char((char *)s,0x3b);
        if (pcVar2 != (char *)0x0) {
          *length = (int)pcVar2 - (int)s;
        }
        goto LAB_0802787a;
      }
    }
    s = (byte *)time_format_number(scratch,tm->year + DAT_08027928,4,length,modifier & 0xff,locale);
    break;
  case 0x5a:
    pcVar2 = time_zone_name_null();
    if (pcVar2 == (char *)0x0) {
LAB_080278fc:
      *length = 0;
      return (char *)(BYTE_ARRAY_08027941 + 3);
    }
    index = (uint)(0 < tm->isdst);
    goto LAB_080278f4;
  case 0x61:
    index = tm->wday << 1;
    pcVar2 = (char *)locale[2];
    goto LAB_080278f4;
  case 0x62:
  case 0x68:
    index = tm->mon << 1;
    pcVar2 = (char *)locale[5];
    goto LAB_080278f4;
  case 99:
    if (modifier == 0x45) {
      pcVar2 = (char *)locale[0xd];
    }
    else {
      pcVar2 = (char *)locale[8];
    }
    s = (byte *)locale_get_field(pcVar2,0,length);
    goto LAB_0802787a;
  case 100:
    s = (byte *)time_format_number(scratch,tm->mday,2,length,modifier & 0xff,locale);
    break;
  case 0x65:
    s = (byte *)time_format_number(scratch,tm->mday,2,length,modifier & 0xff,locale);
    if (*scratch == '0') {
      *scratch = ' ';
    }
    break;
  case 0x67:
    iVar3 = time_iso_week_year(tm->year,tm->wday,tm->yday);
    uVar5 = signed_divmod(iVar3,100);
    iVar3 = (int)(uVar5 >> 0x20);
    if ((longlong)uVar5 < 0) {
      iVar3 = iVar3 + 100;
    }
    s = (byte *)time_format_number(scratch,iVar3,2,length,modifier & 0xff,locale);
    break;
  case 0x6a:
    s = (byte *)time_format_number(scratch,tm->yday + 1,3,length,modifier & 0xff,locale);
    break;
  case 0x6d:
    s = (byte *)time_format_number(scratch,tm->mon + 1,2,length,modifier & 0xff,locale);
    break;
  case 0x6e:
    scratch = (char *)((int)&DAT_08027618 + DAT_08027618);
    iVar3 = 1;
    goto LAB_0802791e;
  case 0x70:
    index = (uint)(0xb < tm->hour);
    pcVar2 = (char *)*locale;
LAB_080278f4:
    s = (byte *)locale_get_field(pcVar2,index,length);
    break;
  case 0x72:
    if (modifier == 0x45) {
      pcVar2 = (char *)locale[0x10];
    }
    else {
      pcVar2 = (char *)locale[0xb];
    }
    s = (byte *)locale_get_field(pcVar2,3,length);
    goto LAB_0802787a;
  case 0x74:
    scratch = (char *)(BYTE_ARRAY_08027932 + 2);
    iVar3 = 1;
    goto LAB_0802791e;
  case 0x75:
    iVar3 = tm->wday;
    if (iVar3 == 0) {
      iVar3 = 7;
    }
    s = (byte *)time_format_number(scratch,iVar3,1,length,modifier & 0xff,locale);
    break;
  case 0x77:
    s = (byte *)time_format_number(scratch,tm->wday,1,length,modifier & 0xff,locale);
    break;
  case 0x78:
    if (modifier == 0x45) {
      pcVar2 = (char *)locale[0xe];
    }
    else {
      pcVar2 = (char *)locale[9];
    }
    s = (byte *)locale_get_field(pcVar2,1,length);
LAB_0802787a:
    *length = -*length;
    break;
  case 0x79:
    uVar5 = signed_divmod(tm->year,100);
    local_20 = (int)(uVar5 >> 0x20);
    local_1c = 2;
    if ((longlong)uVar5 < 0) {
      local_20 = local_20 + 100;
    }
    if ((local_18 == 'E') && (pcVar2 = time_find_era(tm,locale), pcVar2[2] != '\0')) {
      text = locale_get_field(pcVar2 + 1,1,length);
      iVar3 = parse_strtol(text,(char **)0x0,10);
      iVar3 = (tm->year + DAT_08027804) - iVar3;
      if (*pcVar2 == '-') {
        iVar3 = -iVar3;
      }
      iVar1 = parse_strtol(pcVar2 + 2,(char **)&stack0xffffffd8,10);
      if ((pcVar2 + 2 != in_stack_ffffffd8) && (*in_stack_ffffffd8 == pcVar2[1])) {
        local_1c = 1;
        iVar4 = iVar3 + iVar1;
        while( true ) {
          uVar5 = signed_divmod(iVar4,10);
          iVar4 = (int)uVar5;
          local_20 = iVar3 + iVar1;
          if (iVar4 < 1) break;
          local_1c = local_1c + 1;
        }
      }
    }
    s = (byte *)time_format_number(scratch,local_20,local_1c,length,modifier & 0xff,locale);
    break;
  case 0x7a:
    pcVar2 = time_zone_name_null();
    if (pcVar2 == (char *)0x0) goto LAB_080278fc;
    pcVar2 = locale_get_field(pcVar2,2,length);
    if (*length < 1) {
      return pcVar2;
    }
    if (tm->isdst < 1) {
      return pcVar2;
    }
    iVar3 = parse_strtol(pcVar2,(char **)0x0,10);
    iVar3 = iVar3 + 100;
    if (iVar3 < 0) {
      *scratch = '-';
      iVar3 = -iVar3;
    }
    else {
      *scratch = '+';
    }
    pcVar2 = time_format_number(scratch + 1,iVar3,4,length,modifier & 0xff,locale);
    scratch = pcVar2 + -1;
    iVar3 = *length + 1;
LAB_0802791e:
    *length = iVar3;
    s = (byte *)scratch;
  }
  return (char *)s;
}


/* @0802794a app_usb_device_init OK */

int __stdcall_softfp app_usb_device_init(L434_USB_DevicePrefix *dev,byte *descriptors,byte id)

{
  if (dev == (L434_USB_DevicePrefix *)0x0) {
    return 2;
  }
  if (dev->class_ops != (byte *)0x0) {
    dev->class_ops = (byte *)0x0;
  }
  if (descriptors != (byte *)0x0) {
    dev->descriptors = descriptors;
  }
  dev->state = 1;
  dev->id = id;
  app_usb_ll_init(dev);
  return 0;
}


/* @08027978 app_usb_device_deinit OK */

int __stdcall_softfp app_usb_device_deinit(L434_USB_DevicePrefix *dev)

{
  dev->state = 1;
  (**(code **)(dev->class_ops + 4))(dev,dev->configuration & 0xff);
  app_usb_ll_stop(dev);
  app_usb_ll_deinit(dev);
  return 0;
}


/* @080279a2 app_usb_register_class OK */

int __stdcall_softfp app_usb_register_class(L434_USB_DevicePrefix *dev,byte *ops)

{
  if (ops != (byte *)0x0) {
    dev->class_ops = ops;
    return 0;
  }
  return 2;
}


/* @080279b6 app_usb_device_start OK */

int __stdcall_softfp app_usb_device_start(L434_USB_DevicePrefix *dev)

{
  app_usb_ll_start(dev);
  return 0;
}


/* @080279c0 app_usb_in_complete_stub OK */

int __stdcall_softfp app_usb_in_complete_stub(void)

{
  return 0;
}


/* @080279c4 app_usb_set_class_config OK */

int __stdcall_softfp app_usb_set_class_config(L434_USB_DevicePrefix *dev,byte config)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 2;
  if ((dev->class_ops != (byte *)0x0) && (iVar1 = (**(code **)dev->class_ops)(), iVar1 == 0)) {
    iVar2 = 0;
  }
  return iVar2;
}


/* @080279e0 app_usb_clear_class_config OK */

int __stdcall_softfp app_usb_clear_class_config(L434_USB_DevicePrefix *dev,byte config)

{
  undefined3 in_register_00000025;
  
  (**(code **)(dev->class_ops + 4))(dev,CONCAT31(in_register_00000025,config));
  return 0;
}


/* @080279f0 app_usb_setup_stage OK */

int __stdcall_softfp app_usb_setup_stage(L434_USB_DevicePrefix *dev,byte *packet)

{
  byte bVar1;
  uint uVar2;
  L434_USB_Request *req;
  
  req = &dev->request;
  app_usb_parse_setup(req,packet);
  dev->ep0_state = 1;
  dev->ep0_length = (uint)(dev->request).wLength;
  bVar1 = (dev->request).bmRequest;
  uVar2 = bVar1 & 0x1f;
  if ((bVar1 & 0x1f) == 0) {
    app_usb_device_request(dev,req);
  }
  else if (uVar2 == 2) {
    app_usb_endpoint_request(dev,req);
  }
  else if (uVar2 < 2) {
    app_usb_interface_request(dev,req);
  }
  else {
    app_usb_ll_stall_ep(dev,bVar1 & 0x80);
  }
  return 0;
}


/* @08027a4a app_usb_out_stage OK */

int __stdcall_softfp app_usb_out_stage(L434_USB_DevicePrefix *dev,byte ep,byte *data)

{
  undefined3 in_register_00000025;
  uint uVar1;
  
  if (CONCAT31(in_register_00000025,ep) == 0) {
    if (dev->ep0_state == 3) {
      uVar1 = dev->ep0_out_remaining;
      if (dev->ep0_out_max_packet < uVar1) {
        uVar1 = uVar1 - dev->ep0_out_max_packet;
        dev->ep0_out_remaining = uVar1;
        if (dev->ep0_out_max_packet <= uVar1) {
          uVar1 = dev->ep0_out_max_packet;
        }
        app_usb_control_continue_out(dev,data,(ushort)uVar1);
      }
      else {
        if ((*(code **)(dev->class_ops + 0x10) != (code *)0x0) && (dev->state == 3)) {
          (**(code **)(dev->class_ops + 0x10))(dev);
        }
        app_usb_control_send_status(dev);
      }
    }
  }
  else if ((*(code **)(dev->class_ops + 0x18) != (code *)0x0) && (dev->state == 3)) {
    (**(code **)(dev->class_ops + 0x18))(dev);
  }
  return 0;
}


/* @08027ab6 app_usb_in_stage OK */

int __stdcall_softfp app_usb_in_stage(L434_USB_DevicePrefix *dev,byte ep,byte *data)

{
  undefined3 in_register_00000025;
  uint uVar1;
  uint dividend;
  ulonglong uVar2;
  
  if (CONCAT31(in_register_00000025,ep) == 0) {
    if (dev->ep0_state == 2) {
      uVar1 = dev->ep0_in_max_packet;
      if (uVar1 < dev->ep0_in_remaining) {
        uVar1 = dev->ep0_in_remaining - uVar1;
        dev->ep0_in_remaining = uVar1;
        app_usb_control_continue_in(dev,data,(ushort)uVar1);
        app_usb_ll_prepare_receive(dev,0,(byte *)0x0,0);
      }
      else {
        dividend = dev->ep0_in_length;
        uVar2 = unsigned_divmod(dividend,uVar1);
        if ((((int)(uVar2 >> 0x20) == 0) && (uVar1 <= dividend)) && (dividend < dev->ep0_length)) {
          app_usb_control_continue_in(dev,(byte *)0x0,0);
          dev->ep0_length = 0;
          app_usb_ll_prepare_receive(dev,0,(byte *)0x0,0);
        }
        else {
          if ((*(code **)(dev->class_ops + 0xc) != (code *)0x0) && (dev->state == 3)) {
            (**(code **)(dev->class_ops + 0xc))(dev);
          }
          app_usb_control_receive_status(dev);
        }
      }
    }
    if (dev->field_0x200 == '\x01') {
      app_usb_in_complete_stub();
      dev->field_0x200 = 0;
    }
  }
  else if ((*(code **)(dev->class_ops + 0x14) != (code *)0x0) && (dev->state == 3)) {
    (**(code **)(dev->class_ops + 0x14))(dev);
  }
  return 0;
}


/* @08027b64 app_usb_bus_reset OK */

int __stdcall_softfp app_usb_bus_reset(L434_USB_DevicePrefix *dev)

{
  app_usb_ll_open_ep(dev,0,0,0x40);
  dev->ep0_out_max_packet = 0x40;
  app_usb_ll_open_ep(dev,0x80,0,0x40);
  dev->ep0_in_max_packet = 0x40;
  dev->state = 1;
  if (dev->class_data != (byte *)0x0) {
    (**(code **)(dev->class_ops + 4))(dev,dev->configuration & 0xff);
  }
  return 0;
}


/* @08027ba8 app_usb_set_speed OK */

int __stdcall_softfp app_usb_set_speed(L434_USB_DevicePrefix *dev,int speed)

{
  dev->speed = speed;
  return 0;
}


/* @08027bae app_usb_suspend OK */

int __stdcall_softfp app_usb_suspend(L434_USB_DevicePrefix *dev)

{
  dev->previous_state = dev->state;
  dev->state = 4;
  return 0;
}


/* @08027bc0 app_usb_resume OK */

int __stdcall_softfp app_usb_resume(L434_USB_DevicePrefix *dev)

{
  dev->state = dev->previous_state;
  return 0;
}


/* @08027bce app_usb_start_of_frame OK */

int __stdcall_softfp app_usb_start_of_frame(L434_USB_DevicePrefix *dev)

{
  if ((dev->state == 3) && (*(code **)(dev->class_ops + 0x1c) != (code *)0x0)) {
    (**(code **)(dev->class_ops + 0x1c))();
  }
  return 0;
}


/* @08027bea app_TIM22_trap WARN */

void __stdcall_softfp app_TIM22_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08027bec app_usb_msc_init OK */

int __stdcall_softfp app_usb_msc_init(L434_USB_DevicePrefix *dev,byte config)

{
  byte *pbVar1;
  
  if (dev->speed == 0) {
    app_usb_ll_open_ep(dev,1,2,0x200);
    app_usb_ll_open_ep(dev,0x81,2,0x200);
  }
  else {
    app_usb_ll_open_ep(dev,1,2,0x40);
    app_usb_ll_open_ep(dev,0x81,2,0x40);
  }
  pbVar1 = app_usb_static_class_buffer();
  dev->class_data = pbVar1;
  if (pbVar1 == (byte *)0x0) {
    return 1;
  }
  app_bot_init((L434_AppMSC *)dev);
  return 0;
}


/* @08027c4a app_usb_msc_deinit OK */

int __stdcall_softfp app_usb_msc_deinit(L434_USB_DevicePrefix *dev,byte config)

{
  app_usb_ll_close_ep(dev,1);
  app_usb_ll_close_ep(dev,0x81);
  app_bot_deinit((L434_AppMSC *)dev);
  if (dev->class_data != (byte *)0x0) {
    app_usb_static_free_noop();
    dev->class_data = (byte *)0x0;
  }
  return 0;
}


/* @08027c7a app_usb_msc_setup OK */

int __stdcall_softfp app_usb_msc_setup(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  undefined4 uVar2;
  byte *data;
  
  data = dev->class_data;
  bVar1 = req->bmRequest;
  if ((bVar1 & 0x60) == 0) {
    bVar1 = req->bRequest;
    if (bVar1 == 1) {
      app_usb_ll_flush_ep(dev,(uint)(byte)req->wIndex);
      app_usb_ll_close_ep(dev,(uint)(byte)req->wIndex);
      if ((int)((uint)(byte)req->wIndex << 0x18) < 0) {
        if (dev->speed == 0) {
          app_usb_ll_open_ep(dev,0x81,2,0x200);
        }
        else {
          app_usb_ll_open_ep(dev,0x81,2,0x40);
        }
      }
      else if (dev->speed == 0) {
        app_usb_ll_open_ep(dev,1,2,0x200);
      }
      else {
        app_usb_ll_open_ep(dev,1,2,0x40);
      }
      app_bot_clear_feature_complete((L434_AppMSC *)dev,(byte)req->wIndex);
    }
    else if (bVar1 == 10) {
      app_usb_control_send(dev,data + 4,1);
    }
    else if (bVar1 == 0xb) {
      *(uint *)(data + 4) = (uint)(byte)req->wValue;
    }
  }
  else if ((bVar1 & 0x60) == 0x20) {
    if (req->bRequest == 0xfe) {
      if (((req->wValue != 0) || (req->wLength != 1)) || (-1 < (int)((uint)bVar1 << 0x18)))
      goto LAB_08027cdc;
      uVar2 = (**(code **)(dev->storage_ops + 0x18))();
      *(undefined4 *)data = uVar2;
      app_usb_control_send(dev,data,1);
    }
    else {
      if (((req->bRequest != 0xff) || (req->wValue != 0)) ||
         ((req->wLength != 0 || ((int)((uint)bVar1 << 0x18) < 0)))) {
LAB_08027cdc:
        app_usb_stall_control_pipe(dev);
        return 2;
      }
      app_bot_reset((L434_AppMSC *)dev);
    }
  }
  return 0;
}


/* @08027d78 app_usb_msc_in OK */

int __stdcall_softfp app_usb_msc_in(L434_USB_DevicePrefix *dev,byte ep)

{
  app_bot_data_in((L434_AppMSC *)dev,ep);
  return 0;
}


/* @08027d82 app_usb_msc_out OK */

int __stdcall_softfp app_usb_msc_out(L434_USB_DevicePrefix *dev,byte ep)

{
  app_bot_data_out((L434_AppMSC *)dev,ep);
  return 0;
}


/* @08027d8c app_usb_msc_high_speed_config OK */

byte * __stdcall_softfp app_usb_msc_high_speed_config(ushort *length)

{
  *length = 0x20;
  return DAT_08027dc4;
}


/* @08027d94 app_usb_msc_full_speed_config OK */

byte * __stdcall_softfp app_usb_msc_full_speed_config(ushort *length)

{
  byte *pbVar1;
  
  *length = 0x20;
  pbVar1 = DAT_08027dc8;
  if (*DAT_08027dcc == 1) {
    DAT_08027dc8[0xf] = 2;
    return pbVar1;
  }
  DAT_08027dc8[0xf] = 6;
  return pbVar1;
}


/* @08027dae app_usb_msc_other_speed_config OK */

byte * __stdcall_softfp app_usb_msc_other_speed_config(ushort *length)

{
  *length = 0x20;
  return DAT_08027dd0;
}


/* @08027db6 app_usb_msc_qualifier OK */

byte * __stdcall_softfp app_usb_msc_qualifier(ushort *length)

{
  *length = 10;
  return DAT_08027dd4;
}


/* @08027dd8 app_usb_register_storage OK */

int __stdcall_softfp app_usb_register_storage(L434_USB_DevicePrefix *dev,byte *ops)

{
  if (ops != (byte *)0x0) {
    dev->storage_ops = ops;
  }
  return 0;
}


/* @08027de6 app_I2C1_trap WARN */

void __stdcall_softfp app_I2C1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08027de8 app_semihost_exit OK */

void __stdcall_softfp app_semihost_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}


/* @08027df4 locale_get_field OK */

char * __stdcall_softfp locale_get_field(char *list,int index,int *length)

{
  byte bVar1;
  char *pcVar2;
  uint uVar3;
  
  bVar1 = *list;
  if (bVar1 != 0) {
    list = list + 1;
  }
  while( true ) {
    pcVar2 = string_find_char(list,(uint)bVar1);
    if (pcVar2 == (char *)0x0) {
      uVar3 = string_length(list);
      pcVar2 = list + uVar3;
    }
    if (index < 1) break;
    if (*pcVar2 == '\0') {
      *length = 0;
      return pcVar2;
    }
    index = index + -1;
    list = pcVar2 + 1;
  }
  *length = (int)pcVar2 - (int)list;
  return list;
}


/* @08027e34 parse_strtol_checked OK */

int __stdcall_softfp parse_strtol_checked(char *text,char **endptr,int base,int *error)

{
  uint uVar1;
  uint uVar2;
  byte *text_00;
  char **endptr_00;
  char *discarded_end;
  int *local_1c;
  int *piStack_18;
  
  text_00 = (byte *)text;
  endptr_00 = endptr;
  if (endptr == (char **)0x0) {
    endptr_00 = &discarded_end;
  }
  for (; (uVar1 = (uint)*text_00, uVar1 - 9 < 5 || (uVar1 == 0x20)); text_00 = text_00 + 1) {
  }
  if ((uVar1 == 0x2d) || (uVar1 == 0x2b)) {
    text_00 = text_00 + 1;
    if ((*text_00 - 9 < 5) || (*text_00 == 0x20)) goto LAB_08027e80;
  }
  else {
    uVar1 = 0x2b;
  }
  discarded_end = (char *)endptr;
  local_1c = error;
  piStack_18 = error;
  uVar2 = parse_strtoul_checked((char *)text_00,endptr_00,base,error);
  if (text_00 != (byte *)*endptr_00) {
    if (uVar1 == 0x2b) {
      if (uVar2 < 0x80000000) {
        return uVar2;
      }
    }
    else {
      if (uVar1 != 0x2d) {
        return uVar2;
      }
      if (uVar2 < 0x80000001) {
        return -uVar2;
      }
    }
    if (local_1c != (int *)0x0) {
      *local_1c = 1;
    }
    if (uVar1 != 0x2d) {
      return DAT_08027ec8;
    }
    return -0x80000000;
  }
LAB_08027e80:
  *endptr_00 = text;
  return 0;
}


/* @08027ecc parse_strtol OK */

int __stdcall_softfp parse_strtol(char *text,char **endptr,int base)

{
  int iVar1;
  
  iVar1 = parse_strtol_checked(text,endptr,base,(int *)0x0);
  return iVar1;
}


/* @08027ed6 time_zone_name_null OK */

char * __stdcall_softfp time_zone_name_null(void)

{
  return (char *)0x0;
}


/* @08027eda app_I2C2_trap WARN */

void __stdcall_softfp app_I2C2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08027edc app_usb_enable_clock_and_irq OK */

void __stdcall_softfp app_usb_enable_clock_and_irq(L434_PCD *pcd)

{
  if (pcd->usb != DAT_0802803c) {
    return;
  }
  *DAT_08028040 = *DAT_08028040 | 0x800000;
  app_hal_set_priority(0x1f,2);
  app_hal_enable_irq(0x1f);
  return;
}


/* @08027f06 app_usb_pcd_msp_deinit OK */

void __stdcall_softfp app_usb_pcd_msp_deinit(L434_PCD *pcd)

{
  if (pcd->usb != DAT_0802803c) {
    return;
  }
  *DAT_08028040 = DAT_080281e4 & *DAT_08028040;
  app_hal_disable_irq(0x1f);
  return;
}


/* @08027f24 app_usb_setup_callback OK */

void __stdcall_softfp app_usb_setup_callback(L434_PCD *pcd)

{
  app_usb_setup_stage((L434_USB_DevicePrefix *)pcd->device,pcd->setup_packet);
  return;
}


/* @08027f38 app_usb_out_callback OK */

void __stdcall_softfp app_usb_out_callback(L434_PCD *pcd,uint ep)

{
  app_usb_out_stage((L434_USB_DevicePrefix *)pcd->device,(byte)ep,pcd->out_ep[ep].buffer);
  return;
}


/* @08027f54 app_usb_in_callback OK */

void __stdcall_softfp app_usb_in_callback(L434_PCD *pcd,uint ep)

{
  app_usb_in_stage((L434_USB_DevicePrefix *)pcd->device,(byte)ep,pcd->in_ep[ep].buffer);
  return;
}


/* @08027f6e app_usb_sof_callback OK */

void __stdcall_softfp app_usb_sof_callback(L434_PCD *pcd)

{
  app_usb_start_of_frame((L434_USB_DevicePrefix *)pcd->device);
  return;
}


/* @08027f7c app_usb_reset_callback OK */

void __stdcall_softfp app_usb_reset_callback(L434_PCD *pcd)

{
  app_usb_set_speed((L434_USB_DevicePrefix *)pcd->device,1);
  app_usb_bus_reset((L434_USB_DevicePrefix *)pcd->device);
  return;
}


/* @08027f94 app_usb_suspend_callback OK */

void __stdcall_softfp app_usb_suspend_callback(L434_PCD *pcd)

{
  app_usb_suspend((L434_USB_DevicePrefix *)pcd->device);
  if (pcd->low_power != 0) {
    *DAT_080281e8 = *DAT_080281e8 | 6;
  }
  return;
}


/* @08027fb4 app_usb_resume_callback OK */

void __stdcall_softfp app_usb_resume_callback(L434_PCD *pcd)

{
  if (pcd->low_power != 0) {
    *DAT_080281e8 = *DAT_080281e8 & 0xfffffff9;
    app_usb_resume_hook_noop();
  }
  app_usb_resume((L434_USB_DevicePrefix *)pcd->device);
  return;
}


/* @08027fd8 app_usb_ll_init OK */

int __stdcall_softfp app_usb_ll_init(L434_USB_DevicePrefix *dev)

{
  L434_PCD *pcd;
  L434_PCD **ppLVar1;
  
  pcd = PTR_DAT_080281ec;
  PTR_DAT_080281ec->device = &dev->id;
  ppLVar1 = &dev->pcd;
  *ppLVar1 = pcd;
  pcd->usb = DAT_0802803c;
  pcd->endpoint_count = 8;
  *(undefined4 *)&pcd->field_0x8 = 2;
  *(undefined4 *)&pcd->field_0xc = 0;
  *(undefined4 *)&pcd->field_0x10 = 2;
  pcd->low_power = 0;
  pcd->enable_lpm = 0;
  pcd->enable_bcd = 0;
  app_usb_pcd_init(pcd);
  app_usb_pcd_config_pma(*ppLVar1,0,0,0x18);
  app_usb_pcd_config_pma(*ppLVar1,0x80,0,0x58);
  app_usb_pcd_config_pma(*ppLVar1,0x81,0,0x98);
  app_usb_pcd_config_pma(*ppLVar1,1,0,0xd8);
  return 0;
}


/* @08028044 app_usb_ll_deinit OK */

int __stdcall_softfp app_usb_ll_deinit(L434_USB_DevicePrefix *dev)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_deinit(dev->pcd);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @08028064 app_usb_ll_start OK */

int __stdcall_softfp app_usb_ll_start(L434_USB_DevicePrefix *dev)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_start(dev->pcd);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @08028084 app_usb_ll_stop OK */

int __stdcall_softfp app_usb_ll_stop(L434_USB_DevicePrefix *dev)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_stop(dev->pcd);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080280a4 app_usb_ll_open_ep OK */

int __stdcall_softfp
app_usb_ll_open_ep(L434_USB_DevicePrefix *dev,uint ep,uint type,uint max_packet)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_open_ep(dev->pcd,ep,max_packet,type);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080280ca app_usb_ll_close_ep OK */

int __stdcall_softfp app_usb_ll_close_ep(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_close_ep(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080280ea app_usb_ll_flush_ep OK */

int __stdcall_softfp app_usb_ll_flush_ep(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_flush_stub(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0802810a app_usb_ll_stall_ep OK */

int __stdcall_softfp app_usb_ll_stall_ep(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_set_stall(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0802812a app_usb_ll_clear_stall OK */

int __stdcall_softfp app_usb_ll_clear_stall(L434_USB_DevicePrefix *dev,uint ep)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_clear_stall(dev->pcd,ep);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @0802814a app_usb_ll_is_stalled OK */

int __stdcall_softfp app_usb_ll_is_stalled(L434_USB_DevicePrefix *dev,uint ep)

{
  if ((int)(ep << 0x18) < 0) {
    return (uint)dev->pcd->in_ep[ep & 0x7f].stalled;
  }
  return (uint)dev->pcd->out_ep[ep & 0x7f].stalled;
}


/* @08028170 app_usb_ll_set_address OK */

int __stdcall_softfp app_usb_ll_set_address(L434_USB_DevicePrefix *dev,uint address)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_set_address(dev->pcd,address);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @08028190 app_usb_ll_transmit OK */

int __stdcall_softfp app_usb_ll_transmit(L434_USB_DevicePrefix *dev,uint ep,byte *buffer,uint size)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_transmit(dev->pcd,ep,buffer,size);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080281b0 app_usb_ll_prepare_receive OK */

int __stdcall_softfp
app_usb_ll_prepare_receive(L434_USB_DevicePrefix *dev,uint ep,byte *buffer,uint size)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = app_usb_pcd_receive(dev->pcd,ep,buffer,size);
  if (iVar1 != 0) {
    if (iVar1 == 2) {
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  return iVar2;
}


/* @080281d0 app_usb_ll_rx_count OK */

uint __stdcall_softfp app_usb_ll_rx_count(L434_USB_DevicePrefix *dev,uint ep)

{
  uint uVar1;
  
  uVar1 = app_usb_pcd_rx_count(dev->pcd,ep);
  return uVar1;
}


/* @080281de app_usb_static_class_buffer OK */

void * __stdcall_softfp app_usb_static_class_buffer(void)

{
  return DAT_080281f0;
}


/* @080281f4 app_usb_static_free_noop OK */

void __stdcall_softfp app_usb_static_free_noop(void)

{
  return;
}


/* @080281f6 app_usb_resume_hook_noop OK */

void __stdcall_softfp app_usb_resume_hook_noop(void)

{
  return;
}


/* @080281f8 app_usb_device_request OK */

int __stdcall_softfp app_usb_device_request(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  switch(req->bRequest) {
  case 0:
    app_usb_get_status(dev);
    break;
  case 1:
    app_usb_clear_feature(dev,req);
    break;
  default:
    app_usb_stall_control_pipe(dev);
    break;
  case 3:
    app_usb_set_feature(dev,req);
    break;
  case 5:
    app_usb_set_address(dev,req);
    break;
  case 6:
    app_usb_get_descriptor(dev,req);
    break;
  case 8:
    app_usb_get_configuration(dev,req);
    break;
  case 9:
    app_usb_set_configuration(dev,req);
  }
  return 0;
}


/* @08028244 app_usb_interface_request OK */

int __stdcall_softfp app_usb_interface_request(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if ((dev->state == 3) && ((byte)req->wIndex < 2)) {
    (**(code **)(dev->class_ops + 8))(dev);
    if (req->wLength == 0) {
      app_usb_control_send_status(dev);
    }
  }
  else {
    app_usb_stall_control_pipe(dev);
  }
  return 0;
}


/* @0802827e app_usb_endpoint_request OK */

int __stdcall_softfp app_usb_endpoint_request(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  ushort uVar2;
  uint ep;
  int iVar3;
  uint *data;
  
  uVar2 = req->wIndex;
  ep = (uint)(byte)uVar2;
  if ((req->bmRequest & 0x60) == 0x20) {
    (**(code **)(dev->class_ops + 8))(dev,req);
    return 0;
  }
  bVar1 = req->bRequest;
  if (bVar1 == 0) {
    if (dev->state == 2) {
      if ((uVar2 & 0x7f) == 0) {
        return 0;
      }
      app_usb_ll_stall_ep(dev,ep);
      return 0;
    }
    if (dev->state == 3) {
      if ((int)(ep << 0x18) < 0) {
        data = (uint *)(&dev->field_0x14 + (ep & 0x7f) * 0x10);
      }
      else {
        data = (uint *)(&dev->field_0x104 + (ep & 0x7f) * 0x10);
      }
      iVar3 = app_usb_ll_is_stalled(dev,ep);
      *data = ~-(uint)(iVar3 == 0) >> 0x1f;
      app_usb_control_send(dev,(byte *)data,2);
      return 0;
    }
  }
  else if (bVar1 == 1) {
    if (dev->state == 2) {
      if (ep == 0) {
        return 0;
      }
      if (ep == 0x80) {
        return 0;
      }
      app_usb_ll_stall_ep(dev,ep);
      return 0;
    }
    if (dev->state == 3) {
      if (req->wValue != 0) {
        return 0;
      }
      if ((uVar2 & 0x7f) != 0) {
        app_usb_ll_clear_stall(dev,ep);
        (**(code **)(dev->class_ops + 8))(dev,req);
      }
      app_usb_control_send_status(dev);
      return 0;
    }
  }
  else {
    if (bVar1 != 3) {
      return 0;
    }
    if (dev->state == 2) {
      if (ep == 0) {
        return 0;
      }
      if (ep == 0x80) {
        return 0;
      }
      app_usb_ll_stall_ep(dev,ep);
      return 0;
    }
    if (dev->state == 3) {
      if (((req->wValue == 0) && (ep != 0)) && (ep != 0x80)) {
        app_usb_ll_stall_ep(dev,ep);
      }
      (**(code **)(dev->class_ops + 8))(dev,req);
      app_usb_control_send_status(dev);
      return 0;
    }
  }
  app_usb_stall_control_pipe(dev);
  return 0;
}


/* @080283a8 app_usb_get_descriptor OK */

void __stdcall_softfp app_usb_get_descriptor(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte *data;
  ushort uVar1;
  uint in_r2;
  uint local_18 [2];
  
  uVar1 = req->wValue >> 8;
  local_18[0] = in_r2;
  if (uVar1 == 1) {
    data = (byte *)(**(code **)dev->descriptors)(dev->speed,local_18);
  }
  else if (uVar1 == 2) {
    if (dev->speed == 0) {
      data = (byte *)(**(code **)(dev->class_ops + 0x28))();
      data[1] = 2;
    }
    else {
      data = (byte *)(**(code **)(dev->class_ops + 0x2c))(local_18);
      data[1] = 2;
    }
  }
  else if (uVar1 == 3) {
    switch((char)req->wValue) {
    case '\0':
      data = (byte *)(**(code **)(dev->descriptors + 4))(dev->speed,local_18);
      break;
    case '\x01':
      data = (byte *)(**(code **)(dev->descriptors + 8))(dev->speed,local_18);
      break;
    case '\x02':
      data = (byte *)(**(code **)(dev->descriptors + 0xc))(dev->speed,local_18);
      break;
    case '\x03':
      data = (byte *)(**(code **)(dev->descriptors + 0x10))(dev->speed,local_18);
      break;
    case '\x04':
      data = (byte *)(**(code **)(dev->descriptors + 0x14))(dev->speed,local_18);
      break;
    case '\x05':
      data = (byte *)(**(code **)(dev->descriptors + 0x18))(dev->speed,local_18);
      break;
    default:
      goto switchD_08028430_default;
    }
  }
  else if (uVar1 == 6) {
    if (dev->speed != 0) goto switchD_08028430_default;
    data = (byte *)(**(code **)(dev->class_ops + 0x34))(local_18);
  }
  else {
    if ((uVar1 != 7) || (dev->speed != 0)) {
switchD_08028430_default:
      app_usb_stall_control_pipe(dev);
      return;
    }
    data = (byte *)(**(code **)(dev->class_ops + 0x30))(local_18);
    data[1] = 7;
  }
  if (((ushort)local_18[0] != 0) && (req->wLength != 0)) {
    uVar1 = (ushort)local_18[0];
    if ((uint)req->wLength < (local_18[0] & 0xffff)) {
      uVar1 = req->wLength;
    }
    local_18[0] = CONCAT22(local_18[0]._2_2_,uVar1);
    app_usb_control_send(dev,data,uVar1);
  }
  return;
}


/* @080284d4 app_usb_set_address OK */

void __stdcall_softfp app_usb_set_address(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  uint address;
  byte *pbVar2;
  
  if ((req->wIndex == 0) && (req->wLength == 0)) {
    bVar1 = (byte)req->wValue;
    address = bVar1 & 0x7f;
    pbVar2 = &dev->state;
    if (*pbVar2 != 3) {
      dev->address = (byte)address;
      app_usb_ll_set_address(dev,address);
      app_usb_control_send_status(dev);
      if ((bVar1 & 0x7f) != 0) {
        *pbVar2 = 2;
        return;
      }
      *pbVar2 = 1;
      return;
    }
  }
  app_usb_stall_control_pipe(dev);
  return;
}


/* @0802851e app_usb_set_configuration OK */

void __stdcall_softfp app_usb_set_configuration(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  
  pbVar2 = DAT_080285b4;
  *DAT_080285b4 = (byte)req->wValue;
  bVar1 = *pbVar2;
  uVar5 = (uint)bVar1;
  if (1 < uVar5) {
LAB_080285a8:
    app_usb_stall_control_pipe(dev);
    return;
  }
  pbVar3 = &dev->state;
  if (*pbVar3 == 2) {
    if (uVar5 == 0) goto LAB_0802855a;
    dev->configuration = uVar5;
    *pbVar3 = 3;
    iVar4 = app_usb_set_class_config(dev,bVar1);
  }
  else {
    if (*pbVar3 != 3) goto LAB_080285a8;
    if (uVar5 == 0) {
      *pbVar3 = 2;
      dev->configuration = 0;
      app_usb_clear_class_config(dev,0);
      app_usb_control_send_status(dev);
      return;
    }
    if (uVar5 == dev->configuration) goto LAB_0802855a;
    app_usb_clear_class_config(dev,(byte)dev->configuration);
    bVar1 = *pbVar2;
    dev->configuration = (uint)bVar1;
    iVar4 = app_usb_set_class_config(dev,bVar1);
  }
  if (iVar4 == 2) {
    app_usb_stall_control_pipe(dev);
    return;
  }
LAB_0802855a:
  app_usb_control_send_status(dev);
  return;
}


/* @080285b8 app_usb_get_configuration OK */

void __stdcall_softfp app_usb_get_configuration(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if (req->wLength == 1) {
    if (dev->state == 2) {
      dev->default_configuration = 0;
      app_usb_control_send(dev,(byte *)&dev->default_configuration,1);
      return;
    }
    if (dev->state == 3) {
      app_usb_control_send(dev,(byte *)&dev->configuration,1);
      return;
    }
  }
  app_usb_stall_control_pipe(dev);
  return;
}


/* @080285f0 app_usb_get_status OK */

void __stdcall_softfp app_usb_get_status(L434_USB_DevicePrefix *dev)

{
  if (dev->state - 2 < 2) {
    dev->status = 0;
    if (dev->remote_wakeup != 0) {
      dev->status = 2;
    }
    app_usb_control_send(dev,(byte *)&dev->status,2);
    return;
  }
  app_usb_stall_control_pipe(dev);
  return;
}


/* @08028620 app_usb_set_feature OK */

void __stdcall_softfp app_usb_set_feature(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if (req->wValue != 1) {
    return;
  }
  dev->remote_wakeup = 1;
  (**(code **)(dev->class_ops + 8))(dev);
  app_usb_control_send_status(dev);
  return;
}


/* @08028646 app_usb_clear_feature OK */

void __stdcall_softfp app_usb_clear_feature(L434_USB_DevicePrefix *dev,L434_USB_Request *req)

{
  if (dev->state - 2 < 2) {
    if (req->wValue == 1) {
      dev->remote_wakeup = 0;
      (**(code **)(dev->class_ops + 8))(dev);
      app_usb_control_send_status(dev);
      return;
    }
  }
  else {
    app_usb_stall_control_pipe(dev);
  }
  return;
}


/* @0802867a app_usb_parse_setup OK */

void __stdcall_softfp app_usb_parse_setup(L434_USB_Request *req,byte *packet)

{
  req->bmRequest = *packet;
  req->bRequest = packet[1];
  req->wValue = (ushort)packet[2] + (ushort)packet[3] * 0x100;
  req->wIndex = (ushort)packet[4] + (ushort)packet[5] * 0x100;
  req->wLength = (ushort)packet[6] + (ushort)packet[7] * 0x100;
  return;
}


/* @080286a2 app_usb_stall_control_pipe OK */

void __stdcall_softfp app_usb_stall_control_pipe(L434_USB_DevicePrefix *dev)

{
  app_usb_ll_stall_ep(dev,0x80);
  app_usb_ll_stall_ep(dev,0);
  return;
}


/* @080286b6 app_usb_make_string_descriptor OK */

void __stdcall_softfp app_usb_make_string_descriptor(char *src,byte *dst,ushort *length)

{
  byte bVar1;
  
  if (src != (char *)0x0) {
    bVar1 = app_usb_string_length8(src);
    *length = (ushort)bVar1 * 2 + 2;
    *dst = (byte)*length;
    dst[1] = 3;
    bVar1 = 2;
    for (; *src != 0; src = src + 1) {
      dst[bVar1] = *src;
      dst[(byte)(bVar1 + 1)] = 0;
      bVar1 = bVar1 + 2;
    }
  }
  return;
}


/* @080286f2 app_usb_string_length8 OK */

byte __stdcall_softfp app_usb_string_length8(char *src)

{
  byte bVar1;
  
  bVar1 = 0;
  for (; *src != '\0'; src = src + 1) {
    bVar1 = bVar1 + 1;
  }
  return bVar1;
}


/* @08028706 app_usb_control_send OK */

int __stdcall_softfp app_usb_control_send(L434_USB_DevicePrefix *dev,byte *data,ushort size)

{
  undefined2 in_register_0000002a;
  uint size_00;
  
  size_00 = CONCAT22(in_register_0000002a,size);
  dev->ep0_state = 2;
  dev->ep0_in_length = size_00;
  dev->ep0_in_remaining = size_00;
  app_usb_ll_transmit(dev,0,data,size_00);
  return 0;
}


/* @08028724 app_usb_control_continue_in OK */

int __stdcall_softfp app_usb_control_continue_in(L434_USB_DevicePrefix *dev,byte *data,ushort size)

{
  undefined2 in_register_0000002a;
  
  app_usb_ll_transmit(dev,0,data,CONCAT22(in_register_0000002a,size));
  return 0;
}


/* @08028734 app_usb_control_continue_out OK */

int __stdcall_softfp app_usb_control_continue_out(L434_USB_DevicePrefix *dev,byte *data,ushort size)

{
  undefined2 in_register_0000002a;
  
  app_usb_ll_prepare_receive(dev,0,data,CONCAT22(in_register_0000002a,size));
  return 0;
}


/* @08028744 app_usb_control_send_status OK */

int __stdcall_softfp app_usb_control_send_status(L434_USB_DevicePrefix *dev)

{
  dev->ep0_state = 4;
  app_usb_ll_transmit(dev,0,(byte *)0x0,0);
  return 0;
}


/* @0802875c app_usb_control_receive_status OK */

int __stdcall_softfp app_usb_control_receive_status(L434_USB_DevicePrefix *dev)

{
  dev->ep0_state = 5;
  app_usb_ll_prepare_receive(dev,0,(byte *)0x0,0);
  return 0;
}


/* @08028774 app_bot_init OK */

void __stdcall_softfp app_bot_init(L434_AppMSC *dev)

{
  int iVar1;
  L434_AppBOT *pLVar2;
  
  pLVar2 = dev->bot;
  pLVar2->state = 0;
  pLVar2->status = 0;
  iVar1 = DAT_080289ac + -0xc;
  (pLVar2->data + iVar1)[1] = 0;
  pLVar2->data[iVar1] = 0;
  (**(code **)dev->storage_ops)();
  app_usb_ll_flush_ep((L434_USB_DevicePrefix *)dev,1);
  app_usb_ll_flush_ep((L434_USB_DevicePrefix *)dev,0x81);
  app_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,pLVar2->data + DAT_080289b0 + -0xc,0x1f)
  ;
  return;
}


/* @080287b4 app_bot_reset OK */

void __stdcall_softfp app_bot_reset(L434_AppMSC *dev)

{
  L434_AppBOT *pLVar1;
  
  pLVar1 = dev->bot;
  pLVar1->state = 0;
  pLVar1->status = 1;
  app_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,pLVar1->data + DAT_080289b0 + -0xc,0x1f)
  ;
  return;
}


/* @080287d2 app_bot_deinit OK */

void __stdcall_softfp app_bot_deinit(L434_AppMSC *dev)

{
  dev->bot->state = 0;
  return;
}


/* @080287de app_bot_data_in OK */

void __stdcall_softfp app_bot_data_in(L434_AppMSC *dev,byte ep)

{
  L434_AppBOT *pLVar1;
  int iVar2;
  
  pLVar1 = dev->bot;
  if (pLVar1->state == 2) {
    iVar2 = app_scsi_dispatch(dev,pLVar1->data[DAT_080289b4 + -0xe],
                              pLVar1->data + DAT_080289b4 + -0xc);
    if (iVar2 < 0) {
      app_bot_send_csw(dev,1);
      return;
    }
  }
  else {
    if (1 < pLVar1->state - 3) {
      return;
    }
    app_bot_send_csw(dev,0);
  }
  return;
}


/* @0802881c app_bot_data_out OK */

void __stdcall_softfp app_bot_data_out(L434_AppMSC *dev,byte ep)

{
  L434_AppBOT *pLVar1;
  int iVar2;
  
  pLVar1 = dev->bot;
  if (pLVar1->state == 0) {
    app_bot_decode_cbw(dev);
    return;
  }
  if (pLVar1->state != 1) {
    return;
  }
  iVar2 = app_scsi_dispatch(dev,pLVar1->data[DAT_080289b4 + -0xe],pLVar1->data + DAT_080289b4 + -0xc
                           );
  if (iVar2 < 0) {
    app_bot_send_csw(dev,1);
  }
  return;
}


/* @08028856 app_bot_decode_cbw OK */

void __stdcall_softfp app_bot_decode_cbw(L434_AppMSC *dev)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  L434_AppBOT *pLVar4;
  byte *pbVar5;
  
  pLVar4 = dev->bot;
  pbVar5 = pLVar4->data + DAT_080289b0 + -0xc;
  *(undefined4 *)(pbVar5 + 0x24) = *(undefined4 *)(pbVar5 + 4);
  *(undefined4 *)(pbVar5 + 0x28) = *(undefined4 *)(pbVar5 + 8);
  uVar2 = app_usb_ll_rx_count((L434_USB_DevicePrefix *)dev,1);
  if ((((uVar2 != 0x1f) || (*(int *)pbVar5 != DAT_080289b8)) || (1 < pbVar5[0xd])) ||
     ((pbVar5[0xe] == 0 || (0x10 < pbVar5[0xe])))) {
    app_scsi_queue_sense(dev,pbVar5[0xd],5,0x20);
    pLVar4->status = 2;
    app_bot_abort(dev);
    return;
  }
  iVar3 = app_scsi_dispatch(dev,pbVar5[0xd],pLVar4->data + DAT_080289b4 + -0xc);
  bVar1 = pLVar4->state;
  if (-1 < iVar3) {
    if (((bVar1 != 2) && (bVar1 != 1)) && (bVar1 != 3)) {
      if (pLVar4->data_length != 0) {
        app_bot_send_data(dev,pLVar4->data,(uint)pLVar4->data_length);
        return;
      }
      app_bot_send_csw(dev,0);
    }
    return;
  }
  if (bVar1 != 5) {
    app_bot_abort(dev);
    return;
  }
  app_bot_send_csw(dev,1);
  return;
}


/* @080288fa app_bot_send_data OK */

void __stdcall_softfp app_bot_send_data(L434_AppMSC *dev,byte *buffer,uint length)

{
  L434_AppBOT *pLVar1;
  byte *pbVar2;
  
  pLVar1 = dev->bot;
  pbVar2 = pLVar1->data + DAT_080289bc + -0xc;
  if (*(uint *)pbVar2 < length) {
    length = *(uint *)pbVar2;
  }
  *(uint *)(pbVar2 + 0x20) = *(int *)(pbVar2 + 0x20) - (length & 0xffff);
  pLVar1->data[DAT_080289c0 + -0xc] = 0;
  pLVar1->state = 4;
  app_usb_ll_transmit((L434_USB_DevicePrefix *)dev,0x81,buffer,length & 0xffff);
  return;
}


/* @08028932 app_bot_send_csw OK */

void __stdcall_softfp app_bot_send_csw(L434_AppMSC *dev,byte status)

{
  byte *buffer;
  L434_AppBOT *pLVar1;
  
  pLVar1 = dev->bot;
  buffer = pLVar1->data + DAT_080289c4 + -0xc;
  *(undefined4 *)buffer = DAT_080289c8;
  buffer[0xc] = status;
  pLVar1->state = 0;
  app_usb_ll_transmit((L434_USB_DevicePrefix *)dev,0x81,buffer,0xd);
  app_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,pLVar1->data + DAT_080289b0 + -0xc,0x1f)
  ;
  return;
}


/* @08028964 app_bot_abort OK */

void __stdcall_softfp app_bot_abort(L434_AppMSC *dev)

{
  L434_AppBOT *pLVar1;
  
  pLVar1 = dev->bot;
  if ((((pLVar1->data + DAT_080289bc + -0xc)[4] == 0) &&
      (*(int *)(pLVar1->data + DAT_080289bc + -0xc) != 0)) && (pLVar1->status == 0)) {
    app_usb_ll_stall_ep((L434_USB_DevicePrefix *)dev,1);
  }
  app_usb_ll_stall_ep((L434_USB_DevicePrefix *)dev,0x81);
  if (pLVar1->status == 2) {
    app_usb_ll_prepare_receive
              ((L434_USB_DevicePrefix *)dev,1,pLVar1->data + DAT_080289b0 + -0xc,0x1f);
  }
  return;
}


/* @080289cc app_bot_clear_feature_complete OK */

void __stdcall_softfp app_bot_clear_feature_complete(L434_AppMSC *dev,byte ep)

{
  byte bVar1;
  L434_AppBOT *pLVar2;
  
  pLVar2 = dev->bot;
  bVar1 = pLVar2->status;
  if (bVar1 == 2) {
    app_usb_ll_stall_ep((L434_USB_DevicePrefix *)dev,0x81);
    pLVar2->status = 0;
    return;
  }
  if (((int)((uint)ep << 0x18) < 0) && (bVar1 != 1)) {
    app_bot_send_csw(dev,1);
  }
  return;
}


/* @080289f6 app_SPI1_trap WARN */

void __stdcall_softfp app_SPI1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @080289f8 parse_strtoul_checked OK */

uint __stdcall_softfp parse_strtoul_checked(char *text,char **endptr,int base,int *error)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  byte target;
  uint uVar5;
  byte *pbVar6;
  byte *pbVar7;
  byte *pbVar8;
  uint unaff_r7;
  ulonglong uVar9;
  byte local_38;
  uint local_28;
  
  pbVar6 = (byte *)text;
  if (error != (int *)0x0) {
    *error = 0;
  }
  while( true ) {
    iVar2 = DAT_08028b38;
    local_38 = *pbVar6;
    uVar3 = (uint)local_38;
    if ((4 < uVar3 - 9) && (uVar3 != 0x20)) break;
    pbVar6 = pbVar6 + 1;
  }
  if ((uVar3 == 0x2d) || (uVar3 == 0x2b)) {
    pbVar6 = pbVar6 + 1;
  }
  else {
    local_38 = 0x2b;
  }
  if (((base < 0) || (base == 1)) || (0x24 < base)) goto joined_r0x08028a42;
  pbVar7 = pbVar6;
  if (base < 1) {
    if (*pbVar6 == 0x30) {
      if ((pbVar6[1] | 0x20) == 0x78) {
        base = 0x10;
        goto LAB_08028a78;
      }
      base = 8;
    }
    else {
      base = 10;
    }
  }
  else if (((base == 0x10) && (*pbVar6 == 0x30)) && ((pbVar6[1] | 0x20) == 0x78)) {
LAB_08028a78:
    pbVar6 = pbVar6 + 2;
    pbVar7 = pbVar6;
  }
  for (; *pbVar6 == 0x30; pbVar6 = pbVar6 + 1) {
  }
  cVar1 = (char)DAT_08028b38;
  local_28 = 0;
  uVar3 = 0;
  pbVar8 = pbVar6;
  while( true ) {
    uVar5 = uVar3;
    target = *pbVar8;
    if (target - 0x41 < 0x1a) {
      target = target + 0x20;
    }
    pbVar4 = memchr_bytes((byte *)(iVar2 + 0x8028b60),target,base);
    if (pbVar4 == (byte *)0x0) break;
    unaff_r7 = (int)pbVar4 - (uint)(byte)(cVar1 + 0x60) & 0xff;
    pbVar8 = pbVar8 + 1;
    uVar3 = base * uVar5 + unaff_r7;
    local_28 = uVar5;
  }
  if (pbVar7 != pbVar8) {
    if (((int)(pbVar8 + (-(uint)*(byte *)((int)&DAT_08028b38 + base + iVar2) - (int)pbVar6)) < 0) ||
       ((((int)(pbVar8 + (-(uint)*(byte *)((int)&DAT_08028b38 + base + iVar2) - (int)pbVar6)) < 1 &&
         (unaff_r7 <= uVar5)) &&
        (uVar9 = unsigned_divmod(uVar5 - unaff_r7,base), (uint)uVar9 == local_28)))) {
      if (local_38 == 0x2d) {
        uVar5 = -uVar5;
      }
    }
    else {
      if (error != (int *)0x0) {
        *error = 1;
      }
      uVar5 = 0xffffffff;
    }
    if (endptr == (char **)0x0) {
      return uVar5;
    }
    *endptr = (char *)pbVar8;
    return uVar5;
  }
joined_r0x08028a42:
  if (endptr != (char **)0x0) {
    *endptr = text;
  }
  return 0;
}


/* @08028b3c app_usb_pcd_init OK */

int __stdcall_softfp app_usb_pcd_init(L434_PCD *pcd)

{
  uint uVar1;
  
  uVar1 = 0;
  if (pcd == (L434_PCD *)0x0) {
    return 1;
  }
  if (pcd->state == 0) {
    pcd->lock = 0;
    app_usb_enable_clock_and_irq(pcd);
  }
  pcd->state = 3;
  for (; uVar1 < pcd->endpoint_count; uVar1 = uVar1 + 1) {
    pcd->in_ep[uVar1].is_in = 1;
    pcd->in_ep[uVar1].number = (byte)uVar1;
    pcd->in_ep[uVar1].type = 0;
    pcd->in_ep[uVar1].max_packet = 0;
    pcd->in_ep[uVar1].buffer = (byte *)0x0;
    pcd->in_ep[uVar1].remaining = 0;
  }
  for (uVar1 = 0; uVar1 < pcd->endpoint_count; uVar1 = uVar1 + 1) {
    pcd->out_ep[uVar1].is_in = 0;
    pcd->out_ep[uVar1].number = (byte)uVar1;
    pcd->out_ep[uVar1].type = 0;
    pcd->out_ep[uVar1].max_packet = 0;
    pcd->out_ep[uVar1].buffer = (byte *)0x0;
    pcd->out_ep[uVar1].remaining = 0;
  }
  pcd->usb->CNTR = 1;
  pcd->usb->CNTR = 0;
  pcd->usb->ISTR = 0;
  pcd->usb->BTABLE = 0;
  pcd->usb->CNTR = 0xbf00;
  pcd->pending_address = 0;
  pcd->state = 1;
  if (pcd->enable_lpm == 1) {
    app_usb_enable_lpm(pcd);
  }
  if (pcd->enable_bcd == 1) {
    app_usb_enable_battery_charging_detection(pcd);
  }
  return 0;
}


/* @08028c02 app_usb_pcd_deinit OK */

int __stdcall_softfp app_usb_pcd_deinit(L434_PCD *pcd)

{
  if (pcd == (L434_PCD *)0x0) {
    return 1;
  }
  pcd->state = 3;
  app_usb_pcd_stop(pcd);
  app_usb_pcd_msp_deinit(pcd);
  pcd->state = 0;
  return 0;
}


/* @08028c28 app_usb_pcd_start OK */

int __stdcall_softfp app_usb_pcd_start(L434_PCD *pcd)

{
  pcd->usb->BCDR = pcd->usb->BCDR | 0x8000;
  return 0;
}


/* @08028c3c app_usb_pcd_stop OK */

int __stdcall_softfp app_usb_pcd_stop(L434_PCD *pcd)

{
  int iVar1;
  uint *puVar2;
  
  puVar2 = &pcd->lock;
  if (*puVar2 == 1) {
    iVar1 = 2;
  }
  else {
    *puVar2 = 1;
    pcd->usb->CNTR = 1;
    pcd->usb->ISTR = 0;
    pcd->usb->CNTR = 3;
    *puVar2 = 0;
    iVar1 = 0;
  }
  return iVar1;
}


/* @08028c72 app_usb_pcd_irq OK */

void __stdcall_softfp app_usb_pcd_irq(L434_PCD *pcd)

{
  L434_USB_Regs *pLVar1;
  
  if ((int)((uint)pcd->usb->ISTR << 0x10) < 0) {
    app_usb_pcd_transfer_irq(pcd);
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x15) < 0) {
    pLVar1->ISTR = (ushort)DAT_08028e0c & pLVar1->ISTR;
    app_usb_reset_callback(pcd);
    app_usb_pcd_set_address(pcd,0);
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x11) < 0) {
    pLVar1->ISTR = (ushort)DAT_08028e10 & pLVar1->ISTR;
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x12) < 0) {
    pLVar1->ISTR = (ushort)DAT_08028e14 & pLVar1->ISTR;
  }
  pLVar1 = pcd->usb;
  if ((pLVar1->ISTR & 0x1000) != 0) {
    pLVar1->CNTR = (ushort)DAT_08028e18 & pLVar1->CNTR;
    pcd->usb->CNTR = 0xbf00;
    if (pcd->enable_lpm == 1) {
      pLVar1 = pcd->usb;
      pcd->lpm_active = 1;
      pcd->lpm_state = 0;
      pLVar1->LPMCSR = pLVar1->LPMCSR | 1;
      pLVar1->LPMCSR = pLVar1->LPMCSR | 2;
    }
    app_usb_resume_callback(pcd);
    pcd->usb->ISTR = (ushort)DAT_08028e1c & pcd->usb->ISTR;
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x14) < 0) {
    pLVar1->ISTR = (ushort)DAT_08028e20 & pLVar1->ISTR;
    pcd->usb->CNTR = pcd->usb->CNTR | 8;
    pcd->usb->CNTR = pcd->usb->CNTR | 4;
    if ((pcd->usb->ISTR & 0x1000) == 0) {
      app_usb_suspend_callback(pcd);
    }
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x18) < 0) {
    pLVar1->ISTR = (ushort)DAT_08028e24 & pLVar1->ISTR;
    if (pcd->lpm_state == 0) {
      pcd->usb->CNTR = pcd->usb->CNTR | 4;
      pcd->usb->CNTR = pcd->usb->CNTR | 8;
      pcd->lpm_state = 1;
      pcd->besl = (int)(uint)pcd->usb->LPMCSR >> 2 & 0x3c;
      app_usb_lpm_hook_noop();
    }
    else {
      app_usb_suspend_callback(pcd);
    }
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x16) < 0) {
    pLVar1->ISTR = (ushort)DAT_08028e28 & pLVar1->ISTR;
    app_usb_sof_callback(pcd);
  }
  pLVar1 = pcd->usb;
  if ((int)((uint)pLVar1->ISTR << 0x17) < 0) {
    pLVar1->ISTR = (ushort)DAT_08028e2c & pLVar1->ISTR;
  }
  return;
}


/* @08028e30 app_usb_pcd_set_address OK */

int __stdcall_softfp app_usb_pcd_set_address(L434_PCD *pcd,uint address)

{
  uint *puVar1;
  
  puVar1 = &pcd->lock;
  if (*puVar1 == 1) {
    return 2;
  }
  *puVar1 = 1;
  if (address == 0) {
    pcd->usb->DADDR = 0x80;
  }
  else {
    pcd->pending_address = (byte)address;
  }
  *puVar1 = 0;
  return 0;
}


/* @08028e5c app_usb_pcd_open_ep OK */

int __stdcall_softfp app_usb_pcd_open_ep(L434_PCD *pcd,uint ep,uint max_packet,uint type)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  ushort *puVar6;
  L434_USB_Endpoint *pLVar7;
  L434_USB_Regs *pLVar8;
  uint uVar9;
  uint uVar10;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar7 = pcd->in_ep;
  }
  else {
    pLVar7 = pcd->out_ep;
  }
  pLVar7 = pLVar7 + (ep & 0x7f);
  pLVar7->number = (byte)ep & 0x7f;
  pLVar7->is_in = (byte)(ep >> 7);
  pLVar7->max_packet = max_packet;
  pLVar7->type = (byte)type;
  if (pcd->lock == 1) {
    iVar5 = 2;
  }
  else {
    pcd->lock = 1;
    bVar1 = pLVar7->type;
    uVar2 = (ushort)DAT_08029118;
    if (bVar1 == 0) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6 | 0x200;
    }
    else if (bVar1 == 2) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6;
    }
    else if (bVar1 < 2) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6 | 0x400;
    }
    else if (bVar1 == 3) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = uVar2 & *puVar6 | 0x600;
    }
    uVar9 = DAT_0802911c;
    puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
    uVar4 = (ushort)DAT_08029120;
    uVar3 = (ushort)DAT_0802911c;
    *puVar6 = *puVar6 & uVar4 | (ushort)pLVar7->number | uVar3;
    pLVar8 = pcd->usb;
    uVar2 = (ushort)DAT_08029124;
    if (pLVar7->double_buffer == 0) {
      iVar5 = (uint)pLVar7->number * 8;
      uVar2 = uVar2 & pLVar7->pma;
      if (pLVar7->is_in == 0) {
        *(ushort *)((int)&pLVar8->EP0R + (uVar9 >> 5) + (uint)pLVar8->BTABLE + iVar5) = uVar2;
        puVar6 = (ushort *)
                 ((int)&pcd->usb->EP0R +
                 DAT_0802929c + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8);
        uVar9 = pLVar7->max_packet;
        if (uVar9 < 0x3f) {
          uVar10 = uVar9 >> 1;
          if ((int)(uVar9 << 0x1f) < 0) {
            uVar10 = uVar10 + 1;
          }
          *puVar6 = (ushort)(uVar10 << 10);
        }
        else {
          uVar10 = uVar9 >> 5;
          if ((uVar9 & 0x1f) == 0) {
            uVar10 = uVar10 - 1;
          }
          *puVar6 = (ushort)(uVar10 << 10) | 0x8000;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        if ((int)((uint)*puVar6 << 0x11) < 0) {
          *puVar6 = (ushort)DAT_080292a0 | uVar4 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_080292a4 & *puVar6 ^ 0x3000;
      }
      else {
        *(ushort *)((int)&pLVar8[0xb].EP3R + (uint)pLVar8->BTABLE + iVar5) = uVar2;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = (ushort)DAT_08029128 | uVar4 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_0802912c & *puVar6 ^ 0x20;
      }
    }
    else {
      (&pLVar8->EP0R)[(uint)pLVar7->number * 2] =
           (ushort)DAT_080292a8 | (&pLVar8->EP0R)[(uint)pLVar7->number * 2] & uVar4;
      *(ushort *)((int)&pcd->usb[0xb].EP3R + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           pLVar7->pma0 & uVar2;
      *(ushort *)
       ((int)&pcd->usb->EP0R + (uVar9 >> 5) + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           uVar2 & pLVar7->pma1;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      if (pLVar7->is_in == 0) {
        if ((*puVar6 & 0x4000) != 0) {
          *puVar6 = (ushort)DAT_080292a0 | *puVar6 & uVar4;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        uVar2 = (ushort)DAT_08029128;
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = *puVar6 & uVar4 | uVar2;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar2 | uVar4 & *puVar6;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = (ushort)DAT_080292a4 & *puVar6 ^ 0x3000 | uVar3;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_0802912c & *puVar6;
      }
      else {
        if ((*puVar6 & 0x4000) != 0) {
          *puVar6 = (ushort)DAT_080292a0 | *puVar6 & uVar4;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = (ushort)DAT_08029128 | *puVar6 & uVar4;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = (ushort)DAT_080292a0 | uVar4 & *puVar6;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = (ushort)DAT_0802912c & *puVar6 | uVar3;
        puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
        *puVar6 = uVar3 | (ushort)DAT_080292a4 & *puVar6;
      }
    }
    pcd->lock = 0;
    iVar5 = 0;
  }
  return iVar5;
}


/* @08029130 app_usb_pcd_close_ep OK */

int __stdcall_softfp app_usb_pcd_close_ep(L434_PCD *pcd,uint ep)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  uint *puVar4;
  L434_USB_Endpoint *pLVar5;
  ushort *puVar6;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar5 = pcd->in_ep;
  }
  else {
    pLVar5 = pcd->out_ep;
  }
  pLVar5 = pLVar5 + (ep & 0x7f);
  pLVar5->number = (byte)ep & 0x7f;
  pLVar5->is_in = (byte)(ep >> 7);
  puVar4 = &pcd->lock;
  if (*puVar4 == 1) {
    iVar3 = 2;
  }
  else {
    *puVar4 = 1;
    puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
    uVar1 = (ushort)DAT_080292a0;
    uVar2 = (ushort)DAT_080293ec;
    if (pLVar5->double_buffer == 0) {
      if (pLVar5->is_in == 0) {
        if ((int)((uint)*puVar6 << 0x11) < 0) {
          *puVar6 = uVar1 | uVar2 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
        *puVar6 = (ushort)DAT_080293f8 | (ushort)DAT_080292a4 & *puVar6;
      }
      else {
        if ((int)((uint)*puVar6 << 0x19) < 0) {
          *puVar6 = (ushort)DAT_080293f0 | uVar2 & *puVar6;
        }
        puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
        *puVar6 = (ushort)DAT_080293f8 | (ushort)DAT_080293f4 & *puVar6;
      }
    }
    else if (pLVar5->is_in == 0) {
      if ((*puVar6 & 0x4000) != 0) {
        *puVar6 = uVar1 | *puVar6 & uVar2;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      uVar1 = (ushort)DAT_080293f0;
      if ((int)((uint)*puVar6 << 0x19) < 0) {
        *puVar6 = *puVar6 & uVar2 | uVar1;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = uVar1 | uVar2 & *puVar6;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      uVar2 = (ushort)DAT_080293f8;
      *puVar6 = (ushort)DAT_080292a4 & *puVar6 | uVar2;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = uVar2 | (ushort)DAT_080293f4 & *puVar6;
    }
    else {
      if ((*puVar6 & 0x4000) != 0) {
        *puVar6 = uVar1 | *puVar6 & uVar2;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      if ((int)((uint)*puVar6 << 0x19) < 0) {
        *puVar6 = (ushort)DAT_080293f0 | *puVar6 & uVar2;
      }
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = (ushort)DAT_080292a0 | uVar2 & *puVar6;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      uVar2 = (ushort)DAT_080293f8;
      *puVar6 = (ushort)DAT_080293f4 & *puVar6 | uVar2;
      puVar6 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
      *puVar6 = uVar2 | (ushort)DAT_080292a4 & *puVar6;
    }
    iVar3 = 0;
    *puVar4 = 0;
  }
  return iVar3;
}


/* @080292ac app_usb_pcd_receive OK */

int __stdcall_softfp app_usb_pcd_receive(L434_PCD *pcd,uint ep,byte *buffer,uint size)

{
  byte bVar1;
  uint uVar2;
  ushort *puVar3;
  uint uVar4;
  uint uVar5;
  L434_USB_Endpoint *pLVar6;
  uint uVar7;
  
  uVar5 = ep & 0x7f;
  pLVar6 = pcd->out_ep + uVar5;
  pcd->out_ep[uVar5].buffer = buffer;
  pcd->out_ep[uVar5].remaining = size;
  pcd->out_ep[uVar5].transferred = 0;
  pcd->out_ep[uVar5].is_in = 0;
  uVar7 = ep & 0x7f;
  pLVar6->number = (byte)uVar7;
  uVar4 = pcd->out_ep[uVar5].remaining;
  uVar2 = pcd->out_ep[uVar5].max_packet;
  if (uVar2 < uVar4) {
    pcd->out_ep[uVar5].remaining = uVar4 - uVar2;
    uVar4 = uVar2;
  }
  else {
    pcd->out_ep[uVar5].remaining = 0;
  }
  if (pcd->out_ep[uVar5].double_buffer == 0) {
    puVar3 = (ushort *)((int)&pcd->usb->EP0R + DAT_08029590 + (uint)pcd->usb->BTABLE + uVar7 * 8);
    if (uVar4 < 0x3f) {
      uVar2 = uVar4 >> 1;
      if ((int)(uVar4 << 0x1f) < 0) {
        uVar2 = uVar2 + 1;
      }
      *puVar3 = (ushort)(uVar2 << 10);
    }
    else {
      uVar2 = uVar4 >> 5;
      if ((uVar4 & 0x1f) == 0) {
        uVar2 = uVar2 - 1;
      }
      *puVar3 = (ushort)(uVar2 << 10) | 0x8000;
    }
  }
  else {
    bVar1 = pcd->out_ep[uVar5].is_in;
    if (bVar1 == 0) {
      puVar3 = (ushort *)((int)&pcd->usb->EP0R + DAT_08029594 + (uint)pcd->usb->BTABLE + uVar7 * 8);
      if (uVar4 < 0x3f) {
        uVar2 = uVar4 >> 1;
        if ((int)(uVar4 << 0x1f) < 0) {
          uVar2 = uVar2 + 1;
        }
        *puVar3 = (ushort)(uVar2 << 10);
      }
      else {
        uVar2 = uVar4 >> 5;
        if ((uVar4 & 0x1f) == 0) {
          uVar2 = uVar2 - 1;
        }
        *puVar3 = (ushort)(uVar2 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(short *)((int)&pcd->usb->EP0R + DAT_08029594 + (uint)pcd->usb->BTABLE + uVar7 * 8) =
           (short)uVar4;
    }
    bVar1 = pcd->out_ep[uVar5].is_in;
    if (bVar1 == 0) {
      puVar3 = (ushort *)
               ((int)&pcd->usb->EP0R +
               DAT_08029590 + (uint)pcd->usb->BTABLE + (uint)pLVar6->number * 8);
      if (uVar4 < 0x3f) {
        uVar2 = uVar4 >> 1;
        if ((int)(uVar4 << 0x1f) < 0) {
          uVar2 = uVar2 + 1;
        }
        *puVar3 = (ushort)(uVar2 << 10);
      }
      else {
        uVar2 = uVar4 >> 5;
        if ((uVar4 & 0x1f) == 0) {
          uVar2 = uVar2 - 1;
        }
        *puVar3 = (ushort)(uVar2 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(short *)((int)&pcd->usb->EP0R +
                DAT_08029590 + (uint)pcd->usb->BTABLE + (uint)pLVar6->number * 8) = (short)uVar4;
    }
  }
  puVar3 = &pcd->usb->EP0R + (uint)pLVar6->number * 2;
  *puVar3 = (ushort)DAT_080293f8 | (ushort)DAT_0802962c & *puVar3 ^ 0x3000;
  return 0;
}


/* @080293fc app_usb_pcd_rx_count OK */

uint __stdcall_softfp app_usb_pcd_rx_count(L434_PCD *pcd,uint ep)

{
  return pcd->out_ep[ep & 0x7f].transferred & 0xffff;
}


/* @08029412 app_usb_pcd_transmit OK */

int __stdcall_softfp app_usb_pcd_transmit(L434_PCD *pcd,uint ep,byte *buffer,uint size)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  uint uVar4;
  uint uVar5;
  ushort *puVar6;
  L434_USB_Endpoint *pLVar7;
  uint uVar8;
  
  uVar4 = ep & 0x7f;
  pLVar7 = pcd->in_ep + uVar4;
  pcd->in_ep[uVar4].buffer = buffer;
  pcd->in_ep[uVar4].remaining = size;
  pcd->in_ep[uVar4].transferred = 0;
  pcd->in_ep[uVar4].is_in = 1;
  pLVar7->number = (byte)ep & 0x7f;
  uVar5 = pcd->in_ep[uVar4].remaining;
  uVar8 = pcd->in_ep[uVar4].max_packet;
  if (uVar8 < uVar5) {
    pcd->in_ep[uVar4].remaining = uVar5 - uVar8;
    uVar5 = uVar8;
  }
  else {
    pcd->in_ep[uVar4].remaining = 0;
  }
  uVar3 = (undefined2)uVar5;
  if (pcd->in_ep[uVar4].double_buffer == 0) {
    app_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar4].buffer,(uint)pcd->in_ep[uVar4].pma,
                      uVar5 & 0xffff);
    *(undefined2 *)
     ((int)&pcd->usb->EP0R + DAT_08029594 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
         uVar3;
  }
  else {
    bVar1 = pcd->in_ep[uVar4].is_in;
    if (bVar1 == 0) {
      puVar6 = (ushort *)
               ((int)&pcd->usb->EP0R +
               DAT_08029594 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8);
      if (uVar5 < 0x3f) {
        uVar8 = uVar5 >> 1;
        if ((uVar5 & 1) != 0) {
          uVar8 = uVar8 + 1;
        }
        *puVar6 = (ushort)(uVar8 << 10);
      }
      else {
        uVar8 = uVar5 >> 5;
        if ((uVar5 & 0x1f) == 0) {
          uVar8 = uVar8 - 1;
        }
        *puVar6 = (ushort)(uVar8 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(undefined2 *)
       ((int)&pcd->usb->EP0R + DAT_08029594 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           uVar3;
    }
    bVar1 = pcd->in_ep[uVar4].is_in;
    if (bVar1 == 0) {
      puVar6 = (ushort *)
               ((int)&pcd->usb->EP0R +
               DAT_08029590 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8);
      if (uVar5 < 0x3f) {
        uVar8 = uVar5 >> 1;
        if ((uVar5 & 1) != 0) {
          uVar8 = uVar8 + 1;
        }
        *puVar6 = (ushort)(uVar8 << 10);
      }
      else {
        uVar8 = uVar5 >> 5;
        if ((uVar5 & 0x1f) == 0) {
          uVar8 = uVar8 - 1;
        }
        *puVar6 = (ushort)(uVar8 << 10) | 0x8000;
      }
    }
    else if (bVar1 == 1) {
      *(undefined2 *)
       ((int)&pcd->usb->EP0R + DAT_08029590 + (uint)pcd->usb->BTABLE + (uint)pLVar7->number * 8) =
           uVar3;
    }
    if ((int)((uint)(&pcd->usb->EP0R)[(uint)pLVar7->number * 2] << 0x19) < 0) {
      uVar2 = pcd->in_ep[uVar4].pma1;
    }
    else {
      uVar2 = pcd->in_ep[uVar4].pma0;
    }
    app_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar4].buffer,(uint)uVar2,uVar5 & 0xffff);
    bVar1 = pcd->in_ep[uVar4].is_in;
    if (bVar1 == 0) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = (ushort)DAT_080296f4 | (ushort)DAT_080296f0 & *puVar6;
    }
    else if (bVar1 == 1) {
      puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
      *puVar6 = (ushort)DAT_080296f8 | (ushort)DAT_080296f0 & *puVar6;
    }
  }
  puVar6 = &pcd->usb->EP0R + (uint)pLVar7->number * 2;
  *puVar6 = (ushort)DAT_08029700 | (ushort)DAT_080296fc & *puVar6 ^ 0x30;
  return 0;
}


/* @08029598 app_usb_pcd_set_stall OK */

int __stdcall_softfp app_usb_pcd_set_stall(L434_PCD *pcd,uint ep)

{
  ushort uVar1;
  int iVar2;
  ushort *puVar3;
  uint *puVar4;
  L434_USB_Endpoint *pLVar5;
  
  puVar4 = &pcd->lock;
  if (*puVar4 == 1) {
    iVar2 = 2;
  }
  else {
    *puVar4 = 1;
    if ((int)(ep << 0x18) < 0) {
      pLVar5 = pcd->in_ep + (ep & 0x7f);
    }
    else {
      pLVar5 = pcd->out_ep + ep;
    }
    pLVar5->stalled = 1;
    pLVar5->number = (byte)ep & 0x7f;
    pLVar5->is_in = (byte)(ep >> 7);
    puVar3 = &pcd->usb->EP0R + (uint)pLVar5->number * 2;
    uVar1 = (ushort)DAT_08029700;
    if (pLVar5->number == 0) {
      *puVar3 = uVar1 | (ushort)(DAT_08029700 >> 3) ^ (ushort)DAT_08029704 & *puVar3;
    }
    else if (pLVar5->is_in == 0) {
      *puVar3 = uVar1 | (ushort)DAT_08029708 & *puVar3 ^ 0x1000;
    }
    else {
      *puVar3 = uVar1 | (ushort)DAT_080296fc & *puVar3 ^ 0x10;
    }
    iVar2 = 0;
    *puVar4 = 0;
  }
  return iVar2;
}


/* @08029630 app_usb_pcd_clear_stall OK */

int __stdcall_softfp app_usb_pcd_clear_stall(L434_PCD *pcd,uint ep)

{
  int iVar1;
  uint *puVar2;
  ushort *puVar3;
  L434_USB_Endpoint *pLVar4;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar4 = pcd->in_ep + (ep & 0x7f);
  }
  else {
    pLVar4 = pcd->out_ep + ep;
  }
  pLVar4->stalled = 0;
  pLVar4->number = (byte)ep & 0x7f;
  pLVar4->is_in = (byte)(ep >> 7);
  puVar2 = &pcd->lock;
  if (*puVar2 == 1) {
    iVar1 = 2;
  }
  else {
    *puVar2 = 1;
    puVar3 = &pcd->usb->EP0R + (uint)pLVar4->number * 2;
    if (pLVar4->is_in == 0) {
      if ((int)((uint)*puVar3 << 0x11) < 0) {
        *puVar3 = (ushort)DAT_080296f8 | (ushort)DAT_080296f0 & *puVar3;
      }
      puVar3 = &pcd->usb->EP0R + (uint)pLVar4->number * 2;
      *puVar3 = (ushort)DAT_08029700 | (ushort)DAT_08029708 & *puVar3 ^ 0x3000;
    }
    else {
      if ((int)((uint)*puVar3 << 0x19) < 0) {
        *puVar3 = (ushort)DAT_080296f4 | (ushort)DAT_080296f0 & *puVar3;
      }
      puVar3 = &pcd->usb->EP0R + (uint)pLVar4->number * 2;
      *puVar3 = (ushort)DAT_08029700 | (ushort)DAT_080296fc & *puVar3 ^ 0x30;
    }
    *puVar2 = 0;
    iVar1 = 0;
  }
  return iVar1;
}


/* @080296ea app_usb_pcd_flush_stub OK */

int __stdcall_softfp app_usb_pcd_flush_stub(L434_PCD *pcd,uint ep)

{
  return 0;
}


/* @0802970c app_usb_write_pma OK */

void __stdcall_softfp app_usb_write_pma(byte *usb,byte *src,uint offset,uint size)

{
  byte *pbVar1;
  uint uVar2;
  
  pbVar1 = usb + offset + 0x400;
  for (uVar2 = size + 1 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined2 *)pbVar1 = *(undefined2 *)src;
    pbVar1 = pbVar1 + 2;
    src = src + 2;
  }
  return;
}


/* @08029732 app_usb_read_pma OK */

void __stdcall_softfp app_usb_read_pma(byte *usb,byte *dst,uint offset,uint size)

{
  byte *pbVar1;
  uint uVar2;
  
  pbVar1 = usb + offset + 0x400;
  for (uVar2 = size + 1 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined2 *)dst = *(undefined2 *)pbVar1;
    pbVar1 = pbVar1 + 2;
    dst = dst + 2;
  }
  return;
}


/* @0802974e app_usb_pcd_transfer_irq OK */

void __stdcall_softfp app_usb_pcd_transfer_irq(L434_PCD *pcd)

{
  ushort uVar1;
  ushort uVar2;
  L434_USB_Regs *pLVar3;
  ushort *puVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  uint size;
  L434_USB_Endpoint *pLVar8;
  uint uVar9;
  
  while( true ) {
    pLVar3 = pcd->usb;
    uVar2 = pLVar3->ISTR;
    if ((uVar2 & 0x8000) == 0) break;
    uVar9 = uVar2 & 0xf;
    if ((uVar2 & 0xf) == 0) {
      uVar1 = pLVar3->EP0R;
      if ((int)((uint)uVar2 << 0x1b) < 0) {
        if ((int)((uint)uVar1 << 0x14) < 0) {
          uVar9 = *(ushort *)
                   ((int)&pLVar3->EP0R +
                   DAT_08029a80 + (uint)pLVar3->BTABLE + (uint)pcd->out_ep[0].number * 8) & 0x3ff;
          pcd->out_ep[0].transferred = uVar9;
          app_usb_read_pma((byte *)pcd->usb,pcd->setup_packet,(uint)pcd->out_ep[0].pma,uVar9);
          pcd->usb->EP0R = (ushort)DAT_08029a84 & pcd->usb->EP0R;
          app_usb_setup_callback(pcd);
        }
        else if ((uVar1 & 0x8000) != 0) {
          pLVar3->EP0R = (ushort)DAT_08029a84 & pLVar3->EP0R;
          iVar6 = DAT_08029a80;
          uVar2 = *(ushort *)
                   ((int)&pcd->usb->EP0R +
                   DAT_08029a80 + (uint)pcd->usb->BTABLE + (uint)pcd->out_ep[0].number * 8);
          uVar9 = uVar2 & 0x3ff;
          pcd->out_ep[0].transferred = uVar9;
          if ((uVar2 & 0x3ff) != 0) {
            app_usb_read_pma((byte *)pcd->usb,pcd->out_ep[0].buffer,(uint)pcd->out_ep[0].pma,uVar9);
            pcd->out_ep[0].buffer = pcd->out_ep[0].buffer + pcd->out_ep[0].transferred;
          }
          app_usb_out_callback(pcd,0);
          puVar4 = (ushort *)((int)&pcd->usb->EP0R + iVar6 + (uint)pcd->usb->BTABLE);
          uVar9 = pcd->out_ep[0].max_packet;
          if (uVar9 < 0x3f) {
            uVar5 = uVar9 >> 1;
            if ((int)(uVar9 << 0x1f) < 0) {
              uVar5 = uVar5 + 1;
            }
            *puVar4 = (ushort)(uVar5 << 10);
          }
          else {
            uVar5 = uVar9 >> 5;
            if ((uVar9 & 0x1f) == 0) {
              uVar5 = uVar5 - 1;
            }
            *puVar4 = (ushort)(uVar5 << 10) | 0x8000;
          }
          pcd->usb->EP0R = (ushort)DAT_08029a8c | (ushort)DAT_08029a88 & pcd->usb->EP0R ^ 0x3000;
        }
      }
      else {
        pLVar3->EP0R = (ushort)DAT_08029a78 & uVar1;
        uVar9 = *(ushort *)
                 ((int)&pcd->usb->EP0R +
                 DAT_08029a7c + (uint)pcd->usb->BTABLE + (uint)pcd->in_ep[0].number * 8) & 0x3ff;
        pcd->in_ep[0].transferred = uVar9;
        pcd->in_ep[0].buffer = pcd->in_ep[0].buffer + uVar9;
        app_usb_in_callback(pcd,0);
        if ((pcd->pending_address != 0) && (pcd->in_ep[0].remaining == 0)) {
          pcd->usb->DADDR = pcd->pending_address | 0x80;
          pcd->pending_address = 0;
        }
      }
    }
    else {
      puVar4 = &pLVar3->EP0R + uVar9 * 2;
      uVar2 = *puVar4;
      if ((uVar2 & 0x8000) != 0) {
        *puVar4 = (ushort)DAT_08029a84 & *puVar4;
        pLVar8 = pcd->out_ep + uVar9;
        iVar6 = (uint)pLVar8->number * 8;
        pLVar3 = pcd->usb;
        if (pcd->out_ep[uVar9].double_buffer == 0) {
          uVar1 = *(ushort *)((int)&pLVar3->EP0R + DAT_08029a80 + (uint)pLVar3->BTABLE + iVar6);
          uVar5 = uVar1 & 0x3ff;
          if ((uVar1 & 0x3ff) != 0) {
            app_usb_read_pma((byte *)pLVar3,pcd->out_ep[uVar9].buffer,(uint)pcd->out_ep[uVar9].pma,
                             uVar5);
          }
        }
        else {
          if ((int)((uint)(&pLVar3->EP0R)[(uint)pLVar8->number * 2] << 0x11) < 0) {
            uVar1 = *(ushort *)((int)&pLVar3->EP0R + DAT_08029a7c + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar1 & 0x3ff;
            if ((uVar1 & 0x3ff) != 0) {
              app_usb_read_pma((byte *)pLVar3,pcd->out_ep[uVar9].buffer,
                               (uint)pcd->out_ep[uVar9].pma0,uVar5);
            }
          }
          else {
            uVar1 = *(ushort *)((int)&pLVar3->EP0R + DAT_08029a80 + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar1 & 0x3ff;
            if ((uVar1 & 0x3ff) != 0) {
              app_usb_read_pma((byte *)pLVar3,pcd->out_ep[uVar9].buffer,
                               (uint)pcd->out_ep[uVar9].pma1,uVar5);
            }
          }
          puVar4 = &pcd->usb->EP0R + (uint)pLVar8->number * 2;
          *puVar4 = (ushort)DAT_08029a94 | (ushort)DAT_08029a90 & *puVar4;
        }
        pcd->out_ep[uVar9].transferred = pcd->out_ep[uVar9].transferred + uVar5;
        pbVar7 = pcd->out_ep[uVar9].buffer + uVar5;
        pcd->out_ep[uVar9].buffer = pbVar7;
        size = pcd->out_ep[uVar9].remaining;
        if ((size == 0) || (uVar5 < pcd->out_ep[uVar9].max_packet)) {
          app_usb_out_callback(pcd,(uint)pLVar8->number);
        }
        else {
          app_usb_pcd_receive(pcd,(uint)pLVar8->number,pbVar7,size);
        }
      }
      if ((int)((uint)uVar2 << 0x18) < 0) {
        pLVar8 = pcd->in_ep + uVar9;
        puVar4 = &pcd->usb->EP0R + uVar9 * 2;
        *puVar4 = (ushort)DAT_08029a78 & *puVar4;
        iVar6 = (uint)pLVar8->number * 8;
        pLVar3 = pcd->usb;
        if (pcd->in_ep[uVar9].double_buffer == 0) {
          uVar2 = *(ushort *)((int)&pLVar3->EP0R + DAT_08029a7c + (uint)pLVar3->BTABLE + iVar6);
          uVar5 = uVar2 & 0x3ff;
          pcd->in_ep[uVar9].transferred = uVar5;
          if ((uVar2 & 0x3ff) != 0) {
            app_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar9].buffer,(uint)pcd->in_ep[uVar9].pma,
                              uVar5);
          }
        }
        else {
          if ((int)((uint)(&pLVar3->EP0R)[(uint)pLVar8->number * 2] << 0x19) < 0) {
            uVar2 = *(ushort *)((int)&pLVar3->EP0R + DAT_08029a7c + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar2 & 0x3ff;
            pcd->in_ep[uVar9].transferred = uVar5;
            if ((uVar2 & 0x3ff) != 0) {
              app_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar9].buffer,
                                (uint)pcd->in_ep[uVar9].pma0,uVar5);
            }
          }
          else {
            uVar2 = *(ushort *)((int)&pLVar3->EP0R + DAT_08029a80 + (uint)pLVar3->BTABLE + iVar6);
            uVar5 = uVar2 & 0x3ff;
            pcd->in_ep[uVar9].transferred = uVar5;
            if ((uVar2 & 0x3ff) != 0) {
              app_usb_write_pma((byte *)pcd->usb,pcd->in_ep[uVar9].buffer,
                                (uint)pcd->in_ep[uVar9].pma1,uVar5);
            }
          }
          puVar4 = &pcd->usb->EP0R + (uint)pLVar8->number * 2;
          *puVar4 = (ushort)DAT_08029a98 | (ushort)DAT_08029a90 & *puVar4;
        }
        uVar5 = *(ushort *)
                 ((int)&pcd->usb->EP0R +
                 DAT_08029a7c + (uint)pcd->usb->BTABLE + (uint)pLVar8->number * 8) & 0x3ff;
        pcd->in_ep[uVar9].transferred = uVar5;
        pbVar7 = pcd->in_ep[uVar9].buffer + uVar5;
        pcd->in_ep[uVar9].buffer = pbVar7;
        uVar9 = pcd->in_ep[uVar9].remaining;
        if (uVar9 == 0) {
          app_usb_in_callback(pcd,(uint)pLVar8->number);
        }
        else {
          app_usb_pcd_transmit(pcd,(uint)pLVar8->number,pbVar7,uVar9);
        }
      }
    }
  }
  return;
}


/* @08029a9c app_usb_pcd_config_pma OK */

int __stdcall_softfp app_usb_pcd_config_pma(L434_PCD *pcd,uint ep,int double_buffer,uint offset)

{
  L434_USB_Endpoint *pLVar1;
  
  if ((int)(ep << 0x18) < 0) {
    pLVar1 = pcd->in_ep + (ep & 0x7f);
  }
  else {
    pLVar1 = pcd->out_ep + ep;
  }
  if (double_buffer == 0) {
    pLVar1->double_buffer = 0;
    pLVar1->pma = (ushort)offset;
  }
  else {
    pLVar1->double_buffer = 1;
    pLVar1->pma0 = (short)offset;
    pLVar1->pma1 = (short)(offset >> 0x10);
  }
  return 0;
}


/* @08029ade app_usb_enable_battery_charging_detection OK */

int __stdcall_softfp app_usb_enable_battery_charging_detection(L434_PCD *pcd)

{
  L434_USB_Regs *pLVar1;
  
  pLVar1 = pcd->usb;
  pcd->bcd_active = 1;
  pLVar1->BCDR = pLVar1->BCDR | 1;
  pLVar1->BCDR = pLVar1->BCDR | 2;
  return 0;
}


/* @08029b00 app_usb_enable_lpm OK */

int __stdcall_softfp app_usb_enable_lpm(L434_PCD *pcd)

{
  L434_USB_Regs *pLVar1;
  
  pLVar1 = pcd->usb;
  pcd->lpm_active = 1;
  pcd->lpm_state = 0;
  pLVar1->LPMCSR = pLVar1->LPMCSR | 1;
  pLVar1->LPMCSR = pLVar1->LPMCSR | 2;
  return 0;
}


/* @08029b28 app_usb_lpm_hook_noop OK */

void __stdcall_softfp app_usb_lpm_hook_noop(void)

{
  return;
}


/* @08029b2a app_SPI2_trap WARN */

void __stdcall_softfp app_SPI2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @08029b2c app_scsi_dispatch OK */

int __stdcall_softfp app_scsi_dispatch(L434_AppMSC *dev,byte lun,byte *cdb)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = *cdb;
  if (bVar1 == 0) {
    iVar2 = app_scsi_test_unit_ready(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 3) {
    iVar2 = app_scsi_request_sense(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x12) {
    iVar2 = app_scsi_inquiry(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x1a) {
    iVar2 = app_scsi_mode_sense6(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x1b) {
    iVar2 = app_scsi_no_data(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x1e) {
    iVar2 = app_scsi_no_data(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 == 0x23) {
    iVar2 = app_scsi_read_format_capacities(dev,lun,cdb);
    return iVar2;
  }
  if (bVar1 != 0x25) {
    if (bVar1 == 0x28) {
      iVar2 = app_scsi_read10(dev,lun,cdb);
      return iVar2;
    }
    if (bVar1 == 0x2a) {
      iVar2 = app_scsi_write10(dev,lun,cdb);
      return iVar2;
    }
    if (bVar1 == 0x2f) {
      iVar2 = app_scsi_verify10(dev,lun,cdb);
      return iVar2;
    }
    if (bVar1 != 0x43) {
      if (bVar1 != 0x5a) {
        app_scsi_queue_sense(dev,lun,5,0x20);
        return -1;
      }
      iVar2 = app_scsi_mode_sense10(dev,lun,cdb);
      return iVar2;
    }
    iVar2 = app_scsi_read_toc(dev,lun,cdb);
    return iVar2;
  }
  iVar2 = app_scsi_read_capacity10(dev,lun,cdb);
  return iVar2;
}


/* @08029bc2 app_scsi_read_toc OK */

int __stdcall_softfp app_scsi_read_toc(L434_AppMSC *dev,byte lun,byte *cdb)

{
  byte *pbVar1;
  uint uVar2;
  byte *pbVar3;
  L434_AppBOT *pLVar4;
  
  pbVar1 = DAT_08029ecc;
  pLVar4 = dev->bot;
  pbVar3 = pLVar4->data + DAT_08029ec8 + -0xc;
  if (((pbVar3[3] & 0xfd) == 0) && (pbVar3[8] < 2)) {
    uVar2 = pbVar3[4] & 7;
    if ((pbVar3[4] & 7) == 0) {
      uVar2 = (uint)(pbVar3[0xb] >> 6);
    }
    uVar2 = scsi_build_toc(pbVar3[3] & 2,uVar2,DAT_08029ecc);
    if (-1 < (int)uVar2) {
      pLVar4->data_length = (ushort)uVar2;
      uVar2 = uVar2 & 0xffff;
      while (uVar2 != 0) {
        uVar2 = uVar2 - 1 & 0xffff;
        pLVar4->data[uVar2] = pbVar1[uVar2];
      }
      return 0;
    }
  }
  app_scsi_queue_sense(dev,*pbVar3,5,0x20);
  return -1;
}


/* @08029c26 app_scsi_test_unit_ready OK */

int __stdcall_softfp app_scsi_test_unit_ready(L434_AppMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  undefined3 in_register_00000025;
  L434_AppBOT *pLVar2;
  
  pLVar2 = dev->bot;
  if (*(int *)(pLVar2->data + DAT_08029ed0 + -0xc) != 0) {
    app_scsi_queue_sense(dev,(pLVar2->data + DAT_08029ed0 + -0xc)[5],5,0x20);
    return -1;
  }
  iVar1 = (**(code **)(dev->storage_ops + 8))(CONCAT31(in_register_00000025,lun));
  if (iVar1 != 0) {
    app_scsi_queue_sense(dev,lun,2,0x3a);
    pLVar2->state = 5;
    return -1;
  }
  pLVar2->data_length = 0;
  return 0;
}


/* @08029c78 app_scsi_inquiry OK */

int __stdcall_softfp app_scsi_inquiry(L434_AppMSC *dev,byte lun,byte *cdb)

{
  L434_AppBOT *pLVar1;
  undefined3 in_register_00000025;
  int iVar2;
  uint uVar3;
  
  pLVar1 = dev->bot;
  if ((int)((uint)cdb[1] << 0x1f) < 0) {
    uVar3 = 7;
    iVar2 = DAT_08029fa4;
  }
  else {
    iVar2 = *(int *)(dev->storage_ops + 0x1c) + CONCAT31(in_register_00000025,lun) * 0x24;
    uVar3 = (uint)cdb[4];
    if ((ushort)(*(byte *)(iVar2 + 4) + 5) < uVar3) {
      return -1;
    }
  }
  pLVar1->data_length = (ushort)uVar3;
  while (uVar3 != 0) {
    uVar3 = uVar3 - 1 & 0xffff;
    pLVar1->data[uVar3] = *(byte *)(iVar2 + uVar3);
  }
  if (*DAT_08029fa8 == 1) {
    pLVar1->data[0] = 5;
  }
  else {
    pLVar1->data[0] = 0;
  }
  return 0;
}


/* @08029cda app_scsi_read_capacity10 OK */

int __stdcall_softfp app_scsi_read_capacity10(L434_AppMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  undefined3 in_register_00000025;
  L434_AppBOT *pLVar2;
  uint *puVar3;
  
  pLVar2 = dev->bot;
  puVar3 = &pLVar2->block_count;
  iVar1 = (**(code **)(dev->storage_ops + 4))
                    (CONCAT31(in_register_00000025,lun),puVar3,&pLVar2->block_size);
  if (iVar1 != 0) {
    app_scsi_queue_sense(dev,lun,2,0x3a);
    return -1;
  }
  pLVar2->data[0] = (byte)(*puVar3 - 1 >> 0x18);
  pLVar2->data[1] = (byte)(*puVar3 - 1 >> 0x10);
  pLVar2->data[2] = (byte)(*puVar3 - 1 >> 8);
  pLVar2->data[3] = (char)*puVar3 - 1;
  pLVar2->data[4] = 0;
  pLVar2->data[5] = 0;
  iVar1 = DAT_08029fac + -0xc;
  pLVar2->data[6] = (byte)((ushort)*(undefined2 *)(pLVar2->data + iVar1) >> 8);
  pLVar2->data[7] = (byte)*(undefined2 *)(pLVar2->data + iVar1);
  pLVar2->data_length = 8;
  return 0;
}


/* @08029d4a app_scsi_read_format_capacities OK */

int __stdcall_softfp app_scsi_read_format_capacities(L434_AppMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  undefined3 in_register_00000025;
  ushort uVar2;
  L434_AppBOT *pLVar3;
  undefined4 local_20;
  byte *local_1c [2];
  
  local_20 = CONCAT31(in_register_00000025,lun);
  pLVar3 = dev->bot;
  for (uVar2 = 0; uVar2 < 0xc; uVar2 = uVar2 + 1) {
    pLVar3->data[uVar2] = 0;
  }
  local_1c[0] = cdb;
  iVar1 = (**(code **)(dev->storage_ops + 4))(local_20,local_1c,&local_20);
  if (iVar1 != 0) {
    app_scsi_queue_sense(dev,lun,2,0x3a);
    return -1;
  }
  pLVar3->data[3] = 8;
  pLVar3->data[4] = (byte)((uint)(local_1c[0] + -1) >> 0x18);
  pLVar3->data[5] = (byte)((uint)(local_1c[0] + -1) >> 0x10);
  pLVar3->data[6] = (byte)((uint)(local_1c[0] + -1) >> 8);
  pLVar3->data[7] = (char)local_1c[0] - 1;
  pLVar3->data[8] = 2;
  pLVar3->data[9] = 0;
  pLVar3->data[10] = (byte)((uint)local_20 >> 8);
  pLVar3->data[0xb] = (byte)local_20;
  pLVar3->data_length = 0xc;
  return 0;
}


/* @08029dce app_scsi_mode_sense6 OK */

int __stdcall_softfp app_scsi_mode_sense6(L434_AppMSC *dev,byte lun,byte *cdb)

{
  L434_AppBOT *pLVar1;
  uint uVar2;
  
  pLVar1 = dev->bot;
  uVar2 = 8;
  pLVar1->data_length = 8;
  while (uVar2 != 0) {
    uVar2 = uVar2 - 1 & 0xffff;
    pLVar1->data[uVar2] = *(byte *)(DAT_0802a0e4 + uVar2);
  }
  return 0;
}


/* @08029df0 app_scsi_mode_sense10 OK */

int __stdcall_softfp app_scsi_mode_sense10(L434_AppMSC *dev,byte lun,byte *cdb)

{
  L434_AppBOT *pLVar1;
  uint uVar2;
  
  uVar2 = 8;
  pLVar1 = dev->bot;
  pLVar1->data_length = 8;
  while (uVar2 != 0) {
    uVar2 = uVar2 - 1 & 0xffff;
    pLVar1->data[uVar2] = *(byte *)(DAT_0802a0e8 + uVar2);
  }
  return 0;
}


/* @08029e12 app_scsi_request_sense OK */

int __stdcall_softfp app_scsi_request_sense(L434_AppMSC *dev,byte lun,byte *cdb)

{
  L434_AppBOT *pLVar1;
  int iVar2;
  byte bVar3;
  byte *pbVar4;
  
  pLVar1 = dev->bot;
  for (bVar3 = 0; bVar3 < 0x12; bVar3 = bVar3 + 1) {
    pLVar1->data[bVar3] = 0;
  }
  pLVar1->data[0] = 0x70;
  pLVar1->data[7] = 0xc;
  iVar2 = DAT_0802a1a4;
  pbVar4 = pLVar1->data + DAT_0802a0ec + -0xc;
  if ((uint)*pbVar4 != (uint)pbVar4[1]) {
    pLVar1->data[2] = pLVar1->data[DAT_0802a1a4 + (uint)*pbVar4 * 8 + -0xc];
    pLVar1->data[0xc] = pLVar1->data[iVar2 + (uint)*pbVar4 * 8 + -7];
    pLVar1->data[0xd] = pLVar1->data[iVar2 + (uint)*pbVar4 * 8 + -8];
    bVar3 = *pbVar4;
    *pbVar4 = bVar3 + 1;
    if ((byte)(bVar3 + 1) == 4) {
      *pbVar4 = 0;
    }
  }
  pLVar1->data_length = 0x12;
  if (cdb[4] < 0x13) {
    pLVar1->data_length = (ushort)cdb[4];
    iVar2 = 0;
  }
  else {
    iVar2 = -1;
  }
  return iVar2;
}


/* @08029e8e app_scsi_queue_sense OK */

void __stdcall_softfp app_scsi_queue_sense(L434_AppMSC *dev,byte lun,byte key,byte asc)

{
  byte bVar1;
  L434_AppBOT *pLVar2;
  byte *pbVar3;
  undefined3 in_register_0000002d;
  
  pLVar2 = dev->bot;
  pbVar3 = pLVar2->data + DAT_0802a1a8 + -0xc;
  pLVar2->data[DAT_0802a1a4 + (uint)*pbVar3 * 8 + -0xc] = key;
  *(int *)(pLVar2->sense_queue + (uint)*pbVar3 * 8 + 4) = CONCAT31(in_register_0000002d,asc) << 8;
  bVar1 = *pbVar3;
  *pbVar3 = bVar1 + 1;
  if ((byte)(bVar1 + 1) == 4) {
    *pbVar3 = 0;
  }
  return;
}


/* @08029ed4 app_scsi_no_data OK */

int __stdcall_softfp app_scsi_no_data(L434_AppMSC *dev,byte lun,byte *cdb)

{
  dev->bot->data_length = 0;
  return 0;
}


/* @08029ee2 app_scsi_read10 OK */

int __stdcall_softfp app_scsi_read10(L434_AppMSC *dev,byte lun,byte *cdb)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined3 in_register_00000025;
  L434_AppBOT *pLVar4;
  byte *pbVar5;
  
  pLVar4 = dev->bot;
  if (pLVar4->state == 0) {
    if ((int)((uint)pLVar4->data[DAT_0802a250 + -8] << 0x18) < 0) {
      iVar3 = (**(code **)(dev->storage_ops + 8))(CONCAT31(in_register_00000025,lun));
      if (iVar3 != 0) {
        app_scsi_queue_sense(dev,lun,2,0x3a);
        return -1;
      }
      pbVar5 = pLVar4->data + DAT_0802a254 + -0xc;
      *(uint *)pbVar5 =
           (uint)cdb[5] | (uint)cdb[4] << 8 | (uint)cdb[3] << 0x10 | (uint)cdb[2] << 0x18;
      bVar1 = cdb[7];
      bVar2 = cdb[8];
      *(uint *)(pbVar5 + 4) = (uint)CONCAT11(bVar1,bVar2);
      iVar3 = app_scsi_check_range(dev,lun,*(uint *)pbVar5,(uint)CONCAT11(bVar1,bVar2));
      if (iVar3 < 0) {
        return -1;
      }
      pLVar4->state = 2;
      iVar3 = DAT_08029fac + -0xc;
      *(uint *)pbVar5 = (uint)*(ushort *)(pLVar4->data + iVar3) * *(int *)pbVar5;
      iVar3 = (uint)*(ushort *)(pLVar4->data + iVar3) * *(int *)(pbVar5 + 4);
      *(int *)(pbVar5 + 4) = iVar3;
      if (*(int *)(pLVar4->data + DAT_0802a250 + -0xc) == iVar3) goto LAB_08029f92;
    }
    app_scsi_queue_sense(dev,pLVar4->data[DAT_0802a250 + -7],5,0x20);
    return -1;
  }
LAB_08029f92:
  pLVar4->data_length = 0x800;
  iVar3 = app_scsi_read_chunk(dev,lun);
  return iVar3;
}


/* @08029fb0 app_scsi_write10 OK */

int __stdcall_softfp app_scsi_write10(L434_AppMSC *dev,byte lun,byte *cdb)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined3 in_register_00000025;
  uint uVar4;
  L434_AppBOT *pLVar5;
  byte *pbVar6;
  
  pLVar5 = dev->bot;
  if (pLVar5->state != 0) {
    iVar3 = app_scsi_write_chunk(dev,lun);
    return iVar3;
  }
  if (-1 < (int)((uint)pLVar5->data[DAT_0802a250 + -8] << 0x18)) {
    iVar3 = (**(code **)(dev->storage_ops + 8))(CONCAT31(in_register_00000025,lun));
    if (iVar3 != 0) {
      app_scsi_queue_sense(dev,lun,2,0x3a);
      return -1;
    }
    iVar3 = (**(code **)(dev->storage_ops + 0xc))(lun);
    if (iVar3 != 0) {
      app_scsi_queue_sense(dev,lun,2,0x27);
      return -1;
    }
    pbVar6 = pLVar5->data + DAT_0802a254 + -0xc;
    *(uint *)pbVar6 = (uint)cdb[5] | (uint)cdb[4] << 8 | (uint)cdb[3] << 0x10 | (uint)cdb[2] << 0x18
    ;
    bVar1 = cdb[7];
    bVar2 = cdb[8];
    *(uint *)(pbVar6 + 4) = (uint)CONCAT11(bVar1,bVar2);
    iVar3 = app_scsi_check_range(dev,lun,*(uint *)pbVar6,(uint)CONCAT11(bVar1,bVar2));
    if (iVar3 < 0) {
      return -1;
    }
    iVar3 = DAT_0802a258 + -0xc;
    *(uint *)pbVar6 = (uint)*(ushort *)(pLVar5->data + iVar3) * *(int *)pbVar6;
    iVar3 = (uint)*(ushort *)(pLVar5->data + iVar3) * *(int *)(pbVar6 + 4);
    *(int *)(pbVar6 + 4) = iVar3;
    if (*(int *)(pLVar5->data + DAT_0802a250 + -0xc) == iVar3) {
      pLVar5->state = 1;
      uVar4 = *(uint *)(pbVar6 + 4);
      if (0x7ff < *(uint *)(pbVar6 + 4)) {
        uVar4 = 0x800;
      }
      app_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,pLVar5->data,uVar4 & 0xffff);
      return 0;
    }
  }
  app_scsi_queue_sense(dev,pLVar5->data[DAT_0802a250 + -7],5,0x20);
  return -1;
}


/* @0802a0a8 app_scsi_verify10 OK */

int __stdcall_softfp app_scsi_verify10(L434_AppMSC *dev,byte lun,byte *cdb)

{
  int iVar1;
  byte *pbVar2;
  L434_AppBOT *pLVar3;
  
  pLVar3 = dev->bot;
  if ((int)((uint)cdb[1] << 0x1e) < 0) {
    app_scsi_queue_sense(dev,lun,5,0x24);
    return -1;
  }
  pbVar2 = pLVar3->data + DAT_0802a254 + -0xc;
  iVar1 = app_scsi_check_range(dev,lun,*(uint *)pbVar2,*(uint *)(pbVar2 + 4) & 0xffff);
  if (iVar1 < 0) {
    return -1;
  }
  pLVar3->data_length = 0;
  return 0;
}


/* @0802a0f0 app_scsi_check_range OK */

int __stdcall_softfp app_scsi_check_range(L434_AppMSC *dev,byte lun,uint block,uint count)

{
  if (dev->bot->block_count < block + count) {
    app_scsi_queue_sense(dev,lun,5,0x21);
    return -1;
  }
  return 0;
}


/* @0802a116 app_scsi_read_chunk OK */

int __stdcall_softfp app_scsi_read_chunk(L434_AppMSC *dev,byte lun)

{
  int iVar1;
  uint dividend;
  byte *pbVar2;
  L434_AppBOT *pLVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  
  pLVar3 = dev->bot;
  pbVar2 = pLVar3->data + DAT_0802a368 + -0xc;
  dividend = *(uint *)(pLVar3->data + DAT_0802a368 + 0x28);
  if (0x800 < *(uint *)(pLVar3->data + DAT_0802a368 + 0x28)) {
    dividend = 0x800;
  }
  uVar4 = unsigned_divmod(dividend,(uint)*(ushort *)(pbVar2 + 0x2a));
  uVar5 = unsigned_divmod(*(uint *)(pbVar2 + 0x30),(uint)*(ushort *)(pbVar2 + 0x2a));
  iVar1 = (**(code **)(dev->storage_ops + 0x10))(lun,pLVar3->data,(int)uVar5,(uint)uVar4 & 0xffff);
  if (iVar1 < 0) {
    app_scsi_queue_sense(dev,lun,4,0x11);
    return -1;
  }
  app_usb_ll_transmit((L434_USB_DevicePrefix *)dev,0x81,pLVar3->data,dividend & 0xffff);
  *(uint *)(pbVar2 + 0x30) = *(int *)(pbVar2 + 0x30) + dividend;
  *(uint *)(pbVar2 + 0x34) = *(int *)(pbVar2 + 0x34) - dividend;
  *(uint *)pbVar2 = *(int *)pbVar2 - dividend;
  if (*(int *)(pbVar2 + 0x34) == 0) {
    pLVar3->state = 3;
  }
  return 0;
}


/* @0802a1ac app_scsi_write_chunk OK */

int __stdcall_softfp app_scsi_write_chunk(L434_AppMSC *dev,byte lun)

{
  int iVar1;
  uint uVar2;
  byte *pbVar3;
  L434_AppBOT *pLVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  
  pLVar4 = dev->bot;
  pbVar3 = pLVar4->data + DAT_0802a368 + -0xc;
  uVar2 = *(uint *)(pLVar4->data + DAT_0802a368 + 0x28);
  if (0x800 < *(uint *)(pLVar4->data + DAT_0802a368 + 0x28)) {
    uVar2 = 0x800;
  }
  uVar5 = unsigned_divmod(uVar2,(uint)*(ushort *)(pbVar3 + 0x2a));
  uVar6 = unsigned_divmod(*(uint *)(pbVar3 + 0x30),(uint)*(ushort *)(pbVar3 + 0x2a));
  iVar1 = (**(code **)(dev->storage_ops + 0x14))(lun,pLVar4->data,(int)uVar6,(uint)uVar5 & 0xffff);
  if (iVar1 < 0) {
    app_scsi_queue_sense(dev,lun,4,3);
    iVar1 = -1;
  }
  else {
    *(uint *)(pbVar3 + 0x30) = *(int *)(pbVar3 + 0x30) + uVar2;
    *(uint *)(pbVar3 + 0x34) = *(int *)(pbVar3 + 0x34) - uVar2;
    *(uint *)pbVar3 = *(int *)pbVar3 - uVar2;
    uVar2 = *(uint *)(pbVar3 + 0x34);
    if (uVar2 == 0) {
      app_bot_send_csw(dev,0);
    }
    else {
      if (0x7ff < uVar2) {
        uVar2 = 0x800;
      }
      app_usb_ll_prepare_receive((L434_USB_DevicePrefix *)dev,1,pLVar4->data,uVar2 & 0xffff);
    }
    iVar1 = 0;
  }
  return iVar1;
}


/* @0802a25c scsi_encode_toc_address OK */

void __stdcall_softfp scsi_encode_toc_address(byte *dst,int msf,uint sector)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  if (msf != 0) {
    uVar1 = unsigned_divmod(sector + 0x96,0x4b);
    dst[3] = (byte)(uVar1 >> 0x20);
    uVar1 = unsigned_divmod(sector + 0x96,0x4b);
    uVar2 = unsigned_divmod((uint)uVar1,0x3c);
    dst[2] = (byte)(uVar2 >> 0x20);
    uVar1 = unsigned_divmod((uint)uVar1,0x3c);
    dst[1] = (byte)uVar1;
    *dst = 0;
    return;
  }
  *dst = (byte)(sector >> 0x18);
  dst[1] = (byte)(sector >> 0x10);
  dst[2] = (byte)(sector >> 8);
  dst[3] = (byte)sector;
  return;
}


/* @0802a2aa scsi_build_toc OK */

uint __stdcall_softfp scsi_build_toc(int msf,int format,byte *dst)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  
  if (format == 0) {
    uVar3 = 0x14;
    *dst = 0;
    dst[1] = 0x12;
    dst[2] = 1;
    dst[3] = 1;
    dst[4] = 0;
    dst[5] = 0x14;
    dst[6] = 1;
    dst[7] = 0;
    scsi_encode_toc_address(dst + 8,msf,0);
    dst[0xc] = 0;
    dst[0xd] = 0x14;
    dst[0xe] = 0xaa;
    dst[0xf] = 0;
    scsi_encode_toc_address(dst + 0x10,msf,*DAT_0802a36c);
  }
  else if (format == 2) {
    uVar3 = 0x25;
    *dst = 0;
    dst[1] = 0x23;
    dst[2] = 1;
    dst[3] = 1;
    pbVar1 = dst + 4;
    for (bVar2 = 0; bVar2 < 3; bVar2 = bVar2 + 1) {
      *pbVar1 = 1;
      pbVar1[1] = 0x14;
      pbVar1[2] = 0;
      pbVar1[3] = bVar2 + 0xa0;
      pbVar1[4] = 0;
      pbVar1[5] = 0;
      pbVar1[6] = 0;
      pbVar1[7] = 0;
      pbVar1[8] = 1;
      pbVar1[9] = 0;
      pbVar1[10] = 0;
      pbVar1 = pbVar1 + 0xb;
    }
    scsi_encode_toc_address(pbVar1 + -4,msf,*DAT_0802a36c);
  }
  else {
    uVar3 = 0xffffffff;
  }
  return uVar3;
}


/* @0802a370 app_init OK */

void __stdcall_softfp app_init(void)

{
  int iVar1;
  
  if ((*DAT_0802a5c4 & 0x1ff) != 0) {
    disableIRQinterrupts();
    app_request_reset();
  }
  app_platform_init();
  app_clock_setup();
  app_gpio_setup();
  app_crc_clock_disable();
  diagnostic_load_or_init();
  rtc_init_and_check_time();
  app_lcd_init();
  lcd_show_text4(DAT_0802a5c8);
  lcd_request_update();
  app_verify_own_crc();
  device_record_init();
  profile_init_if_invalid();
  log_scan_pages();
  state_load();
  app_check_rcc_csr();
  event_init_hardware_and_flags();
  adc_reset_and_clear();
  rtc_configure_wakeup(0xb4);
  rtc_schedule_alarm_after_seconds(2);
  event_configure_mask(8);
  iVar1 = DAT_0802a6f0;
  *(undefined4 *)(DAT_0802a6f0 + 0xc) = 1;
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(undefined1 *)(iVar1 + 8) = 0;
  *(undefined2 *)(iVar1 + 10) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  app_recover_after_reset();
  app_state_loop();
  return;
}


/* @0802a3f6 app_state_loop OK */

void __stdcall_softfp app_state_loop(void)

{
  uint *puVar1;
  uint *puVar2;
  int *piVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  longlong lVar9;
  
  do {
    state_check_slot_index();
    puVar1 = DAT_0802a6f4;
    iVar5 = rtc_poll_calendar_change();
    if (iVar5 == 1) {
      lVar9 = rtc_read_time((longlong *)0x0);
      state_update_word_and_crc(puVar1,(uint)lVar9);
    }
    iVar5 = DAT_0802a6f0;
    *(undefined4 *)(DAT_0802a6f0 + 0xc) = 1;
    puVar2 = DAT_0802a9bc;
    iVar7 = DAT_0802a9b8;
    switch(puVar1[0x42]) {
    case 0:
      iVar7 = event_test_and_clear(8);
      if (iVar7 == 1) {
        state_ready();
      }
      break;
    case 1:
      iVar7 = event_test_and_clear(0x10);
      if ((iVar7 == 1) || (iVar7 = app_read_connection_flag(), puVar2 = DAT_0802a74c, iVar7 == 1)) {
        event_configure_mask(0x20);
        delay_ticks(200);
        iVar7 = event_test_and_clear(0x20);
        if ((iVar7 == 0) && (iVar7 = app_read_connection_flag(), iVar7 == 1)) {
          lcd_clear_symbol(5);
          lcd_show_text4(DAT_0802a748);
          lcd_request_update();
          state_update_word_and_crc(puVar1 + 0x42,2);
          state_update_word_and_crc(puVar1 + 0x43,3);
          usb_prepare_connection_events();
        }
        else {
          event_configure_mask(0x13);
        }
      }
      else {
        uVar8 = DAT_0802a74c[0x9a];
        if ((((((uVar8 == 1) || (uVar8 == 3)) || (uVar8 == 5)) || ((uVar8 == 7 || (uVar8 == 9)))) ||
            ((uVar8 == 0xb || (iVar7 = event_test_and_clear(2), iVar7 == 1)))) &&
           ((((puVar1[0x30] == 0 && (*DAT_0802a750 != 0)) && (puVar2[0x61] != 2)) &&
            ((puVar2[0xbd] == 1 ||
             ((uVar8 = diagnostic_get_code(), uVar8 == 0 && (0xe0f < puVar1[0x44])))))))) {
          iVar7 = profile_check_crc();
          if (iVar7 == 1) {
            *(undefined1 *)(iVar5 + 8) = 0;
            lcd_clear_symbol(5);
            lcd_set_symbol(3);
            lcd_request_update();
            app_adc_conditional_hsi_delay();
            diagnostic_init();
            log_init_pages();
            state_reset_with_rtc();
            check_supply_at_start();
            lVar9 = rtc_read_time((longlong *)0x0);
            state_update_word_and_crc(puVar1,(uint)lVar9);
            state_update_word_and_crc(puVar1 + 0x3e,*puVar1);
            uVar8 = puVar2[0x9a];
            if ((((uVar8 == 0) || (uVar8 == 1)) || (uVar8 == 2)) || (uVar8 == 3)) {
              if (puVar2[2] == 0) {
                state_restore_run();
              }
              else {
                if ((uVar8 == 2) || (uVar8 == 3)) {
                  state_update_word_and_crc(puVar1 + 0x42,3);
                  state_update_word_and_crc(puVar1 + 0x43,2);
                  rtc_configure_wakeup(*puVar2);
                  event_configure_mask(4);
                  sample_acquire_and_log();
                }
                else {
                  state_update_word_and_crc(puVar1 + 0x42,3);
                  state_update_word_and_crc(puVar1 + 0x43,0);
                  rtc_configure_wakeup(0xb4);
                  rtc_schedule_alarm_after_seconds(puVar2[2]);
                  event_configure_mask(8);
                }
LAB_0802a6a6:
                lcd_show_text4(DAT_0802a960);
              }
            }
            else if (((uVar8 == 4) || (uVar8 == 5)) || ((uVar8 == 6 || (uVar8 == 7)))) {
              state_update_word_and_crc(puVar1 + 0x42,3);
              state_update_word_and_crc(puVar1 + 0x43,2);
              rtc_configure_wakeup(*puVar2);
              rtc_schedule_alarm_after_seconds(2);
              event_configure_mask(0xe);
              if ((puVar2[0x9a] == 6) || (puVar2[0x9a] == 7)) {
                sample_acquire_and_stage();
              }
              lcd_show_start_prompt_or_measurement(0);
              *(undefined4 *)(iVar5 + 0x18) = 1;
              *(undefined4 *)(iVar5 + 0x1c) = 1;
            }
            else {
              if ((puVar2[0x83] == 1) &&
                 ((((uVar8 == 8 || (uVar8 == 9)) || (uVar8 == 10)) || (uVar8 == 0xb)))) {
                state_update_word_and_crc(puVar1 + 0x42,3);
                state_update_word_and_crc(puVar1 + 0x43,2);
                rtc_configure_wakeup(*puVar2);
                event_configure_mask(6);
                if ((puVar2[0x9a] == 10) || (puVar2[0x9a] == 0xb)) {
                  sample_acquire_and_stage();
                }
                goto LAB_0802a6a6;
              }
              state_restore_run();
            }
          }
          else {
            diagnostic_record(0xd2,0x195);
          }
        }
        else {
          lcd_select_ready_prompt();
        }
      }
      break;
    case 2:
      *(undefined4 *)(iVar5 + 0xc) = 0;
      iVar7 = event_test_and_clear(0x20);
      if (iVar7 == 1) {
        state_ready();
      }
      break;
    case 3:
      uVar8 = *(uint *)(DAT_0802a9b8 + 0x4c);
      if (uVar8 == 0) {
        if (((DAT_0802a9bc[0x1b] == 0) || (DAT_0802a9bc[0x1b] == 1)) &&
           (iVar7 = event_test_and_clear(8), iVar7 == 1)) {
          state_restore_run();
        }
      }
      else if (uVar8 == 2) {
        uVar8 = DAT_0802a9bc[0x1b];
        if ((uVar8 == 2) || (uVar8 == 3)) {
          iVar6 = event_test_and_clear(4);
          if (iVar6 == 1) {
            if (*puVar1 < *(int *)(iVar7 + 0x38) + DAT_0802a74c[2]) {
              sample_acquire_and_log();
              iVar7 = log_check_page_limit();
joined_r0x0802a75e:
              if (iVar7 == 1) {
                state_stop();
                lcd_update_status(0);
              }
            }
            else {
              state_restore_run();
            }
          }
        }
        else if (((uVar8 == 4) || (uVar8 == 5)) || ((uVar8 == 6 || (uVar8 == 7)))) {
          iVar7 = event_test_and_clear(8);
          if (iVar7 == 1) {
            lcd_show_start_prompt_or_measurement(*(uint *)(iVar5 + 0x1c));
            *(uint *)(iVar5 + 0x1c) = -(uint)(*(int *)(iVar5 + 0x1c) == 0) >> 0x1f;
            if ((int)(uint)*DAT_0802a9c0 < DAT_0802a9c4) {
              *(undefined4 *)(iVar5 + 0x18) = 0;
            }
            else {
              rtc_schedule_alarm_after_seconds(2);
            }
          }
          iVar7 = event_test_and_clear(2);
          if (iVar7 == 1) {
            if ((puVar2[0x1b] == 4) || (puVar2[0x1b] == 5)) {
              state_restore_run();
            }
            else {
              state_enter_run_with_staged_sample();
            }
          }
          iVar7 = event_test_and_clear(4);
          if (iVar7 == 1) {
            if ((puVar2[0x1b] == 4) || (puVar2[0x1b] == 5)) {
              adc_acquire();
            }
            else {
              sample_commit_then_acquire();
              iVar7 = log_check_page_limit();
              if (iVar7 == 1) {
                state_stop();
                lcd_update_status(0);
              }
            }
            if ((*(int *)(iVar5 + 0x18) == 0) && (DAT_0802aaac <= (int)(uint)*DAT_0802a9c0)) {
              *(undefined4 *)(iVar5 + 0x18) = 1;
              rtc_schedule_alarm_after_seconds(2);
            }
          }
        }
        else if ((((uVar8 == 8) || (uVar8 == 9)) || (uVar8 == 10)) || (uVar8 == 0xb)) {
          iVar7 = event_test_and_clear(2);
          if (iVar7 == 1) {
            state_stop();
            lcd_update_status(0);
          }
          iVar7 = event_test_and_clear(4);
          if (iVar7 == 1) {
            if ((puVar2[0x1b] != 8) && (puVar2[0x1b] != 9)) {
              sample_commit_then_acquire();
              if ((*(ushort *)(iVar5 + 4) & 0xfff) <= *puVar2) {
                state_enter_run_with_staged_sample();
              }
              iVar7 = log_check_page_limit();
              goto joined_r0x0802a75e;
            }
            uVar8 = adc_read_packed_sample();
            if ((uVar8 & 0xfff) <= *puVar2) {
              state_restore_run();
            }
          }
        }
      }
      else if (uVar8 < 2) {
        iVar6 = event_test_and_clear(8);
        if (iVar6 == 1) {
          *(undefined4 *)(iVar5 + 0x10) = 1;
          event_configure_mask(0x14);
          iVar6 = DAT_0802aab0;
          if (*(int *)(DAT_0802aab0 + 0x178) == 0) {
            event_enable_mask_bits(2);
          }
          if (*(int *)(iVar6 + 0x2f8) == 1) {
            event_enable_mask_bits(1);
          }
        }
        iVar6 = event_test_and_clear(4);
        if (iVar6 == 1) {
          sample_acquire_and_log();
          lcd_render_measurement();
          lcd_update_status(0);
        }
        iVar6 = event_test_and_clear(2);
        if (iVar6 == 1) {
          stats_check_mkt_alarm();
          if (*(dword *)(DWORD_0802abf8 + 0x20) == DWORD_0802abfc) {
            state_stop();
          }
          else {
            state_stop_substate2();
          }
          lcd_update_status(0);
        }
        else if ((*(int *)(iVar5 + 0x10) == 1) &&
                ((iVar6 = event_test_and_clear(0x10), iVar6 == 1 ||
                 (iVar6 = app_read_connection_flag(), iVar6 == 1)))) {
          if (*(uint *)(iVar7 + 0x40) < DWORD_0802ac00) {
            state_update_word_and_crc(puVar1 + 0x40,*puVar1);
            state_update_word_and_crc(puVar1 + 0x41,*puVar1);
          }
          stats_check_mkt_alarm();
          state_usb_pdf();
          lcd_update_status(0);
        }
        else {
          iVar7 = log_check_page_limit();
          if (iVar7 == 1) {
            stats_check_mkt_alarm();
            state_stop();
            lcd_update_status(0);
          }
          else if ((*(int *)(DWORD_0802ac04 + 4) == 1) &&
                  (iVar7 = event_test_and_clear(1), iVar7 == 1)) {
            bVar4 = *(char *)(iVar5 + 8) + 1;
            *(byte *)(iVar5 + 8) = bVar4;
            if (10 < bVar4) {
              *(undefined1 *)(iVar5 + 8) = 0;
            }
            lcd_render_measurement();
            lcd_update_status(0);
          }
        }
      }
      else {
        diagnostic_record(0xc9,DWORD_0802ac08);
      }
      break;
    case 4:
      if (puVar1[0x43] == 2) {
        iVar7 = event_test_and_clear(4);
        if (iVar7 == 1) {
          sample_acquire_and_log();
        }
        iVar7 = event_test_and_clear(0x10);
        if ((iVar7 == 1) || (iVar7 = app_read_connection_flag(), iVar7 == 1)) {
LAB_0802aa56:
          state_usb_pdf();
        }
        else {
          iVar7 = log_check_page_limit();
          if (iVar7 == 1) {
            state_stop();
          }
          else {
            iVar7 = event_test_and_clear(2);
            if (iVar7 == 1) goto LAB_0802aa66;
            if (*(int *)(DAT_0802aab0 + 600) == 1) {
              lcd_handle_stop_profile_prompt(0x16,DAT_0802ac9c);
            }
            else if (*(int *)(DAT_0802aab0 + 0x2f4) == 0) {
              lcd_handle_stop_profile_prompt(0x14,DAT_0802aca0);
            }
            else {
              lcd_handle_stop_profile_prompt(0x16,DAT_0802aca0);
            }
          }
        }
      }
      else if (puVar1[0x43] == 3) {
        iVar7 = event_test_and_clear(0x10);
        if ((iVar7 == 1) || (iVar7 = app_read_connection_flag(), iVar7 == 1)) goto LAB_0802aa56;
        iVar7 = event_test_and_clear(2);
        if (iVar7 == 1) {
LAB_0802aa66:
          state_return_to_ready();
        }
        else if (*(int *)(DAT_0802aab0 + 600) == 1) {
          lcd_handle_stop_profile_prompt(0x12,DAT_0802ac9c);
        }
        else if (*(int *)(DAT_0802aab0 + 0x2f4) == 1) {
          lcd_handle_stop_profile_prompt(0x12,DAT_0802aca0);
        }
        else {
          lcd_handle_stop_profile_prompt(0x10,DAT_0802aca0);
        }
      }
      else {
        diagnostic_record(0xc9,DAT_0802ad4c);
      }
      break;
    case 5:
      *(undefined4 *)(iVar5 + 0xc) = 0;
      iVar7 = event_test_and_clear(0x20);
      if (iVar7 == 1) {
        state_stop();
      }
      break;
    default:
      diagnostic_record(0xc9,DAT_0802ad50);
    }
    state_checkpoint_timestamp();
    state_checkpoint_remaining_time();
    piVar3 = DAT_0802ad54;
    if (*DAT_0802ad54 == 1) {
      lcd_show_error_code(0xd2);
    }
    if ((*(int *)DWORD_0802abf8 == 0) && (piVar3[0x12] != 2)) {
      lcd_show_text4(DAT_0802ad58);
    }
    iVar7 = event_test_and_clear(0x40);
    if (iVar7 == 1) {
      diagnostic_record(0xb,0);
      rtc_reconfigure_after_event_40();
    }
    uVar8 = diagnostic_has_code(0xb);
    puVar1 = DAT_0802adf0;
    if (uVar8 == 0) {
      if ((int)(DAT_0802adf0[6] << 0x11) < 0) {
        diagnostic_record(0xb,1);
      }
      if ((puVar1[6] & 0x30000) != 0x10000) {
        diagnostic_record(0xb,2);
      }
    }
    iVar7 = power_read_pvdo();
    if (iVar7 == 1) {
      lcd_set_symbol(4);
      uVar8 = diagnostic_get_count(2);
      if (uVar8 < 10) {
        diagnostic_record(2,0);
      }
    }
    if ((piVar3[0x12] != 4) && (piVar3[0x12] != 5)) {
      diagnostic_display_first_error();
    }
    iVar7 = piVar3[0x12];
    if ((((iVar7 != 3) && (iVar7 != 4)) && (iVar7 != 5)) && ((uint)piVar3[0x14] < 0xe10)) {
      lcd_clear_symbol(5);
      lcd_show_text4(DAT_0802ae2c);
    }
    lcd_request_update();
    uVar8 = event_read_flags();
    if ((uVar8 & 199) == 0) {
      *(undefined2 *)(iVar5 + 10) = 0;
      puVar1 = DAT_0802adf0;
      if (*(int *)(iVar5 + 0xc) == 1) {
        *DAT_0802adf0 = *DAT_0802adf0 | 0x10000000;
        puVar2 = DAT_0802ae9c;
        *DAT_0802ae9c = DAT_0802aea0 & *DAT_0802ae9c | 0x800;
        power_enter_deep_sleep(1,1);
        *puVar1 = *puVar1 | 0x10000000;
        *puVar2 = *puVar2 | 0x1800;
        rtc_wait_for_register_sync();
      }
    }
    else if (*(ushort *)(iVar5 + 10) < 0x11) {
      *(ushort *)(iVar5 + 10) = *(ushort *)(iVar5 + 10) + 1;
    }
    else {
      diagnostic_record(1,uVar8 & 199);
    }
  } while( true );
}


/* @0802ac0c sample_acquire_and_stage OK */

void __stdcall_softfp sample_acquire_and_stage(void)

{
  undefined4 *puVar1;
  ushort uVar2;
  uint sample;
  int iVar3;
  ushort uVar4;
  uint uVar5;
  
  sample = adc_read_packed_sample();
  iVar3 = sample_classify_range(sample);
  puVar1 = DAT_0802af58;
  if (iVar3 == 1) {
    uVar5 = *(uint *)(DAT_0802aea4 + 0x28);
    if ((int)(*(uint *)(DAT_0802aea4 + 0x28) & 0xffff) < (int)DAT_0802aea8) {
      uVar5 = DAT_0802aea8;
    }
    sample = (uint)(ushort)((ushort)uVar5 & 0xfff | (ushort)sample & 0xf000 | 0x4000);
  }
  uVar4 = (ushort)sample;
  if (iVar3 == 2) {
    uVar2 = (ushort)*(uint *)(DAT_0802aea4 + 0x2c);
    if (DAT_0802aeac <= (int)(*(uint *)(DAT_0802aea4 + 0x2c) & 0xffff)) {
      uVar2 = (short)DAT_0802aeac - 1;
    }
    uVar4 = uVar2 & 0xfff | uVar4 & 0xf000 | 0x4000;
  }
  *(ushort *)(DAT_0802af58 + 1) = uVar4;
  *puVar1 = *DAT_0802af5c;
  *(undefined2 *)((int)puVar1 + 6) = *DAT_0802af60;
  return;
}


/* @0802aca4 sample_commit_then_acquire OK */

void __stdcall_softfp sample_commit_then_acquire(void)

{
  sample_commit_staged(0);
  sample_acquire_and_stage();
  return;
}


/* @0802acb2 sample_commit_staged OK */

void __stdcall_softfp sample_commit_staged(int check_range)

{
  uint *puVar1;
  uint *address;
  int iVar2;
  uint uVar3;
  
  puVar1 = DAT_0802af58;
  if (check_range == 1) {
    iVar2 = sample_classify_range((uint)(ushort)DAT_0802af58[1]);
    if ((iVar2 == 1) && (uVar3 = diagnostic_has_code(200), uVar3 == 0)) {
      diagnostic_record(200,(uint)*(ushort *)((int)puVar1 + 6));
    }
    if ((iVar2 == 2) && (uVar3 = diagnostic_has_code(200), uVar3 == 0)) {
      diagnostic_record(200,(uint)*(ushort *)((int)puVar1 + 6));
    }
    *(ushort *)(puVar1 + 1) = (ushort)puVar1[1] | 0x2000;
  }
  iVar2 = log_check_page_limit();
  if (iVar2 == 0) {
    stats_update_sample_counters((uint)(ushort)puVar1[1],*puVar1);
  }
  if (check_range == 1) {
    stats_update_zone_durations((uint)(ushort)puVar1[1],*puVar1);
    stats_check_elapsed_limit();
    address = DAT_0802afec;
    if (DAT_0802afec[9] == 1) {
      *(ushort *)(puVar1 + 1) = (ushort)puVar1[1] | 0x1000;
    }
    if (*address < DAT_0802b068) {
      state_update_word_and_crc(address,*puVar1);
    }
  }
  iVar2 = log_check_page_limit();
  if (iVar2 == 0) {
    log_append_sample_to_page((ushort)puVar1[1],*puVar1);
  }
  return;
}


/* @0802ad5c lcd_handle_stop_profile_prompt OK */

void __stdcall_softfp lcd_handle_stop_profile_prompt(uint mask,char *text)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  char *s;
  undefined4 local_18;
  
  mem_fill_aligned(&local_18,4,0);
  iVar3 = DAT_0802aea4;
  s = (char *)(DAT_0802aea4 + DAT_0802b06c);
  local_18 = *(undefined4 *)s;
  iVar1 = event_test_and_clear(1);
  if (iVar1 != 1) {
    iVar3 = event_test_and_clear(8);
    if (iVar3 == 1) {
      lcd_clear_keep_status_battery();
      lcd_show_text4(text);
      event_configure_mask(mask & 0xff | 1);
    }
    return;
  }
  uVar2 = string_length(s);
  if ((uVar2 != 0) && (*(int *)(iVar3 + 0x180) == 1)) {
    lcd_clear_keep_status_battery();
    lcd_set_symbol(5);
    lcd_show_text4((char *)&local_18);
    rtc_schedule_alarm_after_seconds(5);
    event_configure_mask(mask & 0xff | 8);
    return;
  }
  event_configure_mask(mask & 0xff);
  return;
}


/* @0802adf4 lcd_select_ready_prompt OK */

void __stdcall_softfp lcd_select_ready_prompt(void)

{
  if (*(int *)(DAT_0802aea4 + 600) == 1) {
    lcd_handle_stop_profile_prompt(0x12,DAT_0802b0fc);
    return;
  }
  if (*(int *)(DAT_0802aea4 + 0x184) == 2) {
    lcd_handle_stop_profile_prompt(0x12,DAT_0802b100);
    return;
  }
  lcd_handle_stop_profile_prompt(0x12,DAT_0802b104);
  return;
}


/* @0802ae30 lcd_show_start_prompt_or_measurement OK */

void __stdcall_softfp lcd_show_start_prompt_or_measurement(uint mode)

{
  int iVar1;
  uint uVar2;
  undefined4 local_10 [2];
  
  iVar1 = DAT_0802aea4;
  local_10[0] = *(undefined4 *)(DAT_0802aea4 + DAT_0802b06c);
  if (mode != 0) {
    lcd_render_measurement();
    return;
  }
  uVar2 = string_length((char *)(DAT_0802aea4 + DAT_0802b06c));
  if ((uVar2 != 0) && (*(int *)(iVar1 + 0x184) == 1)) {
    lcd_clear_keep_status_battery();
    lcd_set_symbol(5);
    lcd_show_text4((char *)local_10);
    return;
  }
  if (*(int *)(iVar1 + 600) == 1) {
    lcd_clear_keep_status_battery();
    lcd_show_text4(DAT_0802b0fc);
    return;
  }
  lcd_clear_keep_status_battery();
  lcd_show_text4(DAT_0802b104);
  return;
}


/* @0802aeb0 state_ready OK */

void __stdcall_softfp state_ready(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char *s;
  undefined4 local_18 [2];
  
  mem_fill_aligned(local_18,4,0);
  iVar2 = DAT_0802b1a0;
  s = (char *)(DAT_0802b1a0 + DAT_0802b06c);
  local_18[0] = *(undefined4 *)s;
  *(undefined4 *)(DAT_0802af58 + 0xc) = 0;
  iVar1 = DAT_0802af5c;
  state_update_word_and_crc((uint *)(DAT_0802af5c + 0x108),1);
  state_update_word_and_crc((uint *)(iVar1 + 0x10c),3);
  lcd_clear_all();
  uVar3 = string_length(s);
  if ((uVar3 == 0) || (*(int *)(iVar2 + 0x184) != 1)) {
    if (*(int *)(iVar2 + 600) == 1) {
      lcd_show_text4(DAT_0802b0fc);
    }
    else if (*(int *)(iVar2 + 0x184) == 2) {
      lcd_show_text4(DAT_0802b100);
    }
    else {
      lcd_show_text4(DAT_0802b104);
    }
    event_configure_mask(0x13);
  }
  else {
    lcd_set_symbol(5);
    lcd_show_text4((char *)local_18);
    event_configure_mask(0x12);
  }
  rtc_configure_wakeup(0xb4);
  return;
}


/* @0802af64 state_enter_run_with_staged_sample OK */

void __stdcall_softfp state_enter_run_with_staged_sample(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  uint seconds;
  uint uVar4;
  int iVar5;
  
  event_configure_mask(0);
  event_test_and_clear(8);
  event_test_and_clear(4);
  piVar2 = DAT_0802b280;
  state_update_word_and_crc((uint *)(DAT_0802b280 + 0x42),3);
  state_update_word_and_crc((uint *)(piVar2 + 0x43),1);
  lcd_set_symbol(3);
  sample_commit_staged(1);
  lcd_render_measurement();
  lcd_update_status(0);
  piVar3 = DAT_0802b284;
  DAT_0802b284[4] = 0;
  iVar1 = DAT_0802b1a0;
  uVar4 = *(uint *)(DAT_0802b1a0 + 4);
  if (uVar4 < 2) {
    uVar4 = 2;
  }
  iVar5 = *piVar2;
  if ((uint)(iVar5 - *piVar3) <= uVar4) {
    uVar4 = (uVar4 - iVar5) + *piVar3;
  }
  seconds = 2;
  if (2 < uVar4) {
    seconds = uVar4;
  }
  rtc_schedule_alarm_after_seconds(seconds);
  if (*(int *)(iVar1 + 0x2f8) == 1) {
    event_configure_mask(0xd);
    return;
  }
  event_configure_mask(0xc);
  return;
}


/* @0802aff0 state_restore_run OK */

void __stdcall_softfp state_restore_run(void)

{
  uint *puVar1;
  uint seconds;
  
  puVar1 = DAT_0802b280;
  state_update_word_and_crc(DAT_0802b280 + 0x42,3);
  state_update_word_and_crc(puVar1 + 0x43,1);
  lcd_set_symbol(3);
  sample_acquire_and_log();
  lcd_render_measurement();
  lcd_update_status(0);
  if (puVar1[0x3f] < DAT_0802b068) {
    state_update_word_and_crc(puVar1 + 0x3f,*puVar1);
  }
  puVar1 = DAT_0802b1a0;
  rtc_configure_wakeup(*DAT_0802b1a0);
  *(undefined4 *)(DAT_0802b284 + 0x10) = 0;
  seconds = puVar1[1];
  if (seconds < 2) {
    seconds = 2;
  }
  rtc_schedule_alarm_after_seconds(seconds);
  if (puVar1[0xbe] == 1) {
    event_configure_mask(0xd);
    return;
  }
  event_configure_mask(0xc);
  return;
}


/* @0802b070 state_stop_substate2 OK */

void __stdcall_softfp state_stop_substate2(void)

{
  int iVar1;
  uint *puVar2;
  int *piVar3;
  
  puVar2 = DAT_0802b280;
  state_update_word_and_crc(DAT_0802b280 + 0x42,4);
  state_update_word_and_crc(puVar2 + 0x43,2);
  lcd_clear_symbol(3);
  lcd_clear_keep_status_battery();
  iVar1 = DAT_0802b1a0;
  piVar3 = (int *)(DAT_0802b1a0 + 600);
  if (*piVar3 == 1) {
    lcd_show_text4(DAT_0802b288);
  }
  else {
    lcd_show_text4(DAT_0802b28c);
  }
  if (puVar2[0x40] < DAT_0802b290) {
    state_update_word_and_crc(puVar2 + 0x40,*puVar2);
    state_update_word_and_crc(puVar2 + 0x41,*puVar2);
  }
  if (*piVar3 == 1) {
    event_configure_mask(0x17);
    return;
  }
  if (*(int *)(iVar1 + 0x2f4) == 1) {
    event_configure_mask(0x17);
    return;
  }
  event_configure_mask(0x15);
  return;
}


/* @0802b108 state_stop OK */

void __stdcall_softfp state_stop(void)

{
  int iVar1;
  uint *puVar2;
  int *piVar3;
  
  *(undefined4 *)(DAT_0802b284 + 0xc) = 0;
  puVar2 = DAT_0802b280;
  state_update_word_and_crc(DAT_0802b280 + 0x42,4);
  state_update_word_and_crc(puVar2 + 0x43,3);
  lcd_clear_symbol(3);
  lcd_clear_keep_status_battery();
  iVar1 = DAT_0802b1a0;
  piVar3 = (int *)(DAT_0802b1a0 + 600);
  if (*piVar3 == 1) {
    lcd_show_text4(DAT_0802b288);
  }
  else {
    lcd_show_text4(DAT_0802b28c);
  }
  if (puVar2[0x40] < DAT_0802b290) {
    state_update_word_and_crc(puVar2 + 0x40,*puVar2);
    state_update_word_and_crc(puVar2 + 0x41,*puVar2);
  }
  rtc_configure_wakeup(0xb4);
  if (*piVar3 == 1) {
    event_configure_mask(0x13);
    return;
  }
  if (*(int *)(iVar1 + 0x2f4) == 1) {
    event_configure_mask(0x13);
    return;
  }
  event_configure_mask(0x11);
  return;
}


/* @0802b1a4 state_usb_pdf OK */

void __stdcall_softfp state_usb_pdf(void)

{
  int iVar1;
  int iVar2;
  
  event_enable_mask_bits(0x20);
  delay_ticks(200);
  iVar1 = event_test_and_clear(0x20);
  if ((iVar1 == 0) && (iVar2 = app_read_connection_flag(), iVar1 = DAT_0802b280, iVar2 == 1)) {
    state_update_word_and_crc((uint *)(DAT_0802b280 + 0x108),5);
    state_update_word_and_crc((uint *)(iVar1 + 0x10c),3);
    lcd_clear_symbol(3);
    lcd_clear_keep_status_battery();
    if (*DAT_0802b3a8 == 1) {
      lcd_show_text4(DAT_0802b3ac);
    }
    else {
      lcd_show_text4(DAT_0802b3b0);
    }
    lcd_request_update();
    log_finalize_partial_page(0xaa00);
    usb_prepare_connection_events();
    return;
  }
  event_disable_mask_bits(0x20);
  return;
}


/* @0802b218 usb_prepare_connection_events OK */

void __stdcall_softfp usb_prepare_connection_events(void)

{
  int iVar1;
  
  iVar1 = DAT_0802b284;
  *(undefined4 *)(DAT_0802b284 + 0xc) = 0;
  event_configure_mask(0x20);
  usb_start_session_if_connected(*(int *)(iVar1 + 0x14));
  *(undefined4 *)(iVar1 + 0x14) = 0;
  return;
}


/* @0802b230 adc_read_packed_sample OK */

uint __stdcall_softfp adc_read_packed_sample(void)

{
  ushort uVar1;
  uint detail;
  uint uVar2;
  undefined4 in_r2;
  undefined4 local_10;
  
  local_10 = in_r2;
  mem_fill_bytes(&local_10,2,0);
  detail = adc_acquire();
  uVar1 = *DAT_0802b3b4 & 0xfff | (ushort)local_10 & 0xf000;
  if (detail == 0) {
    local_10 = CONCAT22(local_10._2_2_,uVar1);
  }
  else {
    local_10 = CONCAT22(local_10._2_2_,uVar1) | 0x8000;
    uVar2 = diagnostic_get_count(0xd);
    if (uVar2 < 10) {
      diagnostic_record(0xd,detail);
    }
  }
  return local_10;
}


/* @0802b294 sample_acquire_and_log OK */

void __stdcall_softfp sample_acquire_and_log(void)

{
  uint *puVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  undefined4 local_18;
  
  local_18 = adc_read_packed_sample();
  iVar3 = sample_classify_range(local_18);
  puVar1 = DAT_0802b58c;
  puVar5 = DAT_0802b58c + 0x43;
  if (iVar3 == 1) {
    uVar4 = *(uint *)(DAT_0802b590 + 0x28);
    if ((int)(*(uint *)(DAT_0802b590 + 0x28) & 0xffff) < (int)DAT_0802b594) {
      uVar4 = DAT_0802b594;
    }
    local_18._2_2_ = (undefined2)(local_18 >> 0x10);
    local_18 = CONCAT22(local_18._2_2_,(ushort)uVar4 & 0xfff | (ushort)local_18 & 0xf000) | 0x4000;
    if ((*puVar5 == 1) && (uVar4 = diagnostic_has_code(200), uVar4 == 0)) {
      diagnostic_record(200,(uint)*DAT_0802b3b4);
    }
  }
  if (iVar3 == 2) {
    uVar2 = (ushort)*(uint *)(DAT_0802b590 + 0x2c);
    if (DAT_0802b598 <= (int)(*(uint *)(DAT_0802b590 + 0x2c) & 0xffff)) {
      uVar2 = (short)DAT_0802b598 - 1;
    }
    local_18 = CONCAT22(local_18._2_2_,uVar2 & 0xfff | (ushort)local_18 & 0xf000) | 0x4000;
    if ((*puVar5 == 1) && (uVar4 = diagnostic_has_code(200), uVar4 == 0)) {
      diagnostic_record(200,(uint)*DAT_0802b3b4);
    }
  }
  if (*puVar5 == 1) {
    local_18 = local_18 | 0x2000;
  }
  iVar3 = log_check_page_limit();
  if (iVar3 == 0) {
    stats_update_sample_counters(local_18,*puVar1);
  }
  if (*puVar5 == 1) {
    stats_update_zone_durations(local_18,*puVar1);
    stats_check_elapsed_limit();
    if (puVar1[0x48] == 1) {
      local_18 = local_18 | 0x1000;
    }
  }
  iVar3 = log_check_page_limit();
  if (iVar3 == 0) {
    log_append_sample_to_page((ushort)local_18,*puVar1);
  }
  return;
}


/* @0802b3b8 lcd_render_measurement OK */

void __stdcall_softfp lcd_render_measurement(void)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  float fVar5;
  int iVar6;
  double dVar7;
  uint local_40;
  L434_TM local_3c;
  
  mem_fill_bytes(&local_40,2,0);
  mem_fill_aligned(&local_3c,0x2c,0);
  rtc_decode_calendar(&local_3c);
  lcd_clear_keep_status_battery();
  iVar6 = DAT_0802b590;
  switch(*(undefined1 *)(DAT_0802b69c + 8)) {
  case 0:
    if ((*(uint *)(DAT_0802b590 + 0x17c) & 1) == 0) {
      if (*(int *)(DAT_0802b590 + 0x10) == 1) {
        lcd_set_symbol(1);
      }
      else {
        lcd_set_symbol(0);
      }
      local_40 = CONCAT22(local_40._2_2_,*DAT_0802b6a0 & 0xfff | (ushort)local_40 & 0xf000);
      iVar3 = sample_classify_range(local_40);
      if (iVar3 == 1) {
        uVar4 = *(uint *)(iVar6 + 0x28);
        if (uVar4 < DAT_0802b594) {
          uVar4 = DAT_0802b594;
        }
        local_40 = CONCAT22(local_40._2_2_,(ushort)uVar4 & 0xfff | (ushort)local_40 & 0xf000);
      }
      else if (iVar3 == 2) {
        uVar4 = *(uint *)(iVar6 + 0x2c);
        if (DAT_0802b598 <= uVar4) {
          uVar4 = DAT_0802b598 - 1;
        }
        local_40 = CONCAT22(local_40._2_2_,(ushort)uVar4 & 0xfff | (ushort)local_40 & 0xf000);
      }
      uVar4 = local_40 & 0xfff;
      fVar5 = sample10_to_display_unit(uVar4);
      dVar7 = f32_to_f64(fVar5);
      dVar7 = f64_mul(dVar7,(double)((ulonglong)DAT_0802b72c << 0x20));
      dVar7 = round_decimal_places(dVar7,0);
      fVar5 = f64_to_f32(dVar7);
      bVar1 = DAT_0802b770 <= (int)uVar4;
      if (!bVar1) {
        fVar5 = f32_div(fVar5,DAT_0802b774);
      }
      iVar6 = f32_trunc_saturate(fVar5);
      lcd_draw_number((int)(short)iVar6,(uint)bVar1);
    }
    else {
      lcd_clear_digits();
    }
    break;
  case 1:
    lcd_draw_number((int)*DAT_0802b778,0);
    break;
  case 2:
    uVar2 = log_get_page_index();
    lcd_draw_number((int)(short)uVar2,0);
    lcd_draw_character('P',3);
    break;
  case 3:
    uVar2 = log_get_pending_count();
    lcd_draw_number((int)(short)uVar2,0);
    lcd_draw_character('N',3);
    break;
  case 4:
    lcd_draw_number((int)(short)((short)local_3c.sec + 100),2);
    lcd_draw_character('T',3);
    break;
  case 5:
    lcd_draw_number((int)(short)((short)local_3c.min + 200),2);
    lcd_draw_character('T',3);
    break;
  case 6:
    lcd_draw_number((int)(short)((short)local_3c.hour + 300),2);
    lcd_draw_character('T',3);
    break;
  case 7:
    lcd_draw_number((int)(short)((short)local_3c.mday + 100),2);
    lcd_draw_character('D',3);
    break;
  case 8:
    lcd_draw_number((int)(short)((short)local_3c.mon + 0xc9),2);
    lcd_draw_character('D',3);
    break;
  case 9:
    lcd_draw_number((int)(short)((short)local_3c.year + 200),2);
    lcd_draw_character('D',3);
    break;
  default:
    diagnostic_display_first_error();
  }
  return;
}


/* @0802b59c app_recover_after_reset OK */

void __stdcall_softfp app_recover_after_reset(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint *address;
  
  iVar1 = DAT_0802b69c;
  *(undefined4 *)(DAT_0802b69c + 0x14) = 0;
  iVar2 = DAT_0802b850;
  address = (uint *)(DAT_0802b850 + 0x108);
  if ((*address != 0) && (*address != 2)) {
    *(undefined4 *)(iVar1 + 0x14) = 1;
    diagnostic_record(3,*DAT_0802b884 >> 0x19);
  }
  *DAT_0802b884 = *DAT_0802b884 | 0x800000;
  uVar3 = *address;
  if (uVar3 < 3) {
    uVar3 = diagnostic_get_code();
    if (uVar3 != 0) {
      state_latch_first_fault_time();
    }
    state_update_word_and_crc(address,0);
    state_update_word_and_crc((uint *)(iVar2 + 0x10c),3);
    return;
  }
  if (uVar3 == 3) {
    uVar3 = diagnostic_has_code(2);
    if ((uVar3 == 1) || (uVar3 = diagnostic_has_code(0xc), uVar3 == 1)) {
      lcd_set_symbol(4);
    }
    uVar3 = diagnostic_get_code();
    if (uVar3 != 0) {
      state_latch_first_fault_time();
    }
    if (*(uint *)(iVar2 + 0x10c) < 3) {
      state_restore_run();
      return;
    }
    diagnostic_record(0xca,DAT_0802b888);
    return;
  }
  if (uVar3 != 4) {
    if (uVar3 != 5) {
      diagnostic_record(0xc9,DAT_0802b890);
      return;
    }
    pdf_set_recovery_flag();
    stats_check_mkt_alarm();
    state_stop();
    lcd_update_status(1);
    return;
  }
  if (*(int *)(iVar2 + 0x10c) == 2) {
    pdf_set_recovery_flag();
    stats_check_mkt_alarm();
    state_stop_substate2();
    lcd_update_status(1);
    return;
  }
  if (*(int *)(iVar2 + 0x10c) != 3) {
    diagnostic_record(0xca,DAT_0802b88c);
    return;
  }
  pdf_set_recovery_flag();
  state_stop();
  lcd_update_status(1);
  return;
}


/* @0802b6a4 lcd_update_status OK */

void __stdcall_softfp lcd_update_status(uint mode)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = diagnostic_get_code();
  if (((mode == 1) && (uVar2 = diagnostic_get_timestamp(), *DAT_0802b894 <= uVar2)) && (uVar1 == 3))
  {
    uVar1 = 0;
  }
  if ((uVar1 == 0) &&
     ((*(int *)(DAT_0802b898 + 0x3c) == 0 || ((int)((uint)*DAT_0802b898 << 0x1e) < 0)))) {
    lcd_clear_symbol(7);
    lcd_clear_symbol(6);
    return;
  }
  if (*(int *)(DAT_0802b850 + 0x120) == 1) {
    lcd_set_symbol(7);
    return;
  }
  if ((int)((uint)DAT_0802b898[0x3c] << 0x1d) < 0) {
    if ((*(int *)(DAT_0802b850 + 0x108) != 5) && (*(int *)(DAT_0802b850 + 0x108) != 4)) {
      lcd_clear_symbol(6);
      return;
    }
  }
  else if ((*(int *)(DAT_0802b850 + 0xc) == 0) && (*(int *)(DAT_0802b850 + 0x10) == 0)) {
    return;
  }
  lcd_set_symbol(6);
  return;
}


/* @0802b730 state_return_to_ready OK */

void __stdcall_softfp state_return_to_ready(void)

{
  int iVar1;
  
  usb_set_report_pending();
  log_finalize_partial_page(0xaa00);
  iVar1 = *DAT_0802b89c;
  if ((((iVar1 == 1) || (iVar1 == 3)) || (iVar1 == 5)) ||
     (((iVar1 == 7 || (iVar1 == 9)) || (iVar1 == 0xb)))) {
    lcd_show_text4(DAT_0802b8a0);
    lcd_request_update();
    delay_ticks(DAT_0802b8a4);
  }
  state_ready();
  return;
}


/* @0802b77c app_adc_conditional_hsi_delay OK */

void __stdcall_softfp app_adc_conditional_hsi_delay(void)

{
  bool bVar1;
  L434_Clock local_58;
  L434_Osc local_44;
  
  mem_fill_aligned(&local_44,0x38,0);
  mem_fill_aligned(&local_58,0x14,0);
  adc_acquire();
  bVar1 = DAT_0802b8ac <= (int)(uint)*DAT_0802b8a8;
  if (bVar1) {
    *DAT_0802b8b0 = *DAT_0802b8b0 | 0x10000000;
    *DAT_0802b8b4 = (uint)DAT_0802b8b4 >> 0x13 | DAT_0802b8b8 & *DAT_0802b8b4;
    local_44.mask = 2;
    local_44.hsi = 1;
    local_44.hsi_trim = 0x10;
    app_rcc_config_oscillators(&local_44);
    local_58.mask = 1;
    local_58.sysclk_source = 1;
    local_58.ahb_div = 0;
    local_58.apb1_div = 0;
    local_58.apb2_div = 0;
    app_rcc_config_clocks(&local_58,1);
  }
  delay_ticks(100);
  if (bVar1) {
    local_58.mask = 1;
    local_58.sysclk_source = 0;
    local_58.ahb_div = 0;
    local_58.apb1_div = 0;
    local_58.apb2_div = 0;
    app_rcc_config_clocks(&local_58,0);
    *DAT_0802b8b0 = *DAT_0802b8b0 | 0x10000000;
    *DAT_0802b8b4 = *DAT_0802b8b4 | 0x1800;
    local_44.mask = 2;
    local_44.hsi = 0;
    app_rcc_config_oscillators(&local_44);
  }
  delay_ticks(100);
  return;
}


/* @0802b830 check_supply_at_start OK */

void __stdcall_softfp check_supply_at_start(void)

{
  ushort *puVar1;
  
  adc_acquire();
  puVar1 = DAT_0802b8bc;
  if ((int)(uint)*DAT_0802b8bc < DAT_0802b8c0) {
    lcd_set_symbol(4);
    diagnostic_record(0xc,(uint)*puVar1);
  }
  return;
}


/* @0802b854 app_check_rcc_csr OK */

void __stdcall_softfp app_check_rcc_csr(void)

{
  if ((int)(*DAT_0802b884 << 0x11) < 0) {
    diagnostic_record(0xf,1);
    return;
  }
  if ((*DAT_0802b884 & 0x30000) != 0x10000) {
    diagnostic_record(0xf,2);
  }
  return;
}


/* @0802b8c4 adc_reset_and_clear OK */

void __stdcall_softfp adc_reset_and_clear(void)

{
  undefined2 *puVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar1 = DAT_0802bb18;
  *DAT_0802bb18 = 0;
  puVar1[1] = 0;
  puVar2 = DAT_0802bb1c;
  uVar3 = (uint)DAT_0802bb1c >> 0x15;
  DAT_0802bb1c[4] = DAT_0802bb1c[4] | uVar3;
  *puVar2 = uVar3 | *puVar2;
  uVar3 = DAT_0802bb20;
  *puVar2 = *puVar2 & DAT_0802bb20;
  puVar2[4] = uVar3 & puVar2[4];
  return;
}


/* @0802b8ec adc_acquire OK */

int __stdcall_softfp adc_acquire(void)

{
  undefined2 *puVar1;
  uint *puVar2;
  uint *puVar3;
  double *coeff;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  float fVar7;
  float x;
  float extraout_r0;
  uint uVar8;
  float extraout_r1;
  char cVar9;
  ulonglong uVar10;
  double dVar11;
  
  puVar2 = DAT_0802bb1c;
  DAT_0802bb1c[4] = (uint)DAT_0802bb1c >> 0x15 | DAT_0802bb1c[4];
  *puVar2 = (uint)puVar2 >> 0x15 | *puVar2;
  uVar8 = DAT_0802bb20;
  *puVar2 = *puVar2 & DAT_0802bb20;
  puVar3 = DAT_0802bb24;
  DAT_0802bb24[4] = DAT_0802bb28;
  *DAT_0802bb2c = 0x2400000;
  puVar3[5] = 6;
  puVar3[10] = 0x10;
  puVar3[2] = puVar3[2] | 0x80000000;
  uVar4 = get_tick_count();
  do {
    if (-1 < (int)DAT_0802bb24[2]) {
      DAT_0802bb24[2] = DAT_0802bb24[2] | 1;
      uVar4 = get_tick_count();
      do {
        if ((int)(*DAT_0802bb24 << 0x1f) < 0) {
          puVar2[2] = puVar2[2] | 1;
          gpio_write_mask((L434_GpioPort *)0x50000000,8,0);
          puVar2[2] = puVar2[2] & 0xfffffffe;
          puVar3 = DAT_0802bb24;
          DAT_0802bb24[10] = DAT_0802bb30;
          puVar3[5] = 6;
          puVar3[2] = puVar3[2] | 4;
          uVar4 = get_tick_count();
          do {
            puVar3 = DAT_0802bb24;
            if ((int)(*DAT_0802bb24 << 0x1c) < 0) {
              *DAT_0802bb24 = *DAT_0802bb24 | 8;
              uVar5 = puVar3[0x10];
              puVar2[2] = puVar2[2] | 1;
              gpio_write_mask((L434_GpioPort *)0x50000000,8,1);
              puVar2[2] = puVar2[2] & 0xfffffffe;
              puVar3[10] = 0x20000;
              puVar3[5] = 6;
              puVar3[2] = puVar3[2] | 4;
              uVar4 = get_tick_count();
              do {
                if ((*puVar3 & 8) != 0) {
                  uVar4 = puVar3[0x10];
                  cVar9 = ((uint)puVar3 >> 0x14 & 1) != 0;
                  *puVar2 = (uint)puVar3 >> 0x15 | *puVar2;
                  *puVar2 = *puVar2 & uVar8;
                  puVar2[4] = uVar8 & puVar2[4];
                  puVar1 = DAT_0802bb18;
                  uVar10 = unsigned_divmod((uint)*DAT_0802bb34 * DAT_0802bb38,uVar4);
                  puVar1[1] = (short)uVar10;
                  fVar7 = u32_to_f32(uVar5);
                  x = f32_mul(DAT_0802bb3c,fVar7);
                  fVar7 = f32_sub(DAT_0802bb40,fVar7);
                  fVar7 = f32_div(x,fVar7);
                  f32_compare_flags(fVar7,DAT_0802bb44);
                  coeff = DAT_0802bb48;
                  fVar7 = extraout_r0;
                  if (cVar9 == '\0') {
                    fVar7 = extraout_r1;
                  }
                  dVar11 = f32_to_f64(fVar7);
                  dVar11 = ntc_resistance_to_kelvin(dVar11,coeff);
                  fVar7 = f64_to_f32(dVar11);
                  dVar11 = f32_to_f64(fVar7);
                  dVar11 = f64_mul(dVar11,(double)((ulonglong)DAT_0802bb4c << 0x20));
                  dVar11 = round_decimal_places(dVar11,0);
                  fVar7 = f64_to_f32(dVar11);
                  uVar8 = f32_trunc_saturate(fVar7);
                  if ((uVar8 & 0xffff) < 0x1000) {
                    *puVar1 = (short)uVar8;
                  }
                  else {
                    *puVar1 = 0xfff;
                  }
                  return 0;
                }
                uVar6 = get_tick_count();
              } while (uVar6 - uVar4 < 0xb);
              *puVar2 = (uint)puVar3 >> 0x15 | *puVar2;
              *puVar2 = *puVar2 & uVar8;
              puVar2[4] = uVar8 & puVar2[4];
              return 3;
            }
            uVar5 = get_tick_count();
          } while (uVar5 - uVar4 < 0xb);
          *puVar2 = (uint)puVar2 >> 0x15 | *puVar2;
          *puVar2 = *puVar2 & uVar8;
          puVar2[4] = uVar8 & puVar2[4];
          return 3;
        }
        uVar5 = get_tick_count();
      } while (uVar5 - uVar4 < 0xb);
      *puVar2 = (uint)puVar2 >> 0x15 | *puVar2;
      *puVar2 = *puVar2 & uVar8;
      puVar2[4] = uVar8 & puVar2[4];
      return 2;
    }
    uVar5 = get_tick_count();
  } while (uVar5 - uVar4 < 0xb);
  *puVar2 = (uint)puVar2 >> 0x15 | *puVar2;
  *puVar2 = *puVar2 & uVar8;
  puVar2[4] = uVar8 & puVar2[4];
  return 1;
}


/* @0802bb50 f32_trunc_saturate OK */

int __stdcall_softfp f32_trunc_saturate(float x)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = ((uint)ABS(x) >> 0x17) - 0x7f;
  if (iVar1 < 0) {
    return 0;
  }
  uVar2 = 0x1f - iVar1;
  if ((int)uVar2 < 0) {
    if ((int)x < 0) {
      return -0x80000000;
    }
  }
  else {
    if (CARRY4((uint)x,(uint)x)) {
      uVar2 = ((int)x << 8 | 0x80000000U) >> (uVar2 & 0xff);
      if ((int)uVar2 < 0) {
        return -0x80000000;
      }
      return -uVar2;
    }
    uVar2 = ((int)x << 8 | 0x80000000U) >> (uVar2 & 0xff);
    if (-1 < (int)uVar2) {
      return uVar2;
    }
  }
  return 0x7fffffff;
}


/* @0802bb8a app_USART1_trap WARN */

void __stdcall_softfp app_USART1_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0802e6bc app_usb_descriptor_device OK */

byte * __stdcall_softfp app_usb_descriptor_device(int speed,ushort *length)

{
  undefined *puVar1;
  
  *length = 0x12;
  puVar1 = PTR_DAT_0802e77c;
  if (*(int *)PTR_DAT_0802e780 == 1) {
    PTR_DAT_0802e77c[10] = 4;
    puVar1[0xb] = 0x10;
    return puVar1;
  }
  PTR_DAT_0802e77c[10] = 3;
  puVar1[0xb] = 0x10;
  return puVar1;
}


/* @0802e6dc app_usb_descriptor_language OK */

byte * __stdcall_softfp app_usb_descriptor_language(int speed,ushort *length)

{
  *length = 4;
  return PTR_DAT_0802e784;
}


/* @0802e6e4 app_usb_descriptor_product OK */

byte * __stdcall_softfp app_usb_descriptor_product(int speed,ushort *length)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_0802e788;
  if (speed == 0) {
    app_usb_make_string_descriptor(s_LIBERO_0802e790,PTR_DAT_0802e788,length);
  }
  else {
    app_usb_make_string_descriptor(s_LIBERO_0802e790,PTR_DAT_0802e788,length);
  }
  return puVar1;
}


/* @0802e708 app_usb_descriptor_manufacturer OK */

byte * __stdcall_softfp app_usb_descriptor_manufacturer(int speed,ushort *length)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_0802e788;
  app_usb_make_string_descriptor(s_ELPRO_BUCHS_AG_0802e798,PTR_DAT_0802e788,length);
  return puVar1;
}


/* @0802e71a app_usb_descriptor_serial OK */

byte * __stdcall_softfp app_usb_descriptor_serial(int speed,ushort *length)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_0802e788;
  if (speed == 0) {
    app_usb_make_string_descriptor(&DAT_0802e78c,PTR_DAT_0802e788,length);
  }
  else {
    app_usb_make_string_descriptor(&DAT_0802e78c,PTR_DAT_0802e788,length);
  }
  return puVar1;
}


/* @0802e73a app_usb_descriptor_configuration OK */

byte * __stdcall_softfp app_usb_descriptor_configuration(int speed,ushort *length)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_0802e788;
  if (speed == 0) {
    app_usb_make_string_descriptor(&DAT_0802e78c,PTR_DAT_0802e788,length);
  }
  else {
    app_usb_make_string_descriptor(&DAT_0802e78c,PTR_DAT_0802e788,length);
  }
  return puVar1;
}


/* @0802e75a app_usb_descriptor_interface OK */

byte * __stdcall_softfp app_usb_descriptor_interface(int speed,ushort *length)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_0802e788;
  if (speed == 0) {
    app_usb_make_string_descriptor(&DAT_0802e78c,PTR_DAT_0802e788,length);
  }
  else {
    app_usb_make_string_descriptor(&DAT_0802e78c,PTR_DAT_0802e788,length);
  }
  return puVar1;
}


/* @0802e968 app_HardFault_handler OK */

void __stdcall_softfp app_HardFault_handler(void)

{
  undefined4 *puVar1;
  int iVar2;
  uint stacked_pc;
  
  puVar1 = DAT_0802ea2c;
  iVar2 = getMainStackPointer();
  stacked_pc = *(uint *)(iVar2 + 0x18);
  disableIRQinterrupts();
  *DAT_0802ea2c = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[5] = DAT_0802ea30;
  lcd_show_fault_pc_bits(stacked_pc);
  do {
    power_enter_deep_sleep(1,1);
  } while( true );
}


/* @0802e990 app_SysTick_handler OK */

void __stdcall_softfp app_SysTick_handler(void)

{
  app_increment_tick();
  return;
}


/* @0802e998 app_EXTI0_1_handler OK */

void __stdcall_softfp app_EXTI0_1_handler(void)

{
  if ((*DAT_0802ea34 & 1) == 0) {
    return;
  }
  *DAT_0802ea34 = 1;
  event_handle_button_edge();
  return;
}


/* @0802e9ae app_PVD_handler OK */

void __stdcall_softfp app_PVD_handler(void)

{
  if ((*DAT_0802ea34 & 0x10000) == 0) {
    return;
  }
  *DAT_0802ea34 = 0x10000;
  app_pvd_empty_callback();
  return;
}


/* @0802e9c6 app_RTC_handler OK */

void __stdcall_softfp app_RTC_handler(void)

{
  uint *puVar1;
  
  puVar1 = DAT_0802ea34;
  if ((*DAT_0802ea34 & 0x20000) != 0) {
    *DAT_0802ea34 = 0x20000;
    rtc_handle_alarms();
  }
  if ((*puVar1 & 0x80000) != 0) {
    *puVar1 = 0x80000;
    event_post_fault_40();
  }
  if ((*puVar1 & 0x100000) != 0) {
    *puVar1 = 0x100000;
    rtc_handle_periodic_wakeup();
  }
  return;
}


/* @0802e9fc app_LPTIM1_handler OK */

void __stdcall_softfp app_LPTIM1_handler(void)

{
  event_handle_button_timeout();
  return;
}


/* @0802ea04 app_USB_handler OK */

void __stdcall_softfp app_USB_handler(void)

{
  app_usb_pcd_irq(DAT_0802ea38);
  usb_shutdown_if_disconnected();
  return;
}


/* @0802ea12 app_ADC1_COMP_handler OK */

void __stdcall_softfp app_ADC1_COMP_handler(void)

{
  if ((*DAT_0802ea34 & 0x200000) == 0) {
    return;
  }
  *DAT_0802ea34 = 0x200000;
  event_handle_usb_connection_change();
  return;
}


/* @0802ea3c app_increment_tick OK */

void __stdcall_softfp app_increment_tick(void)

{
  *DAT_0802ea48 = *DAT_0802ea48 + 1;
  return;
}


/* @0802eda8 app_clock_reset_and_vtor OK */

void __stdcall_softfp app_clock_reset_and_vtor(void)

{
  uint *puVar1;
  
  puVar1 = DAT_0802ede8;
  *DAT_0802ede8 = (uint)DAT_0802ede8 >> 0x16 | *DAT_0802ede8;
  puVar1[3] = DAT_0802edec & puVar1[3];
  *puVar1 = DAT_0802edf0 & *puVar1;
  puVar1[2] = puVar1[2] & 0xfffffffe;
  *puVar1 = DAT_0802edf4 & *puVar1;
  puVar1[3] = DAT_0802edf8 & puVar1[3];
  puVar1[4] = 0;
  *DAT_0802ee00 = DAT_0802edfc;
  return;
}


/* @0802ee8a app_USART2_trap WARN */

void __stdcall_softfp app_USART2_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0802ef34 app_usb_storage_init OK */

int __stdcall_softfp app_usb_storage_init(byte lun)

{
  return 0;
}


/* @0802ef38 app_usb_storage_capacity OK */

int __stdcall_softfp app_usb_storage_capacity(byte lun,uint *blocks,ushort *size)

{
  *blocks = *DAT_0802ef48;
  *size = (ushort)*DAT_0802ef4c;
  return 0;
}


/* @0802ef50 app_usb_storage_ready OK */

int __stdcall_softfp app_usb_storage_ready(byte lun)

{
  return 0;
}


/* @0802ef54 app_usb_storage_write_protected OK */

int __stdcall_softfp app_usb_storage_write_protected(byte lun)

{
  return 0;
}


/* @0802ef58 app_usb_storage_read OK */

int __stdcall_softfp app_usb_storage_read(byte lun,byte *data,uint block,ushort count)

{
  usb_read_blocks(data,block,count);
  return 0;
}


/* @0802ef68 app_usb_storage_write OK */

int __stdcall_softfp app_usb_storage_write(byte lun,byte *data,uint block,ushort count)

{
  usb_write_blocks(data,block,count);
  return 0;
}


/* @0802ef78 app_usb_storage_max_lun OK */

int __stdcall_softfp app_usb_storage_max_lun(void)

{
  return 0;
}


/* @0802efbc app_zero_ram_ranges OK */

uint * __stdcall_softfp app_zero_ram_ranges(uint *table)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  int unaff_r9;
  
  while( true ) {
    uVar4 = *table;
    if (uVar4 == 0) break;
    puVar1 = (undefined4 *)table[1];
    table = table + 2;
    if (((uint)puVar1 & 1) != 0) {
      puVar1 = (undefined4 *)((int)puVar1 + unaff_r9 + -1);
    }
    do {
      uVar3 = uVar4;
      puVar2 = puVar1;
      *puVar2 = 0;
      puVar1 = puVar2 + 1;
      uVar4 = uVar3 - 4;
    } while (3 < uVar4);
    if ((int)(uVar3 * 0x40000000) < 0) {
      *(undefined2 *)puVar1 = 0;
      puVar1 = (undefined4 *)((int)puVar2 + 6);
    }
    if ((uVar4 & 1) != 0) {
      *(undefined1 *)puVar1 = 0;
    }
  }
  return table + 1;
}


/* @0802f060 app_copy_ram_ranges OK */

uint * __stdcall_softfp app_copy_ram_ranges(uint *table)

{
  uint *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int unaff_r9;
  
  while( true ) {
    uVar2 = *table;
    puVar1 = table + 1;
    if (uVar2 == 0) break;
    puVar3 = (undefined4 *)((int)puVar1 + *puVar1);
    puVar4 = (undefined4 *)table[2];
    table = table + 3;
    if (((uint)puVar4 & 1) != 0) {
      puVar4 = (undefined4 *)((int)puVar4 + unaff_r9 + -1);
    }
    do {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
      uVar2 = uVar2 - 4;
    } while (uVar2 != 0);
  }
  return puVar1;
}


/* @0802f0bc app_init_ram_sections OK */

void __stdcall_softfp app_init_ram_sections(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_0802f0e0 + DAT_0802f0e0);
  for (piVar1 = (int *)((int)&DAT_0802f0dc + DAT_0802f0dc); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}


/* @0802f194 app_runtime_start OK */

void __stdcall_softfp app_runtime_start(void)

{
  int iVar1;
  
  iVar1 = app_should_init_ram();
  if (iVar1 != 0) {
    app_init_ram_sections();
  }
  app_init();
  app_runtime_exit();
  return;
}


/* @0802f1b2 app_should_init_ram OK */

int __stdcall_softfp app_should_init_ram(void)

{
  return 1;
}


/* @0802f1b6 app_runtime_exit OK */

void __stdcall_softfp app_runtime_exit(void)

{
  app_runtime_exit_loop();
  return;
}


/* @0802f1be app_LPUART1_shared_trap WARN */

void __stdcall_softfp app_LPUART1_shared_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0802f1c0 app_runtime_exit_loop OK */

void __stdcall_softfp app_runtime_exit_loop(void)

{
  do {
    app_semihost_exit();
  } while( true );
}


/* @0802f1ca app_LCD_trap WARN */

void __stdcall_softfp app_LCD_trap(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* @0802f1cc app_setup_psp OK */

void __stdcall_softfp app_setup_psp(void)

{
  bool bVar1;
  dword dStack_8;
  dword dStack_4;
  
  dStack_4 = DWORD_0802f1e4;
  dStack_8 = DWORD_0802f1e4;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(&dStack_8);
  }
  app_runtime_start();
  return;
}


/* @0802f220 app_Reset OK */

void __stdcall_softfp app_Reset(void)

{
  app_clock_reset_and_vtor();
  app_setup_psp();
  return;
}


