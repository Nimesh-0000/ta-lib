/* List of contributors:
 *
 *  Initial  Name/description
 *  -------------------------------------------------------------------
 *  NL       Nimesh Lokhande
 *  AG       Antigravity (AI assistant)
 *
 * Change history:
 *
 *  MMDDYY BY     Description
 *  -------------------------------------------------------------------
 *  112926 NL,AG  Initial version (#625).
 */

int psy_lookback(int optInTimePeriod)
{
   return optInTimePeriod;
}

TA_RetCode psy(int startIdx, int endIdx,
   const double inReal[],
   int optInTimePeriod,
   int *outBegIdx, int *outNBElement,
   double outReal[])
{
   int outIdx;
   int today, trailingIdx, lookbackTotal, i;
   double count, tempReal, prevValue, trailingValue;

   *outBegIdx = 0;
   *outNBElement = 0;

   lookbackTotal = psy_lookback( optInTimePeriod );

   if( startIdx < lookbackTotal )
      startIdx = lookbackTotal;

   if( startIdx > endIdx )
      return TA_SUCCESS;

   /* `trailingValue` caches the oldest price so dropping the oldest change
    * reads only inReal[trailingIdx] (a slot not yet written when outReal ==
    * inReal).
    */
   today = startIdx - lookbackTotal;
   trailingIdx = today + 1;
   prevValue = inReal[today];
   trailingValue = prevValue;

   count = 0.0;
   for( i = 0; i < optInTimePeriod; i++ )
   {
      today++;
      tempReal = inReal[today];
      if( tempReal > prevValue )
         count += 1.0;
      prevValue = tempReal;
   }

   /* Scale before dividing: 100*count is exact over the full period range, so
    * (100.0 * count) / optInTimePeriod is a single correctly-rounded division.
    */
   outIdx = 0;
   outReal[outIdx++] = (100.0 * count) / (double)optInTimePeriod;

   today++;
   while( today <= endIdx )
   {
      tempReal = inReal[trailingIdx];
      if( tempReal > trailingValue )
         count -= 1.0;
      trailingValue = tempReal;
      trailingIdx++;

      tempReal = inReal[today];
      if( tempReal > prevValue )
         count += 1.0;
      prevValue = tempReal;

      outReal[outIdx++] = (100.0 * count) / (double)optInTimePeriod;
      today++;
   }

   *outBegIdx = startIdx;
   *outNBElement = outIdx;

   return TA_SUCCESS;
}
